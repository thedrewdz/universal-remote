#pragma once

#include <lvgl.h>
#include "ui_event.h"

struct IUIController
{
    virtual ~IUIController() = default;
    virtual void dispatch(const UIEvent &e) = 0;
    virtual int16_t getWidth() const = 0;
    virtual int16_t getHeight() const = 0;
};
