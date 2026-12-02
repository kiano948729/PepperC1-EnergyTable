#include "slave/TagEventHandler.h"

TagEventHandler::TagEventHandler(SerialHandler &output, CSVManager &csv, MasterLink &link)
    : output(output), csv(csv), link(link) {}

void TagEventHandler::handle(uint8_t pepperNumber, const char *pepperName, const RFIDEvent &event)
{
    output.handleEvent(event, pepperName);

    if (event.added)
        registerInCsv(event.uid);

    sendToMaster(
        pepperNumber,
        event.added ? Link::EventType::Added : Link::EventType::Removed,
        event.uid,
        event.antenna);
}

void TagEventHandler::registerInCsv(const String &uid)
{
    if (!csv.isReady())
    {
        output.message("CSV ERROR: STORAGE NOT READY");
        return;
    }

    bool wasAdded = false;

    if (!csv.ensureTag(uid, wasAdded))
    {
        output.message("CSV ERROR: COULD NOT SAVE UID: " + uid);
        return;
    }

    output.message(
        wasAdded ? "CSV: NEW UID SAVED: " + uid
                 : "CSV: UID ALREADY EXISTS: " + uid);

    TagData data;

    if (csv.getTagData(uid, data))
    {
        output.message(
            "CONSUMPTION=" + data.consumption +
            " | GENERATION=" + data.generation);

        // Machineleesbare melding voor tools/csv_sync.py (ongewijzigd).
        Serial.println(
            "TAG\t" + data.uid + "\t" +
            data.consumption + "\t" +
            data.generation);
    }
}

void TagEventHandler::sendToMaster(uint8_t pepperNumber, Link::EventType type, const String &uid, uint8_t antenna)
{
    TagData data;
    data.uid = uid;

    if (csv.isReady())
        csv.getTagData(uid, data);

    link.sendEvent(pepperNumber, type, uid, data.consumption, data.generation, antenna);
}

void TagEventHandler::announcePresent(PepperBank &peppers)
{
    const int MAX_PRESENT = 50;
    String uids[MAX_PRESENT];

    for (size_t i = 0; i < peppers.count(); i++)
    {
        int count = peppers.presentUids(i, uids, MAX_PRESENT);

        for (int j = 0; j < count; j++)
        {
            sendToMaster((uint8_t)(i + 1), Link::EventType::Added, uids[j], 0);
        }
    }
}
