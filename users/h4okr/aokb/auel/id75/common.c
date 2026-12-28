// Éléments communs aux keymaps AUEL de l’ID75. À inclure une seule fois, depuis keymap.c.
#include QMK_KEYBOARD_H
#include "../layers/aokb_auel.h"
#include "../layers/aokb_dev.h"
#include "../keys/custom_keycodes.h"
#include "../keys/custom_keys.h"
#include "../keys/layer_keys.h"
#include "../keys/custom_shift.c"
#include "../keys/utilities.h"
#include "../keys/scripts.h"
#ifdef RGB_MATRIX_ENABLE
#    include "../keys/lighting.h"
#endif

#define AO_RCTL LM(_CTRL, MOD_RCTL)

#define AOKB_ID75_EMPTY LAYOUT_ortho_5x15( \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______ \
  )

// Raccourcis : mêmes positions de lettres que sur l’Imprint
#define AOKB_ID75_CTRL LAYOUT_ortho_5x15( \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, KC_R,    _______, KC_LBRC, KC_Q,    _______,   _______, _______, _______,   KC_Z,    _______, _______, _______, _______, KC_E, \
    _______, _______, _______, KC_K,    _______, KC_QUOT,   _______, _______, _______,   _______, _______, KC_D,    _______, _______, KC_H, \
    _______, _______, KC_Y,    KC_M,    KC_SLSH, _______,   _______, _______, _______,   _______, _______, KC_X,    _______, _______, KC_C, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______ \
  )

#define AOKB_ID75_GUI LAYOUT_ortho_5x15( \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, KC_SLSH, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, KC_C, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______ \
  )

#define AOKB_ID75_BLUE LAYOUT_ortho_5x15( \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______, \
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, AO_BSLS, _______, _______, _______, _______, \
    _______, _______, KC_APP,  _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______ \
  )

layer_state_t layer_state_set_user(layer_state_t state) {
  return aokb_auel_tri_layer_state(state);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (!aokb_utilities_process_keys(keycode, record)) { return false; }
  if (!aokb_auel_layer_process_keys(keycode, record)) { return false; }
  if (!aokb_auel_custom_process_keys(keycode, record)) { return false; }
#ifdef RGB_MATRIX_ENABLE
  if (!aokb_auel_lighting_process_keys(keycode, record)) { return false; }
#endif
  return aokb_auel_script_process_keys(keycode, record);
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
  aokb_auel_script_post_process_keys(keycode, record);
}

#ifdef RGB_MATRIX_ENABLE
/** Lit les réglages et prépare le fond noir. */
void keyboard_post_init_user(void) {
  aokb_auel_lighting_init();
}

/** Mémorise les réglages d’éclairage. */
void housekeeping_task_user(void) {
  aokb_auel_lighting_task();
}
#endif

/** Caps Word : mêmes touches que sur l’Imprint. */
bool caps_word_press_user(uint16_t keycode) {
  switch (keycode) {
    case KC_A ... KC_Z:
      add_weak_mods(MOD_BIT(KC_LSFT));
      return true;
    case KC_SPC:
      add_weak_mods(MOD_BIT(KC_RALT));
      return true;
    case KC_1 ... KC_0:
    case KC_P1 ... KC_P0:
    case KC_DEL:
    case KC_BSPC:
    case KC_UNDS:
    case KC_MINS:
      return true;
    default:
      return false;
  }
}
