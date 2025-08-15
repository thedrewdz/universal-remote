#include "user_interface.h"

// static storage
UserInterface *UserInterface::s_instance = nullptr;
lv_color_t *UserInterface::s_draw_buf = nullptr;

UserInterface::UserInterface() {}

void UserInterface::initialize()
{
    _last_ms = millis();
    s_instance = this;

    // --- Init TFT_eSPI ---
    display.init();
    display.setRotation(1); // landscape 480x320 on many 3.5" ILI9488; adjust to your panel
    display.fillScreen(WHITE);

    // --- Init touch (your existing helper) ---
    touch_init(display.width(), display.height(), display.getRotation());

    // --- Init LVGL and wire it to TFT & touch ---
    init_lvgl();

    // --- Build a very obvious example UI ---
    build_example_ui();
}

void UserInterface::init_lvgl()
{
    lv_init();

    // allocate a single draw buffer
    if (!s_draw_buf)
    {
        s_draw_buf = (lv_color_t *)heap_caps_malloc(DRAW_BUF_PIXELS * sizeof(lv_color_t), MALLOC_CAP_DMA);
        if (!s_draw_buf)
        {
            // fall back to regular malloc
            s_draw_buf = (lv_color_t *)malloc(DRAW_BUF_PIXELS * sizeof(lv_color_t));
        }
    }

    // ---- v9 display ----
    lv_disp = lv_display_create(display.width(), display.height());
    lv_display_set_driver_data(lv_disp, this); // recover TFT instance in flush

    // Tell LVGL how to copy rendered pixels to the screen
    lv_display_set_flush_cb(lv_disp, flush_cb);

    // Provide a buffer (partial render mode)
    lv_display_set_buffers(lv_disp,
                           s_draw_buf,
                           nullptr,
                           DRAW_BUF_PIXELS * sizeof(lv_color_t),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    // Optional: DPI / theme etc.
    // lv_display_set_rotation(lv_disp, TFT_ROTATION);

    // ---- v9 input device ----
    lv_indev = lv_indev_create();
    lv_indev_set_type(lv_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(lv_indev, touch_read_cb);
    lv_indev_set_display(lv_indev, lv_disp);
}

void UserInterface::build_example_ui()
{
    // simple full-screen container to show LVGL is drawing
    lv_obj_t *scr = lv_screen_active();

    // Big centered label
    label = lv_label_create(scr);
    lv_label_set_text(label, "Hello, LVGL!\nTap the big button →");
    lv_obj_set_style_text_font(label, LV_FONT_DEFAULT, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(label);

    // Large button at bottom
    btn = lv_btn_create(scr);
    lv_obj_set_size(btn, display.width() - 60, 80);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -16);
    lv_obj_add_event_cb(btn, on_btn_event, LV_EVENT_CLICKED, this);

    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Press me");
    lv_obj_center(btn_label);
}

void UserInterface::render()
{
    uint32_t now = millis();
    lv_tick_inc(now - _last_ms); // advance LVGL tick by elapsed ms
    _last_ms = now;

    // Pump LVGL; call this as often as possible from loop()
    // In Arduino you don't need to sleep here; if you prefer, delay(1) is fine
    lv_timer_handler();
}

// ---- LVGL callbacks ----
void UserInterface::flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    UserInterface *self = static_cast<UserInterface *>(lv_display_get_driver_data(disp));
    if (!self)
        return;

    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    self->display.startWrite();
    self->display.setAddrWindow(area->x1, area->y1, w, h);
    self->display.pushColors(reinterpret_cast<uint16_t *>(px_map), w * h, true);
    self->display.endWrite();

    lv_display_flush_ready(disp);
}

void UserInterface::touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    if (touch_touched())
    {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = touch_last_x;
        data->point.y = touch_last_y;
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

void UserInterface::on_btn_event(lv_event_t *e)
{
    // simple counter demo
    static uint32_t clicks = 0;
    UserInterface *self = static_cast<UserInterface *>(lv_event_get_user_data(e));
    clicks++;

    char buf[64];
    snprintf(buf, sizeof(buf), "Clicked %lu time%s", (unsigned long)clicks, clicks == 1 ? "" : "s");
    lv_label_set_text(self->label, buf);
    lv_obj_center(self->label);
}
