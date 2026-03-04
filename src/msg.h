// Msg.h
#pragma once
#include <stdint.h>
#include <string.h>

static const size_t MAX_DATA = 250; // conservative app-layer limit
static const size_t PAYLOAD_SIZE = 239;

enum : uint8_t
{
    MSG_TYPE_CLIENT_DATA = 0
};

struct __attribute__((packed)) Msg
{
    uint32_t timestamp;             // millis()
    uint8_t datatype;               // message type
    uint16_t length;                // bytes valid in payload (for this packet)
    uint16_t id;                    // Unique message ID for grouping packets
    uint8_t packetId;               // Index of this packet (0-based)
    uint8_t packets;                // Total number of packets; last packet_id is count - 1
    uint8_t payload[PAYLOAD_SIZE];  // 250 - 11-byte header = 239
};

static_assert(sizeof(Msg) == 250, "Msg must be exactly 250 bytes");
