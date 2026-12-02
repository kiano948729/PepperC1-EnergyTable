#include "rfid/RFIDManager.h"

RFIDManager::RFIDManager(HardwareSerial &serial)
    : serial(serial) {}

void RFIDManager::begin()
{
    inputLine.reserve(320);
}

void RFIDManager::update()
{
    while (serial.available())
    {
        char c = serial.read();

        if (c == '\n' || c == '\r')
        {
            if (inputLine.length() > 0)
            {
                processLine(inputLine);
                inputLine = "";
            }
        }
        else
        {
            inputLine += c;

            if (inputLine.length() > 300)
            {
                inputLine = "";
            }
        }
    }

    unsigned long now = millis();

    for (int i = 0; i < tagCount; i++)
    {
        if (tags[i].present &&
            now - tags[i].lastSeen >= REMOVE_TIMEOUT)
        {
            tags[i].present = false;
            addEvent(tags[i].uid, false, 0);
        }
    }
}

void RFIDManager::processLine(String line)
{
    //UID uitlezen
    int uidPos = line.indexOf("UID: ");

    if (uidPos < 0)
        return;

    String uid = line.substring(uidPos + 5);

    int uidEnd = uid.indexOf(',');

    if (uidEnd >= 0)
        uid = uid.substring(0, uidEnd);

    uid.trim();

    if (uid.isEmpty())
        return;

    //zoek antenna(hoofdletterongevoelig)
    String lowerLine = line;
    lowerLine.toLowerCase();

    uint8_t antenna = 0;

    int antennaPos = lowerLine.indexOf("antenna:");

    if (antennaPos >= 0)
    {
        String antennaText = line.substring(antennaPos + 8);
        antennaText.trim();

        int antennaNumber = antennaText.toInt();

        if (antennaNumber >= 0 && antennaNumber <= 255)
        {
            antenna = (uint8_t)antennaNumber;
        }
    }

    //debug informatie
    Serial.println("[RFID PARSED] UID=" + uid + " | ANTENNA=" + String((unsigned int)antenna));

    if (antennaPos < 0)
    {
        Serial.println("[RFID WARNING] Antenna niet gevonden!");
    }

    unsigned long now = millis();

    //controleer of tag al bekend is
    for (int i = 0; i < tagCount; i++)
    {
        if (tags[i].uid == uid)
        {
            tags[i].lastSeen = now;

            if (!tags[i].present)
            {
                tags[i].present = true;
                addEvent(uid, true, antenna);
            }

            return;
        }
    }

    //nieuwe tag toevoegen
    if (tagCount >= MAX_TAGS)
        return;

    tags[tagCount] = {uid, now, true};
    tagCount++;

    addEvent(uid, true, antenna);
}

void RFIDManager::addEvent(const String &uid, bool added, uint8_t antenna)
{
    int next = (eventWrite + 1) % (MAX_TAGS * 2);

    if (next == eventRead)
        return;

    events[eventWrite] = {uid, added, antenna};
    eventWrite = next;
}

bool RFIDManager::getEvent(RFIDEvent &event)
{
    if (eventRead == eventWrite)
        return false;

    event = events[eventRead];
    eventRead = (eventRead + 1) % (MAX_TAGS * 2);

    return true;
}

int RFIDManager::getPresentUids(String *out, int maxCount) const
{
    int count = 0;

    for (int i = 0; i < tagCount && count < maxCount; i++)
    {
        if (tags[i].present)
            out[count++] = tags[i].uid;
    }

    return count;
}
