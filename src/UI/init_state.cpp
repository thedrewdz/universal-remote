#include "ui_service.h"
#include "init_state.h"

InitState::InitState()
{
    name = "init";
}

InitState::~InitState()
{
}

void InitState::onEnter() 
{

}

void InitState::onExit() 
{

}

void InitState::build(lv_obj_t *scr, int16_t width, int16_t height)
{
    // Big centered label
    label = lv_label_create(scr);
    lv_label_set_text(label, "Univesal Remote");
    lv_obj_set_style_text_font(label, LV_FONT_DEFAULT, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(label);

    ready = true;
    start = millis();
    printDebug("(InitState.build) starting timeout: " + String(start), 0);
}

void InitState::update(unsigned long t)
{
    if (!ready || (t < start)) return;
    unsigned long elapsed = t - start;
    //  after 5 seconds navigate to the connect view
    if (elapsed < 5000)
    {
        return;
    }
    ready = false;
    printDebug("    (InitState.update) Timeout expired: " + String(t) + " - " + String(start) + " = " + String(elapsed), 0);
    if (ctrl_ == nullptr) 
    {
        printDebug("    (InitState.update) No control!", 1);
        return;
    }
    ctrl_->dispatch({UIAction::Navigate, "connect"});
}
