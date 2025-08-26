// Msg.h
#pragma once
#include <stdint.h>
#include <string.h>

static const size_t MAX_DATA = 250; // conservative app-layer limit

enum : uint16_t
{
    NOW_DT_INFO = 0
};

struct __attribute__((packed)) Msg
{
    uint32_t timestamp;   // millis()
    uint16_t datatype;    // values above
    uint16_t length;      // bytes valid in payload
    uint8_t payload[242]; // 250 - 20-byte header = 230
};

static_assert(sizeof(Msg) == 250, "Msg must be exactly 250 bytes");

inline bool build(Msg &m, uint16_t datatype, const void *buf, uint16_t len, uint32_t nowMillis)
{
    if (len > sizeof(m.payload))
    {
        return false;
    }
    m.timestamp = nowMillis;
    m.datatype = datatype;
    m.length = len;
    if (len)
    {
        memcpy(m.payload, buf, len);
    }
    return true;
}

inline bool validate(const uint8_t *data, int rxLen)
{
    if (rxLen != (int)sizeof(Msg))
    {
        return false;
    }
    const Msg *m = reinterpret_cast<const Msg *>(data);
    return (m->length <= sizeof(m->payload));
}
