#ifndef JOYSTICK_H
#define JOYSTICK_H

#include "main.h"

typedef struct
{
	uint16_t x;
	uint16_t y;

	uint8_t button;
} Joystick_t;

void Joystick_Update(void);

Joystick_t* Joystick_GetState(void);

#endif
