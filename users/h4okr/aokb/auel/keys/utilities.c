#include "utilities.h"
#include "custom_keycodes.h"

bool aokb_utilities_process_keys(uint16_t keycode, keyrecord_t *record) {
  switch(keycode) {
    // Redefinitions of CUT, COPY, PASTE, WPASTE
    case AO_CUT:
      if (record->event.pressed) {
        register_code16(KC_LCTL);
        register_code16(KC_Y);
        unregister_code16(KC_Y);
        unregister_code16(KC_LCTL);
      }
      return false;
    case AO_COPY:
      if (record->event.pressed) {
        register_code16(KC_LCTL);
        register_code16(KC_M);
        unregister_code16(KC_M);
        unregister_code16(KC_LCTL);
      }
      return false;
    case AO_PSTE:
      if (record->event.pressed) {
        register_code16(KC_LCTL);
        register_code16(KC_SLSH);
        unregister_code16(KC_SLSH);
        unregister_code16(KC_LCTL);
      }
      return false;
    case DL_LINE:
      if (record->event.pressed) {
        register_code16(MV_LNST);
        unregister_code16(MV_LNST);
        register_code16(KC_LSFT);
        register_code16(MV_LNEN);
        unregister_code16(MV_LNEN);
        unregister_code16(KC_LSFT);
        register_code16(KC_BSPC);
        unregister_code16(KC_BSPC);
        return false;
      }
      break;
    case SL_WORD:
      if (record->event.pressed) {
        register_code16(MV_WDST);
        unregister_code16(MV_WDST);
        register_code16(KC_LSFT);
        register_code16(MV_WDEN);
        unregister_code16(MV_WDEN);
        unregister_code16(KC_LSFT);
        return false;
      }
      break;
  }
  return true;
}