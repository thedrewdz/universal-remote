#pragma once

#include <Arduino.h>
#include "ui_widget.h"

struct __attribute__((packed)) UILayout : public UIWidget
{
    UILayout() = default;
    UILayout(uint8_t type) : UIWidget(type) {}
};
