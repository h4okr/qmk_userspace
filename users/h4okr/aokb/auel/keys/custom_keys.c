#include QMK_KEYBOARD_H
#include "custom_keys.h"
#include "utilities.h"
#include "custom_keycodes.h"
#include "../layers/aokb_auel.h"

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
    case AO_0:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P0);
      } else {
        unregister_code16(KC_P0);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_1:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P1);
      } else {
        unregister_code16(KC_P1);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_2:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P2);
      } else {
        unregister_code16(KC_P2);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_3:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P3);
      } else {
        unregister_code16(KC_P3);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_4:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P4);
      } else {
        unregister_code16(KC_P4);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_5:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P5);
      } else {
        unregister_code16(KC_P5);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_6:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P6);
      } else {
        unregister_code16(KC_P6);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_7:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P7);
      } else {
        unregister_code16(KC_P7);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_8:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P8);
      } else {
        unregister_code16(KC_P8);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_9:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P9);
      } else {
        unregister_code16(KC_P9);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
  }
  return true;
}