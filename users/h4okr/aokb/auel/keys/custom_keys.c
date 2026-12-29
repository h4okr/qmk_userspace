#include QMK_KEYBOARD_H
#include "custom_keys.h"
#include "utilities.h"
#include "custom_keycodes.h"
#include "../layers/aokb_auel.h"
#include "../layers/aokb_dev.h"

#define ALTGR MOD_BIT(KC_RALT)
#define SHIFT MOD_BIT(KC_LSFT)
// Espace fine insécable U+202F : niveau Spe (Caps Lock) du pilote sur la barre d’espace.
#define NNBSP 0xFFFF

/** Substitution d’une touche AUEL, pour des modificateurs exacts. */
typedef struct {
  bool     code;      // vraie en mode _CODE, fausse en frappe courante
  uint8_t  key;       // touche physique (position AUEL en commentaire)
  uint8_t  mods;      // 0, ALTGR, SHIFT (l’une ou l’autre Maj) ou les deux
  uint16_t output[4]; // frappes émises, terminées par KC_NO si moins de quatre
} substitution_t;

static const substitution_t substitutions[] = {
  {false, KC_2,    0,             {KC_2, NNBSP}},                        // « suivi de l’espace fine
  {false, KC_3,    0,             {NNBSP, KC_3}},                        // » précédé de l’espace fine
  {true,  KC_L,    ALTGR | SHIFT, {RALT(KC_L), KC_6}},                   // AltGr+Maj+Q : <=
  {true,  KC_SCLN, ALTGR | SHIFT, {RALT(KC_SCLN), KC_6}},                // AltGr+Maj+P : >=
  {true,  KC_6,    SHIFT,         {KC_6, KC_6}},                         // Maj+= : ==
  {true,  KC_6,    ALTGR,         {KC_T, KC_6}},                         // AltGr+= : !=
  {true,  KC_6,    ALTGR | SHIFT, {KC_T, KC_6, KC_6}},                   // AltGr+Maj+= : !==
  {true,  KC_M,    ALTGR,         {KC_SPC, KC_6, RALT(KC_SCLN), KC_SPC}}, // AltGr+C : " => "
  {true,  KC_G,    0,             {RALT(KC_1)}},                         // ’ : apostrophe droite
  {true,  KC_H,    ALTGR | SHIFT, {RALT(KC_H), RALT(KC_H)}},             // AltGr+Maj+R : &&
  {true,  KC_J,    ALTGR | SHIFT, {RALT(KC_J), RALT(KC_J)}},             // AltGr+Maj+T : ||
  {true,  KC_8,    ALTGR,         {KC_8, RALT(KC_SCLN)}},                // AltGr+- : ->
};

/** Applique la substitution correspondant à la touche enfoncée ; renvoie faux si elle a eu lieu. */
static bool substitute(uint16_t keycode) {
  // Les niveaux Num et Spe du pilote donnent d’autres caractères ; _STD vise un autre pilote.
  if (layer_state_is(_NUM) || layer_state_is(_SYMB) || layer_state_is(_STD)) return true;

  const uint8_t saved = get_mods();
  uint8_t mods = saved | get_weak_mods();
  if (mods & MOD_MASK_SHIFT) mods = (mods & ~MOD_MASK_SHIFT) | SHIFT;

  for (uint8_t i = 0; i < ARRAY_SIZE(substitutions); i++) {
    const substitution_t *s = &substitutions[i];
    if (s->key != keycode || s->mods != mods || s->code != layer_state_is(_CODE)) continue;

    clear_mods();
    clear_weak_mods();
    send_keyboard_report();
    for (uint8_t j = 0; j < ARRAY_SIZE(s->output) && s->output[j] != KC_NO; j++) {
      if (s->output[j] == NNBSP) {
        register_code(KC_CAPS);
        tap_code(KC_SPC);
        unregister_code(KC_CAPS);
      } else {
        tap_code16(s->output[j]);
      }
    }
    set_mods(saved);
    send_keyboard_report();
    return false;
  }
  return true;
}

bool aokb_auel_custom_process_keys(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed && !substitute(keycode)) return false;

  switch (keycode) {
    case AO_BSLS:
      if (record->event.pressed) {
        register_code16(KC_N);
      } else {
        unregister_code16(KC_N);
      }
      return false;
    case AO_DBBS:
      if (record->event.pressed) {
        SEND_STRING(SS_RALT(SS_TAP(X_N)SS_TAP(X_N)));
      }
      return false;
    case AO_0:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P0);
      } else {
        unregister_code16(KC_P0);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_1:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P1);
      } else {
        unregister_code16(KC_P1);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_2:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P2);
      } else {
        unregister_code16(KC_P2);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_3:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P3);
      } else {
        unregister_code16(KC_P3);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_4:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P4);
      } else {
        unregister_code16(KC_P4);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_5:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P5);
      } else {
        unregister_code16(KC_P5);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_6:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P6);
      } else {
        unregister_code16(KC_P6);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_7:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P7);
      } else {
        unregister_code16(KC_P7);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_8:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P8);
      } else {
        unregister_code16(KC_P8);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_9:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_P9);
      } else {
        unregister_code16(KC_P9);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_PPLS:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_PPLS);
      } else {
        unregister_code16(KC_PPLS);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_PMNS:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_PMNS);
      } else {
        unregister_code16(KC_PMNS);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_PAST:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_PAST);
      } else {
        unregister_code16(KC_PAST);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
    case AO_PSLS:
      if (record->event.pressed) {
        unregister_code(KC_SCRL);
        register_code16(KC_PSLS);
      } else {
        unregister_code16(KC_PSLS);
        if (layer_state_is(_NUM)) register_code(KC_SCRL);
      }
      return false;
  }
  return true;
}