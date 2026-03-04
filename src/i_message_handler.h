#pragma once

#include <Arduino.h>

struct IMessageHandler
{
    virtual ~IMessageHandler() = default;
    virtual void dispatch(uint8_t type, uint8_t *data, int length) = 0;
};
