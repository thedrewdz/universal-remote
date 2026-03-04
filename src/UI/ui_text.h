#pragma once
#include "ui_descriptor.h"

struct __attribute__((packed)) UIText : public UIDescriptor {
    uint8_t row = 0;
    uint8_t col = 0;
    uint8_t row_span = 1;
    uint8_t col_span = 1;
    char text[40]; // Adjust size as needed for your use case
};