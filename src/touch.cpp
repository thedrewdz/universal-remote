#include <Arduino.h>
#include <FT6336.h>
#include "touch.h"

// Backing storage for the externs
int16_t touch_last_x = 0;
int16_t touch_last_y = 0;

uint16_t touch_width = 0;
uint16_t touch_height = 0;
uint16_t touch_rotation = 0;
uint16_t touch_min_x = 0, touch_max_x = 0, touch_min_y = 0, touch_max_y = 0;

// Touch controller instance
static FT6336 ts(
    TOUCH_FT6336_SDA, TOUCH_FT6336_SCL,
    TOUCH_FT6336_INT, TOUCH_FT6336_RST,
    max(TOUCH_MAP_X1, TOUCH_MAP_X2),
    max(TOUCH_MAP_Y1, TOUCH_MAP_Y2));

void touch_init(uint16_t w, uint16_t h, uint8_t r)
{
    touch_width = w;
    touch_height = h;
    touch_rotation = r;

    // Map ranges depend on rotation
    switch (r)
    {
    case ROTATION_NORMAL:
    case ROTATION_INVERTED:
        touch_min_x = TOUCH_MAP_X1;
        touch_max_x = TOUCH_MAP_X2;
        touch_min_y = TOUCH_MAP_Y1;
        touch_max_y = TOUCH_MAP_Y2;
        break;
    case ROTATION_LEFT:
    case ROTATION_RIGHT:
        touch_min_x = TOUCH_MAP_Y1;
        touch_max_x = TOUCH_MAP_Y2;
        touch_min_y = TOUCH_MAP_X1;
        touch_max_y = TOUCH_MAP_X2;
        break;
    default:
        break;
    }

    ts.begin();
    ts.setRotation(r);
}

bool touch_touched()
{
    ts.read();
    if (ts.isTouched)
    {
        touch_last_x = map(ts.points[0].x, touch_min_x, touch_max_x, 0, touch_width - 1);
        touch_last_y = map(ts.points[0].y, touch_min_y, touch_max_y, 0, touch_height - 1);
        return true;
    }
    return false;
}

bool touch_has_signal()
{
    return true;
}

bool touch_released()
{
    // If you want a real release detector, track state here.
    return true;
}
