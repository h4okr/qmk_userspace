#include QMK_KEYBOARD_H
#include "./layers.h"

float intensity = 0.10;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  //rgb_matrix_set_color_all(RGB_CYAN);
  switch (keycode) {
    case AO_BLU:
      if (record->event.pressed  && intensity < 1) {
        intensity += 0.01;
        return false;
      }
      break;
    case AO_BLD:
      if (record->event.pressed && intensity > 0) {
        intensity -= 0.01;
        return false;
      }
      break;
    case AO_BLON:
      if (record->event.pressed) {
        intensity = 0.05;
        return false;
      }
      break;
    case AO_BLOF:
      if (record->event.pressed) {
        intensity = 0;
        return false;
      }
      break;
  }
  return true;
}

  /*
bool rgb_matrix_indicators_user(void) {
  rgb_matrix_set_color_all(0x00, 0xb2*intensity, 0x20*intensity);
  uint8_t current_layer = get_highest_layer(layer_state);
  switch (current_layer) {
    case _UNIV_1:
      rgb_matrix_set_color_all(0x00, 0xb2*intensity, 0x20*intensity); // ao
      break;
    case _UNIV_2:
      rgb_matrix_set_color_all(0x00, 0x00, 0xbb*intensity); // blue
      break;
    case _MOVE:
      rgb_matrix_set_color_all(0xe5*intensity, 0x40*intensity, 0x00); // orange
      break;
    case _NUM:
      rgb_matrix_set_color_all(0x00, 0xbb*intensity, 0x00); // green
      break;
    case _FUNCTION:
      rgb_matrix_set_color_all(0xff*intensity, 0xfa*intensity, 0x00); // yellow
      break;
    case _CONFIG:
      rgb_matrix_set_color_all(0xbc*intensity, 0x00, 0x7d*intensity); // pink
      break;
  }
  if (IS_LAYER_ON(_UNIV_1)) { 
    rgb_matrix_set_color_all(RGB_CYAN);
  }
  if (IS_LAYER_ON(_UNIV_2)) { 
    rgb_matrix_set_color_all(RGB_BLUE);
  }
  if (IS_LAYER_ON(_NUM)) { 
    rgb_matrix_set_color_all(RGB_GREEN);
  }
  if (IS_LAYER_ON(_FUNCTION)) { 
    rgb_matrix_set_color_all(RGB_CHARTREUSE);
  }
  if (IS_LAYER_ON(_MOVE)) { 
    rgb_matrix_set_color_all(RGB_CORAL);
  }
  if (IS_LAYER_ON(_CONFIG)) { 
    rgb_matrix_set_color_all(RGB_PURPLE);
  }
  return true;
}
    */


// Light LEDs when keyboard layer is active
/*
bool rgb_matrix_indicators_user(void) {
   if (IS_LAYER_ON(0)) { 
     if (host_keyboard_led_state().caps_lock) {
        rgb_matrix_set_color_all(RGB_CYAN);
     }    
   }
   if (IS_LAYER_ON(1)) { 
     rgb_matrix_set_color_all(RGB_WHITE);
   }
   if (IS_LAYER_ON(2)) { 
     rgb_matrix_set_color_all(RGB_RED);
   }
   if (IS_LAYER_ON(3)) { 
     rgb_matrix_set_color_all(RGB_GREEN);
   }
   if (IS_LAYER_ON(4)) { 
     rgb_matrix_set_color_all(RGB_BLUE);
   }
   if (IS_LAYER_ON(5)) { 
     rgb_matrix_set_color_all(RGB_SPRINGGREEN);
   }
   if (IS_LAYER_ON(6)) { 
     rgb_matrix_set_color_all(RGB_CHARTREUSE);
   }
   if (IS_LAYER_ON(7)) { 
     rgb_matrix_set_color_all(RGB_PURPLE);
   }
   if (IS_LAYER_ON(8)) { 
     rgb_matrix_set_color_all(RGB_CORAL);
   }
   return true;
}
   */
/*
bool rgb_matrix_indicators_user(void) {
    // Test simple : tout en rouge
    rgb_matrix_set_color_all(255, 0, 0);
    return false;  // Important : return false pour écraser les effets
}
    */