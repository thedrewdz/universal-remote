#pragma once

#include <Arduino.h>
#include <lvgl.h>
#include "ui_service.h"
#include "iui_controller.h"

class UIState
{
protected:
    IUIController* ctrl_ = nullptr;
  
public:
    String name;

    UIState() {}
    virtual ~UIState() {}

    void setController(IUIController* c) { ctrl_ = c; }
    virtual void build(lv_obj_t *screen, int16_t width, int16_t height) = 0;
    virtual void onEnter() {}
    virtual void onExit() {}
    virtual void update(unsigned long t) {}
};
