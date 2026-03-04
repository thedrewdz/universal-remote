#include "connect_state.h"
#include "message_bus.h"
#include "msg.h"
#include "ui_service.h"

ConnectState::ConnectState()
{
    name = "connect";
}

ConnectState::~ConnectState()
{
}

void ConnectState::onEnter()
{
    MessageBus& mb = MessageBus::getInstance();
    mb.add(this);
}

void ConnectState::onExit()
{
    MessageBus& mb = MessageBus::getInstance();
    mb.remove(this);
}

void ConnectState::build(lv_obj_t* scr, int16_t width, int16_t height)
{
    // Big centered label
    label = lv_label_create(scr);
    lv_label_set_text(label, "Waiting for a connection...");
    lv_obj_set_style_text_font(label, LV_FONT_DEFAULT, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(label);
}

void ConnectState::dispatch(uint8_t type, uint8_t* data, int length)
{
    printDebug("    (ConnectState.dispatch) data recevied.", 1);
    if (type != MSG_TYPE_CLIENT_DATA) return;

    //  deserialize incoming data
    char buffer[PAYLOAD_SIZE];
    uint16_t n = length;
    const Msg* m = reinterpret_cast<const Msg*>(data);
    //  get the text from the payload
    n = m->length;
    if (n > PAYLOAD_SIZE) n = PAYLOAD_SIZE;
    memcpy(buffer, m->payload, n);
    //  make sure its null terminated
    buffer[n] = '\0';
    //  show us
    char outbuf[n + 14];
    sprintf(outbuf, "Connected to %s.", buffer);
    printDebug("    (ConnectState.dispatch) Message: " + String(outbuf), 1);
    lv_label_set_text(label, outbuf);
    //  navigate after 5 more seconds
    if (!ready)
    {
        start = millis();
        ready = true;
        //  assuming we got what we wanted
        //  TODO: create message type for this
        MessageBus::getInstance().remove(this);
    }
}

void ConnectState::update(unsigned long t)
{
    if (!ready) return;
    unsigned long elapsed = t - start;
    //  after 5 seconds navigate to the connect view
    if (elapsed < 5000) return;
    //  prevent this being called more than once for whatever reason
    ready = false;
    ctrl_->dispatch({UIAction::Navigate, "home"});
}
