#ifndef INPUT_READING_H
#define INPUT_READING_H

#include "main.h"

#define NO_OF_BUTTONS 3

void button_reading(void);
unsigned char is_button_pressed(unsigned char index);
unsigned char is_button_pressed_1s(unsigned char index);

#endif
