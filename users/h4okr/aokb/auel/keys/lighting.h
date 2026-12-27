/**
 * Indicateurs lumineux sous les touches MS_BTN1 (couche, enregistrement) et MS_BTN2 (mode d’écriture).
 * Deux intensités, réglées par AO_L1U, AO_L1D, AO_L1OF, AO_L1ON et AO_L2…, mémorisées en EEPROM.
 */
#pragma once
#include QMK_KEYBOARD_H

/** Traite les codes AO_L1… et AO_L2… (monter, baisser, éteindre, allumer). */
bool aokb_auel_lighting_process_keys(uint16_t keycode, keyrecord_t *record);

/** À appeler une fois au démarrage, sur les deux moitiés. */
void aokb_auel_lighting_init(void);

/** À appeler à chaque tour de boucle : synchronise les moitiés et mémorise les réglages. */
void aokb_auel_lighting_task(void);
