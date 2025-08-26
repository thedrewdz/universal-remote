#include "ui_service.h"
#include "home_state.h"
#include "ui_state.h"

HomeState::HomeState()
{
    name = "home";
}

HomeState::~HomeState()
{
}

void HomeState::onEnter() 
{

}

void HomeState::onExit() 
{
    
}

void HomeState::build(lv_obj_t *scr, int16_t width, int16_t height)
{
    lv_obj_t *lbl = lv_label_create(scr);
    lv_label_set_text(lbl, "Home");
    lv_obj_center(lbl);
}
