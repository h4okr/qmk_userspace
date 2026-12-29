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
  DV_APOS, // '
  // Cut/copy/paste
  AO_CUT,
  AO_COPY,
  AO_PSTE,
  // Lighting custom commands
  // Intensité 1 : toutes les couches sauf celles du groupe 2, langues et enregistrement
  AO_L1U,
  AO_L1D,
  AO_L1OF,
  AO_L1ON,
  // Intensité 2 : _STD, _CTRL, _ALT, _GUI
  AO_L2U,
  AO_L2D,
  AO_L2OF,
  AO_L2ON,
  // Special commands
  AO_LINK,
  AO_FRAN,
  AO_GREK,
  AO_RUSS,
  AO_PHON,
  // Numbers 
  AO_0,
  AO_1,
  AO_2,
  AO_3,
  AO_4,
  AO_5,
  AO_6,
  AO_7,
  AO_8,
  AO_9,
  AO_PPLS,
  AO_PMNS,
  AO_PAST,
  AO_PSLS,
  // End of list mark
  AO_SAFE_RANGE
};
