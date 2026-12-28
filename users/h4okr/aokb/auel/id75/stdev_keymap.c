// Disposition « pseudosplit stdev » au format AUEL, commune aux cartes F103 et RP2040.
#include "common.c"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_AUEL] = LAYOUT_ortho_5x15(
    KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,      RECORD,  KC_UP,   REPLAY,    KC_MINS, KC_7,    KC_8,    KC_9,    KC_0,    KC_6,
    KC_PSCR, KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,      KC_LEFT, KC_DOWN, KC_RGHT,   KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC,
    KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,      KC_DEL,  KC_EQL,  KC_F12,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    AO_LALT, KC_NUBS, KC_Z,    KC_X,    KC_C,    KC_V,      KC_BSPC, AO_CFG,  KC_ENT,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
    AO_LCTL, KC_GRV,  AO_GUI,  AO_NUM,  KC_LSFT, KC_SPC,    AO_BLUE, AO_FN,   KC_RSFT,   KC_SPC,  AO_MOVE, AO_BLUE, KC_ENT,  AO_SYMB, AO_RCTL
  ),
  [_STD] = LAYOUT_ortho_5x15(
    KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,      RECORD,  KC_UP,   REPLAY,    KC_MINS, KC_7,    KC_8,    KC_9,    KC_0,    KC_6,
    KC_PSCR, KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,      KC_LEFT, KC_DOWN, KC_RGHT,   KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC,
    KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,      KC_DEL,  KC_EQL,  KC_F12,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LALT, KC_NUBS, KC_Z,    KC_X,    KC_C,    KC_V,      KC_BSPC, AO_CFG,  KC_ENT,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
    KC_LCTL, KC_GRV,  KC_LGUI, AO_NUM,  KC_LSFT, KC_SPC,    KC_RALT, AO_FN,   KC_RSFT,   KC_SPC,  AO_MOVE, KC_RALT, KC_ENT,  AO_SYMB, KC_RCTL
  ),
  [_CODE] = AOKB_ID75_EMPTY,
  [_GUI] = AOKB_ID75_GUI,
  [_CTRL] = AOKB_ID75_CTRL,
  [_ALT] = AOKB_ID75_EMPTY,
  [_BLUE] = AOKB_ID75_BLUE,
  [_NUM] = LAYOUT_ortho_5x15(
    KC_NUM,  _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, S(KC_EQL),
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, AO_7,    AO_8,    AO_9,    _______, KC_6,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, AO_4,    AO_5,    AO_6,    _______, KC_F9,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, AO_1,    AO_2,    AO_3,    _______, KC_EQL,
    _______, _______, KC_CALC, _______, _______, _______,   _______, _______, _______,   AO_0,    _______, AO_0,    KC_PENT, KC_X,    _______
  ),
  [_SYMB] = LAYOUT_ortho_5x15(
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, KC_APP,  _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______
  ),
  [_B_NUM] = AOKB_ID75_EMPTY,
  [_B_SYM] = AOKB_ID75_EMPTY,
  [_NU_SY] = AOKB_ID75_EMPTY,
  [_TRI] = AOKB_ID75_EMPTY,
  [_FUNC] = LAYOUT_ortho_5x15(
    KC_PAUS, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,     MS_BTN1, MS_UP,   MS_BTN2,   KC_F15,  KC_F10,  KC_F11,  KC_F12,  KC_F19,  KC_F23,
    _______, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,    MS_LEFT, MS_DOWN, MS_RGHT,   KC_F14,  KC_F7,   KC_F8,   KC_F9,   KC_F18,  KC_F22,
    _______, KC_VOLU, KC_MUTE, KC_WBAK, KC_WFWD, KC_F11,    MS_WHLU, _______, KC_F24,    KC_F13,  KC_F4,   KC_F5,   KC_F6,   KC_F17,  KC_F21,
    _______, KC_VOLD, KC_MPRV, KC_MPLY, KC_MNXT, KC_F12,    MS_WHLD, _______, _______,   _______, KC_F1,   KC_F2,   KC_F3,   KC_F16,  KC_F20,
    _______, _______, KC_APP,  _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______
  ),
  [_MOVE] = LAYOUT_ortho_5x15(
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   F_CLOSE, AO_CUT,  AO_COPY, MV_LNUP, MV_LNDN, S_PASTE,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   DL_LINE, KC_BSPC, KC_DEL,  KC_PGUP, KC_PGDN, AO_PSTE,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   KC_INS,  KC_LEFT, KC_RGHT, KC_UP,   KC_DOWN, MS_WHLU,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   SL_WORD, MV_WDST, MV_WDEN, MV_LNST, MV_LNEN, MS_WHLD,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______
  ),
  [_CONFIG] = LAYOUT_ortho_5x15(
    QK_BOOT, KC_SLEP, AO_CODE, AO_STD,  AO_L2OF, AO_L2ON,   RECORD2, RECSTOP, REPLAY2,   _______, KC_BRIU, KC_BRID, _______, _______, _______,
    _______, AO_GREK, _______, _______, AO_L2D,  AO_L2U,    _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, AO_L1OF, AO_L1ON,   _______, QK_LOCK, _______,   AO_RUSS, _______, _______, _______, AO_PHON, _______,
    _______, _______, _______, _______, AO_L1D,  AO_L1U,    _______, _______, _______,   _______, _______, _______, AO_GREK, _______, _______,
    _______, _______, _______, _______, _______, AO_FRAN,   _______, _______, _______,   AO_FRAN, _______, _______, _______, _______, _______
  ),
};
