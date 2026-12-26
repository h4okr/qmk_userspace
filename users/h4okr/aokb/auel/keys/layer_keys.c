#include QMK_KEYBOARD_H
#include "layer_keys.h"
#include "../layers/aokb_auel.h"
#include "custom_keycodes.h"

layer_state_t aokb_auel_tri_layer_state(layer_state_t state) {
    state = update_tri_layer_state(state, _BLUE, _NUM, _B_NUM);
    state = update_tri_layer_state(state, _BLUE, _SYMB, _B_SYM);
    state = update_tri_layer_state(state, _NUM, _SYMB, _NU_SY);
    state = update_tri_layer_state(state, _B_NUM, _B_SYM, _TRI);
    return state;
}

/** Maintient la couche _TEST et KC_PAUS tant que la touche est enfoncée. */
bool aokb_auel_layer_process_keys(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case AO_NUM:
            if (record->event.pressed) {
                layer_on(_NUM);
                register_code(KC_CAPS);
            } else {
                unregister_code(KC_CAPS);
                layer_off(_NUM);
            }
            return false;
        case AO_SYMB:
            if (record->event.pressed) {
                layer_on(_SYMB);
                register_code(KC_PAUS);
            } else {
                unregister_code(KC_PAUS);
                layer_off(_SYMB);
            }
    }
    return true;
}