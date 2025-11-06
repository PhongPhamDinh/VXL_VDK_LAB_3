#ifndef INPUT_PROCESSING_H
#define INPUT_PROCESSING_H

#include "main.h"
#include "input_reading.h"

enum Mode {MODE_NORMAL = 1, MODE_MOD_RED = 2, MODE_MOD_AMBER = 3, MODE_MOD_GREEN = 4};
enum TrafficState {ROAD1_RED_ROAD2_GREEN, ROAD1_RED_ROAD2_AMBER, ROAD1_GREEN_ROAD2_RED, ROAD1_AMBER_ROAD2_RED};

extern enum Mode current_mode;
extern enum TrafficState traffic_state;
extern int red_duration;
extern int amber_duration;
extern int green_duration;
extern int road1_timer;
extern int road2_timer;
extern int temp_value;
extern int state_timer;
extern uint8_t button_pressed[NO_OF_BUTTONS];
extern uint16_t auto_inc_counter;
extern int led_buffer[4];

void fsm_for_input_processing(void);
void fsm_traffic_light(void);
void set_traffic_lights(GPIO_PinState r1, GPIO_PinState a1, GPIO_PinState g1, GPIO_PinState r2, GPIO_PinState a2, GPIO_PinState g2);
void set_all_leds_off(void);
void update_led_buffer(void);

#endif
