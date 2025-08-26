#include "ui_service.h"
#include "init_state.h"
#include "connect_state.h"
#include "home_state.h"

// static storage
UIService *UIService::s_instance = nullptr;
lv_color_t *UIService::backBuffer = nullptr;

UIService::UIService() {}

#pragma region Initialization

void UIService::initialize()
{
    _last_ms = millis();
    s_instance = this;

    //  initialize our display and driver
    display.init();
    display.setRotation(1); // landscape 480x320 on many 3.5" ILI9488; adjust to your panel
    display.fillScreen(WHITE);
    width = display.width();
    height = display.height();

    //  initialize touch
    touch_init(display.width(), display.height(), display.getRotation());

    //  initialize lvgl and wire it to touch, etc
    lv_init();

    // allocate a single draw buffer
    if (!backBuffer)
    {
        backBuffer = (lv_color_t *)heap_caps_malloc(DRAW_BUF_PIXELS * sizeof(lv_color_t), MALLOC_CAP_DMA);
        if (!backBuffer)
        {
            // fall back to regular malloc
            backBuffer = (lv_color_t *)malloc(DRAW_BUF_PIXELS * sizeof(lv_color_t));
        }
    }

    //  create display
    lv_disp = lv_display_create(display.width(), display.height());
    lv_display_set_driver_data(lv_disp, this); // recover TFT instance in flush

    //  wire up blit function
    lv_display_set_flush_cb(lv_disp, flush);

    //  provide a buffer (partial render mode)
    lv_display_set_buffers(lv_disp, backBuffer, nullptr, DRAW_BUF_PIXELS * sizeof(lv_color_t), LV_DISPLAY_RENDER_MODE_PARTIAL);

    //  create input device/touch
    lv_indev = lv_indev_create();
    lv_indev_set_type(lv_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(lv_indev, readTouch);
    lv_indev_set_display(lv_indev, lv_disp);

    //  create states
    createStates();
}

void UIService::createStates()
{
    //  init state
    _States.push_back(std::unique_ptr<UIState>(new InitState()));
    //  connect state
    _States.push_back(std::unique_ptr<UIState>(new ConnectState()));
    //  home state
    _States.push_back(std::unique_ptr<UIState>(new HomeState()));
}

#pragma endregion Initialization

#pragma region Set State

void UIService::setState(UIState *next)
{
    next->setController(this);

    //  create a screen for the new UI
    lv_obj_t *new_scr = lv_obj_create(nullptr);
    next->build(new_scr, width, height);

    //  make the new screen active
    lv_screen_load(new_scr);

    //  destroy the previous screen
    if (current_)
    {
        current_->onExit();
    }
    if (current_screen_)
    {
        lv_obj_delete(current_screen_);
    }

    //  make sure we have a pointer to our current screen
    current_screen_ = new_scr;
    current_ = next;
    current_->onEnter();
}

static void switchState(void *p)
{
    auto pair = static_cast<std::pair<UIService *, UIState *> *>(p);
    pair->first->setState(pair->second);
    delete pair;
}

void UIService::setStateAsync(UIState *next)
{
    lv_async_call(switchState, new std::pair<UIService *, UIState *>(this, next));
}

void UIService::render()
{
    unsigned long now = millis();
    unsigned long elapsed = now - _last_ms;
    lv_tick_inc(elapsed); // advance LVGL tick by elapsed ms
    _last_ms = now;

    // Pump LVGL; call this as often as possible from loop()
    // In Arduino you don't need to sleep here; if you prefer, delay(1) is fine
    lv_timer_handler();

    //  handle any time driven actions
    if (current_)
    {
        now = millis();
        current_->update(now);
    }
}

#pragma endregion Set State

#pragma region Callbacks

void UIService::flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    UIService *self = static_cast<UIService *>(lv_display_get_driver_data(disp));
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

void UIService::readTouch(lv_indev_t *indev, lv_indev_data_t *data)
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

#pragma endregion Callbacks

#pragma region Handle Events

void UIService::dispatch(const UIEvent &e)
{
    if (e.action == UIAction::Navigate)
    {
        //  find the requested state
        for (auto &state : _States)
        {
            if (state->name == e.route)
            {
                setStateAsync(state.get());
                return;
            }
        }
    }
    printDebug("(UIService.dispatch) Event not handled.", 0);
}

#pragma endregion Handle Events