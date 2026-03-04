#pragma once

#include "ui_state.h"
#include "../i_message_handler.h"

class ConnectState : public UIState, public IMessageHandler
{
private:
    lv_obj_t *label = nullptr;
    unsigned long start = 0;
    bool ready = false;

public:
    ConnectState();
    ~ConnectState();

    void build(lv_obj_t *screen, int16_t width, int16_t height) override;
    void onEnter() override;
    void onExit() override;
    void update(unsigned long t) override;
    
    //  IMessageHandlers interface
    void dispatch(uint8_t type, uint8_t *data, int length) override;
};
