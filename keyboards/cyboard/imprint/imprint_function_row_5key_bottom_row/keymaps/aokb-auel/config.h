#pragma once

#define LAYER_STATE_32BIT

// Transactions recopiant le mode d’écriture et l’éclairage vers la moitié esclave
#define SPLIT_TRANSACTION_IDS_USER AOKB_SYNC_SCRIPT, AOKB_SYNC_LIGHT

// Recopie les couches actives vers la moitié esclave (indicateurs lumineux)
#define SPLIT_LAYER_STATE_ENABLE

#define TAPPING_TOGGLE 2

#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD