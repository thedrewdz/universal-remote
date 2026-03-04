#include "message_bus.h"
#include "debug.h"

MessageBus::MessageBus()
{
    printDebug("(MessageBus) created.", 1);
}

MessageBus::~MessageBus()
{
    printDebug("(MessageBus) destroyed.", 1);
}

MessageBus& MessageBus::getInstance() 
{
    static MessageBus instance;
    return instance;
}

void MessageBus::add(IMessageHandler *handler)
{
    //  check whether we already have this pointer
    for(IMessageHandler *h : _handlers) 
    {
        if (h == handler) return;
    }
    
    _handlers.push_back(handler);
}

void MessageBus::remove(IMessageHandler *handler)
{
    for (int i = 0; i < _handlers.size(); i++)
    {
        if (_handlers[i] != handler) continue;
        _handlers.erase(_handlers.begin() + i);
        break;
    }
}

void MessageBus::dispatch(uint8_t type, uint8_t *data, int length)
{
    //  no listeners
    if (_handlers.size() == 0) 
    {
        printDebug("(dispatch) Message received, no handlers.", 0);
        return;
    }
    //  dispatch the message to all handlers
    for (IMessageHandler *handler : _handlers)
    {
        if (handler == nullptr) continue;
        handler->dispatch(type, data, length);
    }
}
