#pragma once
#include "msg.h"
#include "message_bus.h"

class MessageService
{
public:
    static MessageService &getInstance();
    void messageReceived(const uint8_t *data, int len);
    bool validate(const uint8_t *data, int len);

private:
    MessageService() = default;
    // Internal buffer and state
    std::vector<uint8_t> buffer;
    uint8_t messageType;
    uint16_t messageId = 0;
    uint16_t total = 0;
    uint8_t count = 0;

    void handleCompleteMessage(const uint8_t *data, uint16_t len);
};
