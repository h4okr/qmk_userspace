#pragma once
#include QMK_KEYBOARD_H
#include "../layers/aokb_auel.h"

// native modifiers
#define AO_LCTL LM(_CTRL, MOD_LCTL)
#define AO_GUI  LM(_GUI, MOD_LGUI)
#define AO_LALT LM(_ALT, MOD_LALT)
#define AO_BLUE LM(_BLUE, MOD_RALT)

// utility layers
#define AO_STD  TG(_STD)
#define AO_CODE TG(_CODE) // frappe de développement
#define AO_FN   MO(_FUNC)
#define AO_MOVE TT(_MOVE)
#define AO_MMOV MO(_MOVE)
#define AO_CFG  MO(_CONFIG)
#define AO_AO   MO(_AO)

// functions
layer_state_t aokb_auel_tri_layer_state(layer_state_t state);
bool aokb_auel_layer_process_keys(uint16_t keycode, keyrecord_t *record);