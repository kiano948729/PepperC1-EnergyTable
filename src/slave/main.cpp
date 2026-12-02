#include <Arduino.h>

#include "leds/LedManager.h"
#include "rfid/SerialHandler.h"
#include "storage/CSVManager.h"
#include "slave/SlaveConfig.h"
#include "slave/PepperBank.h"
#include "slave/MasterLink.h"
#include "slave/TagEventHandler.h"
#include "slave/PcSync.h"
#include "slave/InputRouter.h"
#include "slave/LedScene.h"
#include "slave/LinkPort.h"

SerialHandler output;
CSVManager csv;
PepperBank peppers;

MasterLink masterLink(SlaveConfig::ID, SlaveConfig::PEPPER_COUNT);
TagEventHandler tagEvents(output, csv, masterLink);
PcSync pcSync(csv, Serial);
InputRouter input(pcSync, masterLink);

// UART naar de master (wordt in setup() geopend).
Stream *linkStream = &Serial;

SectionComets leds(
    SlaveConfig::LED_PIN,
    SlaveConfig::LED_COUNT,
    SlaveConfig::LED_BRIGHTNESS);

void setup()
{
    Serial.begin(SlaveConfig::PC_BAUD);
    linkStream = &LinkPort::open();

    output.begin();

    output.message("INITIALIZING LITTLEFS...");

    if (csv.begin())
    {
        output.message("LITTLEFS READY");
        output.message("CSV STORAGE READY");
    }
    else
    {
        output.message("ERROR: LITTLEFS MOUNT FAILED");
        output.message("CHECK FILESYSTEM IMAGE");
    }

    peppers.begin();

    for (size_t i = 0; i < peppers.count(); i++)
        output.message(String(peppers.name(i)) + " CONNECTED");

    // De master mag vragen om alle aanwezige tags opnieuw te melden.
    masterLink.onSyncRequest([]()
        { tagEvents.announcePresent(peppers); });

    LedScene::setup(leds);

    masterLink.begin(*linkStream);

    output.message("SLAVE " + String(SlaveConfig::ID) + " READY");
}

void loop()
{
    // Commando's van de PC (csv_sync) en van de master.
    input.poll(Serial, *linkStream);

    peppers.update();

    for (size_t i = 0; i < peppers.count(); i++)
    {
        RFIDEvent event;

        while (peppers.getEvent(i, event))
            tagEvents.handle((uint8_t)(i + 1), peppers.name(i), event);
    }

    masterLink.update(millis());
    leds.update();
}
