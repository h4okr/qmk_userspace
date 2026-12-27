/** Modes d’écriture (grec, russe, phonétique) : préfixe les frappes de la touche morte du pilote AUEL. */
#pragma once
#include QMK_KEYBOARD_H

/** Même ordre que MODES dans tools/gen_script_table.py, après SCRIPT_LATIN. */
typedef enum { SCRIPT_LATIN, SCRIPT_GREEK, SCRIPT_RUSSIAN, SCRIPT_PHONETIC } script_t;

/** Mode d’écriture courant, connu des deux moitiés. */
script_t aokb_auel_script_current(void);

/** Change de mode sur AO_FRAN, AO_GREK, AO_RUSS, AO_PHON ; sinon émet la touche morte si la frappe le requiert. */
bool aokb_auel_script_process_keys(uint16_t keycode, keyrecord_t *record);

/** Relâche aussitôt une frappe préfixée : sa répétition automatique produirait des lettres latines. */
void aokb_auel_script_post_process_keys(uint16_t keycode, keyrecord_t *record);

/** À appeler une fois au démarrage, sur les deux moitiés. */
void aokb_auel_script_sync_init(void);

/** À appeler à chaque tour de boucle : le maître recopie le mode vers l’esclave. */
void aokb_auel_script_sync_task(void);
