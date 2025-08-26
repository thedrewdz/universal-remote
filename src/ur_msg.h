#pragma once

#include <stdint.h>
#include <string.h>

struct __attribute__((packed)) URMsg
{
    uint32_t timestamp;
    uint8_t version = 1;
    uint8_t button;
    bool isDown;
    bool isUp;
    bool isClicked;
    bool isDouble;
    bool isHold;
    int16_t encoder;        //  value from -255 to 255
};

static_assert(sizeof(URMsg) == 13, "URMsg must be exactly 23 bytes long");
