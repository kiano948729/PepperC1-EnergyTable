#pragma once

#include <Arduino.h>
#include <functional>
#include "protocol/LinkMessage.h"

// Slave-kant van de verbinding met de master.
// Verstuurt events en heartbeats en reageert op verzoeken van de master.
class MasterLink
{
public:
    using SyncCallback = std::function<void()>;

    MasterLink(uint8_t slaveId, uint8_t pepperCount);

    void onSyncRequest(const SyncCallback &callback) { syncCallback = callback; }

    // Koppelt de UART naar de master en stuurt direct een heartbeat.
    void begin(Stream &linkStream);

    // Periodieke heartbeat.
    void update(uint32_t now);

    void sendEvent(uint8_t pepper, Link::EventType type, const String &uid, const String &consumption, const String &generation, uint8_t &antenna);

    // Regel die van de master komt (begint met '@').
    void handleLine(const String &line);

private:
    Stream *stream = nullptr;
    uint8_t slaveId;
    uint8_t pepperCount;
    uint32_t lastHeartbeat = 0;
    SyncCallback syncCallback;

    void sendHeartbeat(uint32_t now);
};
