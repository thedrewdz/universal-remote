// =============================
// user_interface.h
// =============================
#pragma once

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <lvgl.h>

#include "touch.h"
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

class UserInterface
{
private:
    TFT_eSPI display = TFT_eSPI();

    lv_display_t *lv_disp = nullptr;
    lv_indev_t *lv_indev = nullptr;

    // single buffer; LVGL will render in partial mode
    static lv_color_t *s_draw_buf;

    // example UI elements
    lv_obj_t *label = nullptr;
    lv_obj_t *btn = nullptr;

    // static singleton so C callbacks can reach the C++ instance
    static UserInterface *s_instance;

    // ---- LVGL callbacks ----
    static void flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);
    static void touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data);
    static void on_btn_event(lv_event_t *e);
    uint32_t _last_ms = 0;

    // helpers
    void init_lvgl();
    void build_example_ui();

public:
    UserInterface();

    void initialize(); // call once in setup()
    void render();     // call frequently in loop()
};
