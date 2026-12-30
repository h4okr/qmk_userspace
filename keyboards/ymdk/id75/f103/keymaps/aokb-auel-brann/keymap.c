// Fondements de « bepoptimot-brann » (pouces, colonnes centrales) avec les lettres AUEL ; sans couche Spe.
#include "../../../../../../users/h4okr/aokb/auel/id75/common.c"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_AUEL] = LAYOUT_ortho_5x15(
    KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,      AO_CFG,  AO_FN,   KC_PSCR,   KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
    AO_NUM,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,      KC_HOME, KC_PGUP, KC_END,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC,
    KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,      KC_BSPC, KC_UP,   KC_DEL,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_NUBS, KC_Z,    KC_X,    KC_C,    KC_V,      KC_LEFT, KC_DOWN, KC_RGHT,   KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
    AO_LCTL, AO_LALT, AO_GUI,  AO_BLUE, KC_SPC,  KC_ENT,    KC_GRV,  KC_PGDN, KC_EQL,    KC_ENT,  KC_SPC,  AO_MMOV, AO_BLUE, AO_RCTL, KC_RSFT
  ),
  [_STD] = LAYOUT_ortho_5x15(
    KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,      KC_PGUP, AO_FN,   KC_PAUS,   KC_MINS, KC_7,    KC_8,    KC_9,    KC_0,    KC_6,
    KC_EQL,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,      KC_PGDN, AO_CFG,  KC_PSCR,   KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC,
    KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,      KC_BSPC, KC_GRV,  KC_DEL,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_NUBS, KC_Z,    KC_X,    KC_C,    KC_V,      KC_HOME, KC_UP,   KC_END,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
    KC_LCTL, KC_LALT, KC_LGUI, KC_RALT, KC_SPC,  KC_ENT,    KC_LEFT, KC_DOWN, KC_RGHT,   KC_ENT,  KC_SPC,  KC_RALT, KC_RALT, KC_RCTL, KC_RSFT
  ),
  [_CODE] = AOKB_ID75_EMPTY,
  [_GUI] = AOKB_ID75_GUI,
  [_CTRL] = AOKB_ID75_CTRL,
  [_ALT] = AOKB_ID75_EMPTY,
  [_FUNC] = LAYOUT_ortho_5x15(
    _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,     _______, _______, _______,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
    KC_F12,  _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______
  ),
  [_MOVE] = LAYOUT_ortho_5x15(
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   F_CLOSE, AO_CUT,  AO_COPY, MV_LNUP, MV_LNDN, S_PASTE,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   DL_LINE, KC_BSPC, KC_DEL,  KC_PGUP, KC_PGDN, AO_PSTE,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   KC_INS,  KC_LEFT, KC_RGHT, KC_UP,   KC_DOWN, MS_WHLU,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   SL_WORD, MV_WDST, MV_WDEN, MV_LNST, MV_LNEN, MS_WHLD,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, _______, _______, _______, _______, _______
  ),
  [_NUM] = LAYOUT_ortho_5x15(
    KC_NUM,  AO_1,    AO_2,    AO_3,    AO_4,    AO_5,      _______, _______, _______,   _______, _______, _______, _______, _______, _______,
    _______, AO_6,    AO_7,    AO_8,    AO_9,    AO_0,      _______, _______, _______,   _______, AO_7,    AO_8,    AO_9,    _______, _______,
    _______, AO_PSLS, AO_PAST, AO_PMNS, AO_PPLS, _______,   _______, _______, _______,   _______, AO_4,    AO_5,    AO_6,    _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, AO_1,    AO_2,    AO_3,    _______, _______,
    _______, _______, _______, _______, _______, _______,   _______, _______, _______,   _______, AO_0,    _______, _______, _______, _______
  ),
  [_CONFIG] = LAYOUT_ortho_5x15(
    AO_STD,  AO_CODE, _______, AO_L2OF, AO_L2ON, _______,   _______, _______, _______,   _______, KC_VOLU, KC_VOLD, _______, _______, QK_BOOT,
    _______, AO_GREK, _______, AO_L2D,  AO_L2U,  _______,   _______, _______, KC_MPLY,   _______, _______, _______, _______, _______, _______,
    _______, _______, _______, AO_L1OF, AO_L1ON, _______,   KC_MPRV, KC_MUTE, KC_MNXT,   AO_RUSS, _______, _______, _______, AO_PHON, _______,
    _______, _______, _______, AO_L1D,  AO_L1U,  _______,   _______, _______, _______,   _______, _______, _______, AO_GREK, _______, _______,
    _______, _______, _______, _______, AO_FRAN, _______,   _______, _______, _______,   _______, AO_FRAN, _______, _______, _______, _______
  ),
  [_BLUE] = LAYOUT_ortho_5x15( // Done
    _______,_______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,  _______,_______,_______,  _______,AO_BSLS,_______,_______,_______,_______,
    _______,_______,_______,_______,_______,_______,  _______,_______,_______,  _______,_______,_______,_______,_______,_______
  ),
};
