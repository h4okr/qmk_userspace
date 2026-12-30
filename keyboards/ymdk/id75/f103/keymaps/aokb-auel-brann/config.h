#pragma once

// Cette carte n’a que 14 DEL, à l’encontre de la table de QMK (relevé sur le clavier, voir lighting.c) :
// 0 à 6 en bas, sous les colonnes 14, 13, 10, 8, 5, 3, 1 ; 7 à 13 en haut, sous les colonnes 0, 2, 5, 7, 9, 11, 13
#define AOKB_LIGHT_FEW_LEDS 14
#define AOKB_LIGHT_RIGHT_SPACE_LED 2 // colonne 10, sous l’espace droite

// Moins de DEL allumées que sur les autres ID75 : plafond doublé (48 dans la configuration commune)
#undef AOKB_LIGHT_LEVEL_MAX
#define AOKB_LIGHT_LEVEL_MAX 96
