#pragma once

#include <Arduino.h>

struct __attribute__((packed)) UIDescriptor
{
    uint8_t version = 1;
    uint8_t type = 0;
    char title[20];

    UIDescriptor() = default;
    UIDescriptor(uint8_t type);
};
