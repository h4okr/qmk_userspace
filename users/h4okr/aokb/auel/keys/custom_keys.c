#include QMK_KEYBOARD_H
#include "custom_keys.h"
#include "utilities.h"
#include "custom_keycodes.h"

bool aokb_auel_custom_process_keys(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case AO_BSLS:
      if (record->event.pressed) {
        register_code16(KC_N);
      } else {
        unregister_code16(KC_N);
      }
      return false;
    case AO_DBBS:
      if (record->event.pressed) {
        SEND_STRING(SS_RALT(SS_TAP(X_N)SS_TAP(X_N)));
      }
      return false;
  }
  return true;
}