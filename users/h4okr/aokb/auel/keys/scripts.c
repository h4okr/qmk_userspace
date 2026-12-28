#include "scripts.h"
#include <string.h>
#ifdef SPLIT_KEYBOARD
#    include "transactions.h"
#endif
#include "custom_keycodes.h"
#include "../layers/aokb_auel.h"
#include "script_table.h"

/** Touche morte de chaque mode, sur AltGr. */
static const uint16_t dead_keys[] = {
    [SCRIPT_GREEK]    = RALT(KC_Q),
    [SCRIPT_RUSSIAN]  = RALT(KC_EQL),
    [SCRIPT_PHONETIC] = RALT(KC_LBRC),
};

// Le maître, qui traite les touches des deux côtés, fait foi ; l’esclave n’en reçoit qu’une copie.
static script_t script   = SCRIPT_LATIN;
static uint16_t prefixed = KC_NO;

script_t aokb_auel_script_current(void) {
    return script;
}

/** Indique si la touche morte du mode courant transforme le caractère de `keycode`. */
static bool needs_dead_key(uint16_t keycode) {
    if (script == SCRIPT_LATIN || keycode >= ARRAY_SIZE(script_table)) return false;
    // Raccourcis et AltGr, puis niveaux Num et Spe du pilote : autre caractère, pas de préfixe.
    if (get_mods() & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI)) return false;
    if (layer_state_is(_NUM) || layer_state_is(_SYMB)) return false;

    bool shifted = (get_mods() | get_weak_mods()) & MOD_MASK_SHIFT;
    shifted |= is_caps_word_on() && keycode >= KC_A && keycode <= KC_Z;
    return pgm_read_byte(&script_table[keycode]) & (1 << ((script - SCRIPT_GREEK) * 2 + shifted));
}

bool aokb_auel_script_process_keys(uint16_t keycode, keyrecord_t *record) {
    if (keycode >= AO_FRAN && keycode <= AO_PHON) {
        // L’énumération des codes suit celle des modes : FRAN, GREK, RUSS, PHON.
        if (record->event.pressed) script = keycode - AO_FRAN;
        return false;
    }
    if (record->event.pressed && needs_dead_key(keycode)) {
        // La morte se frappe sans Maj, puis les modificateurs sont rétablis.
        const uint8_t mods = get_mods();
        del_mods(MOD_MASK_SHIFT);
        clear_weak_mods();
        send_keyboard_report();
        tap_code16(dead_keys[script]);
        set_mods(mods);
        send_keyboard_report();
        prefixed = keycode;
    }
    return true;
}

void aokb_auel_script_post_process_keys(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed && keycode == prefixed) {
        unregister_code(keycode);
        prefixed = KC_NO;
    }
}

#ifdef SPLIT_KEYBOARD
/** Esclave : reçoit le mode envoyé par le maître (https://docs.qmk.fm/features/split_keyboard#custom-data-sync). */
static void receive_script(uint8_t in_size, const void *in_data, uint8_t out_size, void *out_data) {
    if (in_size == sizeof(script)) memcpy(&script, in_data, sizeof(script));
}

void aokb_auel_script_sync_init(void) {
    transaction_register_rpc(AOKB_SYNC_SCRIPT, receive_script);
}

void aokb_auel_script_sync_task(void) {
    static uint32_t last_sync = 0;
    static script_t last_sent = SCRIPT_LATIN;
    if (!is_keyboard_master()) return;
    // Envoi à chaque changement, puis toutes les 500 ms pour rattraper une moitié rebranchée.
    if (script == last_sent && timer_elapsed32(last_sync) < 500) return;
    if (transaction_rpc_send(AOKB_SYNC_SCRIPT, sizeof(script), &script)) last_sent = script;
    last_sync = timer_read32();
}
#else
void aokb_auel_script_sync_init(void) {}
void aokb_auel_script_sync_task(void) {}
#endif
