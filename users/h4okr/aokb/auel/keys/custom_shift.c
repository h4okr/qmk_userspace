#include "custom_keycodes.h"

const custom_shift_key_t custom_shift_keys[] = {
  // Shifted keys
  // AUEL
  {AO_BSLS, AO_DBBS},
  {AO_0, AO_0},
  {AO_1, S(KC_N)},
  {AO_2, S(KC_M)},
  {AO_3, S(KC_COMM)},
  {AO_4, S(KC_J)},
  {AO_5, S(KC_K)},
  {AO_6, S(KC_L)},
  {AO_7, S(KC_U)},
  {AO_8, S(KC_I)},
  {AO_9, S(KC_O)}
};

/*
uint8_t NUM_CUSTOM_SHIFT_KEYS =
    sizeof(custom_shift_keys) / sizeof(custom_shift_key_t);
*/