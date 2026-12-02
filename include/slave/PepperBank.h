#pragma once

#include <Arduino.h>
#include "rfid/RFIDManager.h"
#include "slave/SlaveConfig.h"

// Beheert alle Pepper-readers van deze slave (uit SlaveConfig::PEPPERS).
class PepperBank
{
public:
    void begin();
    void update();

    size_t count() const { return SlaveConfig::PEPPER_COUNT; }
    const char *name(size_t index) const;

    bool getEvent(size_t index, RFIDEvent &event);
    int presentUids(size_t index, String *out, int maxCount) const;

private:
    HardwareSerial *serials[SlaveConfig::PEPPER_COUNT] = {};
    RFIDManager *readers[SlaveConfig::PEPPER_COUNT] = {};
};
