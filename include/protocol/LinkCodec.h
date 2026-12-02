#pragma once

#include "protocol/LinkMessage.h"

// Zet berichten om naar regels en terug. geen hardware-code.
namespace LinkCodec
{
    String encodeEvent(const Link::EventMessage &event);
    String encodeHeartbeat(const Link::HeartbeatMessage &heartbeat);
    String encodeSyncRequest();

    // false bij een ongeldige regel of een verkeerde checksum.
    bool decode(const String &line, Link::Message &out);

    uint8_t checksum(const String &payload);
}
