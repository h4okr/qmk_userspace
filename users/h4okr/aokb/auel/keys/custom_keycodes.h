#pragma once
#include QMK_KEYBOARD_H
#include "../../../../../modules/h4okr/custom_shift_keys/custom_shift_keys.h"

enum custom_keycodes {
  // keys
  AO_BSLS = SAFE_RANGE, // backslash
  AO_DBBS, // doubled backslash (MAJ AO_BSLS)
  // Layer-Keys
  AO_NUM,
  AO_SYMB,
  // Commands, movements
  SL_WORD, // select word
  DL_LINE, // delete line
  MM_SLWD, // Mac Select word
  MM_DLLN, // Mac delete line
  // Dev — main keys
  DV_EQL,
  DV_INF,
  DV_SUP,
  // Dev — send string codes
  DV_DEQL, // ==
  DV_INFQ, // <=
  DV_SUPQ, // >=
  DV_NEQL, // !=
  DV_DNQL, // !==
  DV_ARRF, // " => ",
  DV_LNOT, // add ! before word,
  DV_APOS,
  // Cut/copy/paste
  AO_CUT,
  AO_COPY,
  AO_PSTE,
  // Lighting custom commands
  AO_BLU,
  AO_BLD,
  AO_BLOF,
  AO_BLON,
  // Special commands
  AO_LINK,
  AO_FRAN,
  AO_GREK,
  AO_RUSS,
  AO_PHON,
  // End of list mark
  AO_SAFE_RANGE
};
