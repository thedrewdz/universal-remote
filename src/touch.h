#pragma once
#include <stdint.h>

// Pin/config (keep here so it's visible project-wide)
#define TOUCH_FT6336
#define TOUCH_FT6336_SCL 25
#define TOUCH_FT6336_SDA 32
#define TOUCH_FT6336_INT -1
#define TOUCH_FT6336_RST 33
#define TOUCH_MAP_X1 0
#define TOUCH_MAP_X2 320
#define TOUCH_MAP_Y1 0
#define TOUCH_MAP_Y2 480

// Shared state (declared here; defined once in touch.cpp)
extern int16_t touch_last_x;
extern int16_t touch_last_y;

extern uint16_t touch_width;
extern uint16_t touch_height;
extern uint16_t touch_rotation;
extern uint16_t touch_min_x, touch_max_x, touch_min_y, touch_max_y;

// API
void touch_init(uint16_t w, uint16_t h, uint8_t r);
bool touch_touched();
bool touch_has_signal();
bool touch_released();
