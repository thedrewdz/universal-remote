#include "message_service.h"
#include "debug.h"

MessageService& MessageService::getInstance()
{
    static MessageService instance;
    return instance;
}

bool MessageService::validate(const uint8_t* data, int len)
{
    if (len != (int)sizeof(Msg))
    {
        return false;
    }
    const Msg* m = reinterpret_cast<const Msg*>(data);
    return (m->length <= sizeof(m->payload));
}

void MessageService::messageReceived(const uint8_t* data, int len)
{
    if (!validate(data, len)) return;

    const Msg* m = reinterpret_cast<const Msg*>(data);
    if (m->packets == 1)
    {
        handleCompleteMessage(m->payload, m->length);
        return;
    }

    //  since we are only ever connected to a single client at a time,
    //  and since we assume that the client will only send one message at a time,
    //  we assume that if the client send a message with a different id, the old message is lost
    //  and we start over
    if (m->id != messageId)
    {
        uint16_t max = PAYLOAD_SIZE * m->packets;
        buffer.clear();
        //  size buffer to max possible message length
        buffer.resize(max, 0);
        messageId = m->id;
        messageType = m->datatype;
        count = 0;
        total = 0;
    }

    //  add data at the correct offset
    size_t offset = m->packetId * PAYLOAD_SIZE;
    if ((offset + m->length) > buffer.size())
    {
        printDebug("    (MessageService.messageReceived) Packet overflow detected. PacketId: " + String(m->packetId) +
                       ", Length: " + String(m->length) + ", Offset: " + String(offset) +
                       ", BufferSize: " + String(buffer.size()),
                   1);
        return;
    }
    memcpy(&buffer[offset], m->payload, m->length);
    total += m->length;
    count++;
    //  this is the last outstanding packet
    if (count == m->packets) handleCompleteMessage(buffer.data(), total);
}

void MessageService::handleCompleteMessage(const uint8_t* data, uint16_t len)
{
    MessageBus& bus = MessageBus::getInstance();
    bus.dispatch(messageType, const_cast<uint8_t*>(data), static_cast<int>(len));
}
