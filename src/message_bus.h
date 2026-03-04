#ifndef MESSAGE_BUS_H
#define MESSAGE_BUS_H

#include <vector>
#include <i_message_handler.h>

class MessageBus
{
private:
    std::vector<IMessageHandler*> _handlers;

    MessageBus();
    ~MessageBus();

public:
    MessageBus(const MessageBus&) = delete;
    MessageBus& operator=(const MessageBus&) = delete;
    MessageBus(MessageBus&&) = delete;
    MessageBus& operator=(MessageBus&&) = delete;

    static MessageBus& getInstance();

    void add(IMessageHandler *handler);
    void remove(IMessageHandler *handler);
    void dispatch(uint8_t type, uint8_t *data, int length);
};

#endif // MESSAGE_BUS_H
