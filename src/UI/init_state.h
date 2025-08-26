#pragma once

#include "ui_state.h"

class InitState : public UIState
{
private:
    lv_obj_t *label = nullptr;
    bool ready = false;
    uint32_t start = 0;

public:
    InitState();
    ~InitState();

    void build(lv_obj_t *screen, int16_t width, int16_t height) override;
    void onEnter() override;
    void onExit() override;
    void update(unsigned long t) override;
};
