#pragma once

#include <Arduino.h>
#include "link/LineReader.h"
#include "master/MasterConfig.h"
#include "master/LinkListener.h"

struct LinkStats
{
    uint32_t frames = 0;      
    uint32_t events = 0;
    uint32_t heartbeats = 0;
    uint32_t badFrames = 0;   //'@'-regels met foute checksum of inhoud
    uint32_t ignoredLines = 0; //regels zonder '@' (debugtekst van de slave)
};

class SlaveLink
{
public:
    SlaveLink(size_t index, const MasterConfig::LinkConfig &config);

    void begin(LinkListener &listener);
    void poll(uint32_t now);

    // Vraagt de slave alle aanwezige tags opnieuw te melden.
    void sendSyncRequest();

    size_t index() const { return linkIndex; }
    const char *name() const { return config.name; }
    uint8_t expectedSlaveId() const { return config.expectedSlaveId; }
    bool online() const { return isOnline; }
    uint32_t lastSeen() const { return lastSeenMs; }
    uint8_t pepperCount() const { return reportedPepperCount; }
    const LinkStats &stats() const { return linkStats; }

private:
    size_t linkIndex;
    const MasterConfig::LinkConfig &config;

    HardwareSerial *serial = nullptr;
    LineReader reader;
    LinkListener *listener = nullptr;
    LinkStats linkStats;

    bool isOnline = false;
    uint32_t lastSeenMs = 0;
    uint32_t lastUptimeSec = 0;
    uint8_t reportedPepperCount = 0;
    bool mismatchReported = false;

    void handleLine(const String &line, uint32_t now);
    void markAlive(uint32_t now, bool restarted);
    void checkTimeout(uint32_t now);
};
