#pragma once

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <lvgl.h>
#include <vector>

#include "touch.h"
#include "ui_state.h"
#include "iui_controller.h"
#include "debug.h"

#define BLACK 0x0000
#define BLUE 0x001F
#define RED 0xF800
#define GREEN 0x07E0
#define CYAN 0x07FF
#define MAGENTA 0xF81F
#define YELLOW 0xFFE0
#define WHITE 0xFFFF

// You can keep these, LVGL picks up the actual width/height from the TFT at runtime
#define TFT_HOR_RES 480
#define TFT_VER_RES 320
#define TFT_ROTATION LV_DISPLAY_ROTATION_1
/* LVGL draws into this buffer. 1/10 screen usually works well. Size is in *pixels*. */
#define DRAW_BUF_PIXELS (TFT_HOR_RES * TFT_VER_RES / 10)

class UIService : public IUIController
{
private:
    TFT_eSPI display = TFT_eSPI();

    lv_display_t *lv_disp = nullptr;
    lv_indev_t *lv_indev = nullptr;

    // single buffer; LVGL will render in partial mode
    static lv_color_t *backBuffer;

    // static singleton so C callbacks can reach the C++ instance
    static UIService *s_instance;

    std::vector<std::unique_ptr<UIState>> _States;
    unsigned long _last_ms = 0;
    UIState *current_ = nullptr;
    lv_obj_t *current_screen_ = nullptr;

    static void flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);
    static void readTouch(lv_indev_t *indev, lv_indev_data_t *data);

    void createStates();

public:
    int16_t width;
    int16_t height;

    UIService();

    void initialize(); // call once in setup()
    void render();     // call frequently in loop()
    void setState(UIState *next);
    void setStateAsync(UIState *next);

    // IUiController implementation
    void dispatch(const UIEvent &e) override;
    int16_t getWidth() const override { return width; }
    int16_t getHeight() const override { return height; }
};
