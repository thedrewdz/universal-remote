#pragma once

#include "ui_service.h"

class HomeState : public UIState 
{
public:
    HomeState();
    ~HomeState();

    void build(lv_obj_t *screen, int16_t width, int16_t height) override;
    void onEnter() override;
    void onExit() override;
};
