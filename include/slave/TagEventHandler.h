#pragma once

#include <Arduino.h>
#include "rfid/RFIDManager.h"
#include "rfid/SerialHandler.h"
#include "storage/CSVManager.h"
#include "slave/MasterLink.h"
#include "slave/PepperBank.h"

// Verwerkt een tag-event van een pepper:
//  registreert nieuwe UID's in de CSV
//  stuurt het event met consumption/generation naar de master
class TagEventHandler
{
public:
    TagEventHandler(SerialHandler &output, CSVManager &csv, MasterLink &link);

    // pepperNumber is 1-based.
    void handle(uint8_t pepperNumber, const char *pepperName, const RFIDEvent &event);

    // meldt alle nu aanwezige tags opnieuw aan de master (na @SYNCREQ).
    void announcePresent(PepperBank &peppers);

private:
    SerialHandler &output;
    CSVManager &csv;
    MasterLink &link;

    void registerInCsv(const String &uid);
    void sendToMaster(uint8_t pepperNumber, Link::EventType type, const String &uid, uint8_t antenna);
};
