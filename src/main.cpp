//                   CS  DC/RS  RESET  SDI/MOSI  SCK  SDO/MISO  LED   CTP_INT  CTP_RST  CTP_SDA  CTP_SCL  VCC    GND
// ESP32-WROOM-32E:   15    2      27      13     14      12     21      -1       33       32       25      5V    GND

#include <Arduino.h>
#include <AceButton.h>
#include <NowService.h>
#include <NowServer.h>

#include "UI/ui_service.h"
#include "debug.h"
#include "ESP32Encoder.h"
#include "message_bus.h"
#include "ur_msg.h"
#include "message_service.h"

using namespace ace_button;

constexpr uint8_t BTN_PINS[] = {34, 4, 35, 22, 36, 23, 26}; // 34/35/36 need external pull-ups, 26 - rotaty encoder

constexpr int LED_1 = 16;
constexpr int LED_2 = 17;
constexpr int ENC_A = 18;
constexpr int ENC_B = 19;

AceButton buttons[sizeof(BTN_PINS)];
ESP32Encoder encoder;
NowService *service;
UIService ui;

String _macAddress;
uint8_t _macPointer[6];

int8_t encoderValue = 0;
bool bound = false;

typedef struct
{
    uint16_t len;
    uint8_t data[230];
} rxMsg;

QueueHandle_t rxQ;

#pragma region Templates

void handleEvent(AceButton *b, uint8_t eventType, uint8_t /*buttonState*/);
void onPeerFound(String info);
void onDataReceived(uint8_t *data, int length);
void serviceThread(void *pvParameters);
void sendData(uint8_t pin, bool down, bool up, bool click, bool doubleClick, bool hold);

#pragma endregion Templates

#pragma region Setup/Loop

void setup()
{
    Serial.begin(115200);
    printDebug("Setup...", 0);

    pinMode(LED_2, OUTPUT);
    pinMode(LED_1, OUTPUT);
    digitalWrite(LED_2, HIGH);

    printDebug("    Setting up the display...", 1);
    ui.initialize();

    printDebug("    Setting up the buttons...", 1);
    for (size_t i = 0; i < sizeof(BTN_PINS); ++i)
    {
        uint8_t pin = BTN_PINS[i];

        // 34/35/36 are input-only and have NO internal pullups → use external ~10kΩ to 3V3
        if (pin == 34 || pin == 35 || pin == 36)
        {
            pinMode(pin, INPUT);
        }
        else
        {
            pinMode(pin, INPUT_PULLUP);
        }

        buttons[i].init(pin, HIGH); //  HIGH is default with pullup
        ButtonConfig *cfg = buttons[i].getButtonConfig();
        cfg->setEventHandler(handleEvent);
        cfg->setFeature(ButtonConfig::kFeatureClick);
        cfg->setFeature(ButtonConfig::kFeatureDoubleClick);
        cfg->setFeature(ButtonConfig::kFeatureLongPress);
        cfg->setDebounceDelay(12);
        cfg->setClickDelay(250);
        cfg->setLongPressDelay(600);
    }
    printDebug("    Buttons ready, setting up encoder...", 1);

    //  setup the encoder
    ESP32Encoder::useInternalWeakPullResistors = puType::up; // if not using external pullups
    encoder.attachHalfQuad(18, 19);                          // A, B
    encoder.clearCount();

    printDebug("    Encoder ready, setting up NowService...", 1);

    rxQ = xQueueCreate(10, sizeof(rxMsg));
    xTaskCreatePinnedToCore(serviceThread, "Worker Loop", 2048, NULL, 1, NULL, 0);

    printDebug("Setup complete.", 0);
    ui.dispatch({UIAction::Navigate, "init"});
}

void loop()
{
    //  check each button
    for (auto &b : buttons)
        b.check(); // non-blocking; call as often as possible

    //  check the encoder
    int8_t v = encoder.getCount();
    if (v != encoderValue)
    {
        Serial.println(v);
        encoderValue = v;
    }

    //  get messages
    rxMsg msg;
    if (xQueueReceive(rxQ, &msg, 0) == pdTRUE)
    {
        uint8_t d[msg.len];
        memcpy(d, msg.data, msg.len);
        // MessageBus &messageBus = MessageBus::getInstance();
        // messageBus.dispatch(d, msg.len);
        MessageService &messageService = MessageService::getInstance();
        messageService.messageReceived(d, msg.len);
    }

    ui.render();
}

void serviceThread(void *pvParameters)
{
    service = new NowServer();
    service->initialize(onPeerFound, onDataReceived);
}

#pragma endregion Setup / Loop

#pragma region Callback/Event

void onPeerFound(String info)
{
    Serial.println("**** NOW BOUND: " + info);
    bound = true;
    digitalWrite(LED_1, HIGH);
    MessageBus &messageBus = MessageBus::getInstance();
    uint8_t d[info.length()];
    memcpy(d, info.c_str(), info.length());
    messageBus.dispatch(d, info.length());
}

void onDataReceived(uint8_t *data, int length)
{
    if (length <= 0)
        return;
    rxMsg msg{};
    msg.len = (length > 230) ? 230 : length;
    memcpy(msg.data, data, msg.len);
    xQueueSend(rxQ, &msg, 0);
}

void handleEvent(AceButton *b, uint8_t eventType, uint8_t /*buttonState*/)
{
    uint8_t pin = b->getPin();
    bool isDown = false, isUp = false, isClicked = false, isDouble = false, isHold = false;
    switch (eventType)
    {
    case AceButton::kEventPressed:
        isDown = true;
        break;
    case AceButton::kEventReleased:
        isUp = true;
        break;
    case AceButton::kEventClicked:
        isDown = isClicked = true;
        break;
    case AceButton::kEventDoubleClicked:
        isDown = isClicked = isDouble = true;
        break;
    case AceButton::kEventLongPressed:
        isDown = isClicked = isHold = true;
        break;
    }
    sendData(pin, isDown, isUp, isClicked, isDouble, isHold);
}

#pragma endregion Callback / Event

#pragma region Send/Receive Button Data

void sendData(uint8_t pin, bool isDown, bool isUp, bool isClicked, bool isDouble, bool isHold)
{
    //  find the button's index
    uint8_t index = 0;
    for (uint8_t i = 0; i < 7; i++)
    {
        if (BTN_PINS[i] == pin)
        {
            index = i;
            break;
        }
    }
    //  create the data 
    URMsg msg;
    msg.button = index;
    msg.isDown = isDown;
    msg.isUp = isUp;
    msg.isClicked = isClicked;
    msg.isDouble = isDouble;
    msg.isHold = isHold;
    msg.encoder = encoderValue;
    printDebug("    (sendData) Sending: " + String(index) + ", " + String(isDown) + ", " + String(isUp) + ", " + String(isClicked) + ", " + String(isDouble) + ", " + String(isHold) + ", Encoder: " + String(encoderValue), 1);
    //  send it
    int len = sizeof(URMsg);
    uint8_t buffer[sizeof(len)];
    memcpy(buffer, &msg, len);
    service->sendData(buffer, len);
}

#pragma endregion Send/Receive Button Data
