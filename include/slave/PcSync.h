#pragma once

#include <Arduino.h>
#include "storage/CSVManager.h"

// Verwerkt de commando's van tools/csv_sync.py (HELLO en SET).
class PcSync
{
public:
    PcSync(CSVManager &csv, Print &out);

    void handleLine(const String &line);

private:
    CSVManager &csv;
    Print &out;

    void handleHello();
    void handleSet(const String &line);
};
