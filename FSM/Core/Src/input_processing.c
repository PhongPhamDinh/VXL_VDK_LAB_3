#include "input_processing.h"
#include "input_reading.h"

void fsm_for_input_processing(void) {
  for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
    if (is_button_pressed(i) && !button_pressed[i]) {
      button_pressed[i] = 1;
      switch (i) {
        case 0: // Mode button
          current_mode = (current_mode == MODE_MOD_GREEN) ? MODE_NORMAL : (enum Mode)(current_mode + 1);
          if (current_mode == MODE_NORMAL) {
            traffic_state = ROAD1_RED_ROAD2_GREEN;
            road1_timer = red_duration;
            road2_timer = green_duration;
            state_timer = green_duration;
            set_traffic_lights(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET);
          } else {
            switch (current_mode) {
              case MODE_MOD_RED: temp_value = red_duration; break;
              case MODE_MOD_AMBER: temp_value = amber_duration; break;
              case MODE_MOD_GREEN: temp_value = green_duration; break;
              default: break;
            }
            set_all_leds_off();
          }
          update_led_buffer();
          break;
        case 1: // Increase button
          if (current_mode != MODE_NORMAL) {
            temp_value = (temp_value >= 99) ? 1 : temp_value + 1;
            update_led_buffer();
          }
          break;
        case 2: // Set button
          if (current_mode != MODE_NORMAL) {
            switch (current_mode) {
              case MODE_MOD_RED:
                red_duration = temp_value;
                green_duration = red_duration - amber_duration;
                if (green_duration < 1) green_duration = 1;
                break;
              case MODE_MOD_AMBER:
                amber_duration = temp_value;
                red_duration = green_duration + amber_duration;
                break;
              case MODE_MOD_GREEN:
                green_duration = temp_value;
                red_duration = green_duration + amber_duration;
                break;
              default: break;
            }
            update_led_buffer();
          }
          break;
      }
    } else if (!is_button_pressed(i)) {
      button_pressed[i] = 0;
    }
  }
  // Auto increase for button 1 long press
  if (current_mode != MODE_NORMAL && is_button_pressed_1s(1)) {
    auto_inc_counter++;
    if (auto_inc_counter >= 10) {
      auto_inc_counter = 0;
      temp_value = (temp_value >= 99) ? 1 : temp_value + 1;
      update_led_buffer();
    }
  } else {
    auto_inc_counter = 0;
  }
  fsm_traffic_light();
}

void fsm_traffic_light(void) {
  if (current_mode == MODE_NORMAL && state_timer <= 0) {
    switch (traffic_state) {
      case ROAD1_RED_ROAD2_GREEN:
        traffic_state = ROAD1_RED_ROAD2_AMBER;
        state_timer = amber_duration;
        set_traffic_lights(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET);
        road1_timer = red_duration;
        road2_timer = amber_duration;
        break;
      case ROAD1_RED_ROAD2_AMBER:
        traffic_state = ROAD1_GREEN_ROAD2_RED;
        state_timer = green_duration;
        set_traffic_lights(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET);
        road1_timer = green_duration;
        road2_timer = red_duration;
        break;
      case ROAD1_GREEN_ROAD2_RED:
        traffic_state = ROAD1_AMBER_ROAD2_RED;
        state_timer = amber_duration;
        set_traffic_lights(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET);
        road1_timer = amber_duration;
        road2_timer = red_duration;
        break;
      case ROAD1_AMBER_ROAD2_RED:
        traffic_state = ROAD1_RED_ROAD2_GREEN;
        state_timer = green_duration;
        set_traffic_lights(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET);
        road1_timer = red_duration;
        road2_timer = green_duration;
        break;
    }
    update_led_buffer();
  }
}

void set_traffic_lights(GPIO_PinState r1, GPIO_PinState a1, GPIO_PinState g1, GPIO_PinState r2, GPIO_PinState a2, GPIO_PinState g2) {
  HAL_GPIO_WritePin(GPIOA, LED_RED_1_Pin, (r1 == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, LED_AMBER_1_Pin, (a1 == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, LED_GREEN_1_Pin, (g1 == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, LED_RED_2_Pin, (r2 == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, LED_AMBER_2_Pin, (a2 == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, LED_GREEN_2_Pin, (g2 == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void set_all_leds_off(void) {
  set_traffic_lights(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET);
}

void update_led_buffer(void) {
  if (current_mode == MODE_NORMAL) {
    led_buffer[0] = road1_timer / 10;
    led_buffer[1] = road1_timer % 10;
    led_buffer[2] = road2_timer / 10;
    led_buffer[3] = road2_timer % 10;
  } else {
    led_buffer[0] = temp_value / 10;
    led_buffer[1] = temp_value % 10;
    led_buffer[2] = 0;
    led_buffer[3] = current_mode;
  }
}
