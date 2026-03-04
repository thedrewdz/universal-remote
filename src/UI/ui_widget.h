#pragma once
#include <Arduino.h>
#include "ui_descriptor.h"

struct __attribute__((packed)) UIWidget : public UIDescriptor
{
    /// @brief X position of the widget relative to its layout
    uint8_t x = 0;
    /// @brief Y position of the widget relative to its layout
    uint8_t y = 0;
    /// @brief Width of the widget relative to its layout. When this value is 0, the widget will expand to fill the available space.
    uint8_t width = 0;
    /// @brief Height of the widget relative to its layout. When this value is 0, the widget will expand to fill the available space.
    uint8_t height = 0;

    UIWidget() = default;
    UIWidget(uint8_t type);
};
