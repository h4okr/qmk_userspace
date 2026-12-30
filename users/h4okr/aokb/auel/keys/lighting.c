#include "lighting.h"
#include <string.h>
#ifdef SPLIT_KEYBOARD
#    include "transactions.h"
#endif
#include "colors.h"
#include "custom_keycodes.h"
#include "scripts.h"
#include "../layers/aokb_auel.h"
#include "../layers/aokb_dev.h"

#define BLINK_MS 400
// Plafond des composantes : abaissé par les claviers qui allument toutes leurs DEL (courant USB).
#ifndef AOKB_LIGHT_LEVEL_MAX
#    define AOKB_LIGHT_LEVEL_MAX 255
#endif

/** Intensités : la première pour les couches courantes, les langues et l’enregistrement, la seconde pour _STD, _CTRL, _ALT, _GUI, _CODE. */
enum { MAIN_GROUP, MODIFIER_GROUP };

/** Réglages en EEPROM (eeconfig « user ») : la valeur 0 d’une mémoire vierge vaut « allumé, pleine intensité ». */
typedef union {
    uint32_t raw;
    struct {
        uint8_t dimming; // 255 - intensité
        bool    off;
    } group[2];
} settings_t;

// Le maître fait foi ; l’esclave reçoit une copie de l’état.
static struct {
    settings_t settings;
    int8_t     recording; // direction de la macro dynamique : 1, -1, ou 0 hors enregistrement
} state;

/** Enregistrement d’une macro dynamique commencé. */
bool dynamic_macro_record_start_user(int8_t direction) {
    state.recording = direction;
    return true;
}

/** Enregistrement d’une macro dynamique terminé. */
bool dynamic_macro_record_end_user(int8_t direction) {
    state.recording = 0;
    return true;
}

/** Paliers d’intensité : resserrés en bas, où l’œil distingue les plus petits écarts. Sous 8, les teintes voisines se confondent. */
static const uint8_t levels[] = {1, 2, 3, 4, 6, 8, 11, 15, 19, 23, 31, 47, 63, 79, 95, 111, 127, 143, 159, 175, 191, 207, 223, 239, 255};

/** Palier voisin de `level` vers le haut (`up`) ou le bas ; `level` inchangé en bout d’échelle. */
static uint8_t next_level(uint8_t level, bool up) {
    if (up) {
        for (uint8_t i = 0; i < ARRAY_SIZE(levels); i++) {
            if (levels[i] > level) return levels[i];
        }
    } else {
        for (uint8_t i = ARRAY_SIZE(levels); i-- > 0;) {
            if (levels[i] < level) return levels[i];
        }
    }
    return level;
}

/** Réglage des intensités par AO_L1… et AO_L2… ; faux si la touche est consommée. */
bool aokb_auel_lighting_process_keys(uint16_t keycode, keyrecord_t *record) {
    if (keycode < AO_L1U || keycode > AO_L2ON) return true;
    if (record->event.pressed) {
        // Les codes se suivent par groupes de quatre : U, D, OF, ON.
        const uint8_t index   = keycode - AO_L1U;
        uint8_t      *dimming = &state.settings.group[index / 4].dimming;
        bool         *off     = &state.settings.group[index / 4].off;
        switch (index % 4) {
            case 0: *dimming = 255 - next_level(255 - *dimming, true); break;
            case 1: *dimming = 255 - next_level(255 - *dimming, false); break;
            case 2: *off = true; break;
            case 3: *off = false; break;
        }
    }
    return false;
}

#ifdef SPLIT_KEYBOARD
/** Esclave : reçoit l’état envoyé par le maître. */
static void receive_state(uint8_t in_size, const void *in_data, uint8_t out_size, void *out_data) {
    if (in_size == sizeof(state)) memcpy(&state, in_data, sizeof(state));
}
#endif

void aokb_auel_lighting_init(void) {
    state.settings.raw = eeconfig_read_user();
#ifdef SPLIT_KEYBOARD
    transaction_register_rpc(AOKB_SYNC_LIGHT, receive_state);
#endif
#ifdef RGB_MATRIX_ENABLE
    // Fond noir sans écriture en EEPROM : seuls les indicateurs s’allument
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
    rgb_matrix_sethsv_noeeprom(HSV_OFF);
#endif
}

void aokb_auel_lighting_task(void) {
    // Chaque moitié mémorise les réglages : l’une ou l’autre peut être branchée en USB.
    // La fonction n’écrit que si la valeur change.
    static uint32_t saved = 0;
    if (state.settings.raw != saved) {
        saved = state.settings.raw;
        eeconfig_update_user(saved);
    }

#ifdef SPLIT_KEYBOARD
    static uint8_t  last_sent[sizeof(state)];
    static uint32_t last_sync = 0;
    if (!is_keyboard_master()) return;
    // Envoi à chaque changement, puis toutes les 500 ms pour rattraper une moitié rebranchée.
    if (!memcmp(&state, last_sent, sizeof(state)) && timer_elapsed32(last_sync) < 500) return;
    if (transaction_rpc_send(AOKB_SYNC_LIGHT, sizeof(state), &state)) memcpy(last_sent, &state, sizeof(state));
    last_sync = timer_read32();
#endif
}

#ifdef RGB_MATRIX_ENABLE
#ifndef AOKB_LIGHT_WHOLE_BOARD
// Index des DEL (diodes électroluminescentes) gauche et droite, voir "rgb_matrix.layout" dans info.json
static const uint8_t btn1_leds[] = {2, 129};
static const uint8_t btn2_leds[] = {8, 135};
#endif

/** Composante mise à l’échelle, arrondie vers le haut pour qu’une composante non nulle ne s’éteigne pas aux paliers bas. */
static uint8_t scale(uint8_t component, uint32_t level) {
    return (component * level + 255 * 255 - 1) / (255 * 255);
}

/** Couleur ramenée à l’intensité du groupe ; noir si le groupe est éteint. */
static rgb_t shade(uint8_t group, uint8_t r, uint8_t g, uint8_t b) {
    // Produit de l’intensité et du plafond, sur 255 × 255 : une seule division, dans scale().
    const uint32_t level = state.settings.group[group].off ? 0 : (uint32_t)(255 - state.settings.group[group].dimming) * AOKB_LIGHT_LEVEL_MAX;
    return (rgb_t){.r = scale(r, level), .g = scale(g, level), .b = scale(b, level)};
}

/** Couleur d’une couche simple ; noir sur _AUEL. */
static rgb_t layer_color(uint8_t layer) {
    switch (layer) {
        case _STD:    return shade(MODIFIER_GROUP, AOKB_WHITE);
        case _CTRL:   return shade(MODIFIER_GROUP, AOKB_RED_ORANGE);
        case _ALT:    return shade(MODIFIER_GROUP, AOKB_BLUE_VIOLET);
        case _GUI:    return shade(MODIFIER_GROUP, AOKB_GREEN_YELLOW);
        case _CODE:   return shade(MODIFIER_GROUP, AOKB_AMBER);
        case _BLUE:   return shade(MAIN_GROUP, AOKB_BLUE);
        case _NUM:    return shade(MAIN_GROUP, AOKB_GREEN);
        case _SYMB:   return shade(MAIN_GROUP, AOKB_RED);
        case _TRI:    return shade(MAIN_GROUP, AOKB_WHITE);
        case _FUNC:   return shade(MAIN_GROUP, AOKB_YELLOW);
        case _AO:     return shade(MAIN_GROUP, AOKB_AO);
        case _MOVE:   return shade(MAIN_GROUP, AOKB_ORANGE);
        case _CONFIG: return shade(MAIN_GROUP, AOKB_PINK);
        default:      return shade(MAIN_GROUP, AOKB_BLACK);
    }
}

#ifndef AOKB_LIGHT_WHOLE_BOARD
/** Applique `color` à une paire de DEL. */
static void set_pair(const uint8_t leds[2], rgb_t color, uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = 0; i < 2; i++) {
        RGB_MATRIX_INDICATOR_SET_COLOR(leds[i], color.r, color.g, color.b);
    }
}
#endif

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // Une couche combinée se lit sur deux touches : première couche sur MS_BTN1, seconde sur MS_BTN2.
    const uint8_t layer = get_highest_layer(layer_state);
    uint8_t       first = layer, second = layer;
    switch (layer) {
        case _NU_SY: first = _NUM; second = _SYMB; break;
        case _B_NUM: first = _BLUE; second = _NUM; break;
        case _B_SYM: first = _BLUE; second = _SYMB; break;
    }
    rgb_t btn1 = layer_color(first);
    rgb_t btn2 = layer_color(second);

    // Un clignotement alterne avec la couleur de la couche (noir sans couche).
    const bool lit = sync_timer_read32() / BLINK_MS % 2 == 0;

    // MS_BTN1 : enregistrement d’une macro (RECORD en « ao », RECORD2 en rouge).
    if (state.recording && lit) {
        btn1 = state.recording > 0 ? shade(MAIN_GROUP, AOKB_AO) : shade(MAIN_GROUP, AOKB_RED);
    }

    // MS_BTN2 : mode d’écriture ; en français et hors couche combinée, copie de MS_BTN1.
    const script_t script = aokb_auel_script_current();
    if (script == SCRIPT_LATIN) {
        if (first == second) btn2 = btn1;
    } else if (lit) {
        btn2 = script == SCRIPT_GREEK     ? shade(MAIN_GROUP, AOKB_GREEK_BLUE)
               : script == SCRIPT_RUSSIAN ? shade(MAIN_GROUP, AOKB_RED)
                                          : shade(MAIN_GROUP, AOKB_ROSE);
    }

#if defined(AOKB_LIGHT_FEW_LEDS)
    // Carte sans DEL par touche : les premières de la chaîne montrent la couche, seule celle sous l’espace
    // droite clignote (mode d’écriture, ou enregistrement, qui l’emporte).
    if (state.recording && lit) btn2 = btn1;
    const rgb_t board = layer_color(first);
    for (uint8_t i = led_min; i < led_max; i++) {
        const rgb_t color = i < AOKB_LIGHT_FEW_LEDS ? board : (rgb_t){0};
        rgb_matrix_set_color(i, color.r, color.g, color.b);
    }
    RGB_MATRIX_INDICATOR_SET_COLOR(AOKB_LIGHT_RIGHT_SPACE_LED, btn2.r, btn2.g, btn2.b);
#elif defined(AOKB_LIGHT_WHOLE_BOARD)
    // Tout le clavier montre la couche ; RECORD tient lieu de MS_BTN1 et REPLAY de MS_BTN2.
    const rgb_t board = layer_color(first);
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, board.r, board.g, board.b);
    }
    RGB_MATRIX_INDICATOR_SET_COLOR(g_led_config.matrix_co[0][6], btn1.r, btn1.g, btn1.b);
    RGB_MATRIX_INDICATOR_SET_COLOR(g_led_config.matrix_co[0][8], btn2.r, btn2.g, btn2.b);
#else
    set_pair(btn1_leds, btn1, led_min, led_max);
    set_pair(btn2_leds, btn2, led_min, led_max);
#endif
    return false;
}
#endif
