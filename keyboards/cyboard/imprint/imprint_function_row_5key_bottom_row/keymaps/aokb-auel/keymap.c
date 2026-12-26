#include QMK_KEYBOARD_H
#include "./layers.h"
#include "../../../../../../users/h4okr/aokb/auel/keys/custom_keycodes.h"
#include "../../../../../../users/h4okr/aokb/auel/keys/custom_keys.h"
#include "../../../../../../users/h4okr/aokb/auel/keys/layer_keys.h"
#include "../../../../../../users/h4okr/aokb/auel/keys/custom_shift.c"
#include "../../../../../../users/h4okr/aokb/auel/keys/utilities.h"

#define AO_MPLS RIGHT_POINTER_DEFAULT_DPI_FORWARD
#define AO_MMNS RIGHT_POINTER_DEFAULT_DPI_REVERSE

layer_state_t layer_state_set_user(layer_state_t state) {
  state = aokb_auel_tri_layer_state(state);
  return state;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  /*
  if (!aokb_common_process_keys(keycode, record)) { return false; }
  */
  if (!aokb_utilities_process_keys(keycode, record)) { return false; }
  if (!aokb_auel_layer_process_keys(keycode, record)) { return false; }
  if (!aokb_auel_custom_process_keys(keycode, record)) { return false; }

  return true;
}

// TODO move this to user
bool caps_word_press_user(uint16_t keycode) {
  switch (keycode) {
    // Keycodes that continue Caps Word, with shift applied.
    case KC_A ... KC_Z:
      add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to next key.
      return true;
    case KC_SPC:
      add_weak_mods(MOD_BIT(KC_RALT));
      return true;

    // Keycodes that continue Caps Word, without shifting.
    case KC_0:
    case KC_1 ... KC_9:
    case KC_P1 ... KC_P0:
    case KC_DEL:
    case KC_BSPC:
    case KC_UNDS:
    case KC_MINS:
      return true;

    default:
      return false;  // Deactivate Caps Word.
  }
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_AUEL] = LAYOUT_fun_full_bottom_row(
    QK_LOCK,KC_ESC, KC_ENT, KC_PSCR,MS_BTN2,MS_BTN1,                                      MS_BTN1,MS_BTN2,AO_CFG, AO_LINK,REPLAY, RECORD,
    KC_EQL, KC_1,   KC_2,   KC_3,   KC_4,   KC_5,                                         KC_6,   KC_7,   KC_8,   KC_9,   KC_0,   KC_MINS,
    KC_TAB, KC_Q,   KC_W,   KC_E,   KC_R,   KC_T,                                         KC_Y,   KC_U,   KC_I,   KC_O,   KC_P,   KC_LBRC,
    AO_LALT,KC_A,   KC_S,   KC_F,   KC_G,   KC_H,                                         KC_J,   KC_K,   KC_L,   KC_SCLN,KC_QUOT,KC_NUHS,
    AO_LCTL,KC_NUBS,KC_Z,   KC_X,   KC_C,   KC_V,                                         KC_B,   KC_N,   KC_M,   KC_COMM,KC_DOT, KC_SLSH,
    AO_FN,  AO_SYMB,AO_GUI, KC_DLR, KC_SPC,   KC_LSFT,KC_SPC,  AO_FN,   KC_TAB, KC_SPC, AO_MOVE,  KC_SPC, AO_SYMB,KC_ENT, AO_AO,  AO_LCTL,
                                              AO_NUM, AO_BLUE, AO_SYMB, AO_NUM, KC_RSFT,AO_BLUE
  ),
  [_STD] = LAYOUT_fun_full_bottom_row(
    KC_CAPS,KC_ESC, KC_ENT, KC_PSCR,MS_BTN2,MS_BTN1,                                      MS_BTN1,MS_BTN2,AO_CFG, _______,REPLAY, RECORD,
    KC_EQL, KC_1,   KC_2,   KC_3,   KC_4,   KC_5,                                         KC_6,   KC_7,   KC_8,   KC_9,   KC_0,   KC_MINS,
    KC_TAB, KC_Q,   KC_W,   KC_E,   KC_R,   KC_T,                                         KC_Y,   KC_U,   KC_I,   KC_O,   KC_P,   KC_LBRC,
    KC_LALT,KC_A,   KC_S,   KC_F,   KC_G,   KC_H,                                         KC_J,   KC_K,   KC_L,   KC_SCLN,KC_QUOT,KC_NUHS,
    KC_LCTL,KC_NUBS,KC_Z,   KC_X,   KC_C,   KC_V,                                         KC_B,   KC_N,   KC_M,   KC_COMM,KC_DOT, KC_SLSH,
    AO_FN,  AO_SYMB,KC_LGUI,KC_DLR, KC_SPC,   KC_LSFT,KC_SPC,  AO_FN,   KC_TAB, KC_SPC, AO_MOVE,  KC_SPC, AO_SYMB,KC_ENT, KC_RBRC,AO_LCTL,
                                              AO_NUM, KC_RALT, KC_ENT,  AO_NUM, KC_RSFT,KC_RALT
  ),
  [_CTRL] = LAYOUT_fun_full_bottom_row(
    _______,_______,_______,_______,_______,_______,                                      _______,_______,F_PROCS,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,KC_LBRC,KC_Q,   _______,                                      KC_Z,   _______,_______,_______,_______,KC_E,
    _______,_______,_______,KC_L,   _______,KC_NUHS,                                      _______,_______,KC_F,   _______,_______,KC_H,
    _______,_______,KC_Y,   KC_M,   KC_SLSH,_______,                                      _______,_______,KC_X,   _______,_______,KC_C,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
  [_GUI] = LAYOUT_fun_full_bottom_row(
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,KC_SLSH,_______,                                      _______,_______,_______,_______,_______,KC_C,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
  [_MOVE] = LAYOUT_fun_full_bottom_row(
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      F_CLOSE,AO_CUT, AO_COPY,MV_LNUP,MV_LNDN,S_PASTE,
    _______,_______,_______,_______,_______,_______,                                      DL_LINE,KC_BSPC,KC_DEL, KC_PGUP,KC_PGDN,AO_PSTE,
    _______,_______,_______,MS_UP,  _______,_______,                                      KC_INS, KC_LEFT,KC_RGHT,KC_UP,  KC_DOWN,MS_WHLU,
    _______,_______,MS_LEFT,MS_DOWN,MS_RGHT,_______,                                      SL_WORD,MV_WDST,MV_WDEN,MV_LNST,MV_LNEN,MS_WHLD,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
  [_CONFIG] = LAYOUT_fun_full_bottom_row(
    KC_SLEP,QK_BOOT,_______,_______,_______,_______,                                      AO_MPLS,AO_MMNS,_______,RECSTOP,REPLAY2,RECORD2,
    _______,_______,_______,_______,RM_HUED,RM_HUEU,                                      KC_BRIU,KC_BRID,_______,_______,_______,_______,
    _______,_______,_______,_______,RM_PREV,RM_NEXT,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,RM_OFF, RM_ON,                                        _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,RM_VALD,RM_VALU,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
  [_FUNC] = LAYOUT_fun_full_bottom_row(
    KC_SCRL,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,KC_F24,
    _______,KC_F1,  KC_F2,  KC_F3,  KC_F4,  KC_F5,                                        KC_F15, KC_F10, KC_F11, KC_F12, KC_F19, KC_F23,
    _______,KC_F6,  KC_F7,  KC_F8,  KC_F9,  KC_F10,                                       KC_F14, KC_F7,  KC_F8,  KC_F9,  KC_F18, KC_F22,
    _______,KC_VOLU,KC_MUTE,KC_WBAK,KC_WFWD,KC_F11,                                       KC_F13, KC_F4,  KC_F5,  KC_F6,  KC_F17, KC_F21,
    _______,KC_VOLD,KC_MPRV,KC_MPLY,KC_MNXT,KC_F12,                                       _______,KC_F1,  KC_F2,  KC_F3,  KC_F16, KC_F20,
    _______,_______,KC_APP, _______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
  [_NUM] = LAYOUT_fun_full_bottom_row(
    KC_NUM, _______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,S(KC_EQL),
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,KC_6,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,KC_F9,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,KC_EQL,
    _______,_______,KC_CALC,_______,_______,  _______,_______,_______,  _______,_______,_______,  KC_0,   KC_P0,  KC_PENT,KC_PDOT,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
  [_SYMB] = LAYOUT_fun_full_bottom_row(
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,KC_APP, _______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),


  // TODO un AUEL code, similaire, mais avec des éléments tels que == ou != 
  // Éventuellement, créer un set de raccourcis utiles sur couche AO_AO pour CCD et VSCode.
/*
  [1] = LAYOUT_fun_full_bottom_row(
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
*/
  
};

/* Empty layer

  [] = LAYOUT_fun_full_bottom_row(
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,                                      _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,
                                              _______,_______,_______,  _______,_______,_______
  ),
*/