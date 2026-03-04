#pragma once
#include "ui_widget.h"

struct __attribute__((packed)) UIButton : public UIWidget {
    uint8_t btn_id = 0; // For hard buttons, 0-5; for soft, custom
    uint8_t row = 0;
    uint8_t col = 0;
    uint8_t row_span = 1;
    uint8_t col_span = 1;
};