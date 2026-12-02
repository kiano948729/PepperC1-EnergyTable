#include "slave/PepperBank.h"

void PepperBank::begin()
{
    for (size_t i = 0; i < SlaveConfig::PEPPER_COUNT; i++)
    {
        const SlaveConfig::UartPort &port = SlaveConfig::PEPPERS[i].port;

        serials[i] = new HardwareSerial(port.uart);
        serials[i]->begin(SlaveConfig::PEPPER_BAUD, SERIAL_8N1, port.rx, port.tx);

        readers[i] = new RFIDManager(*serials[i]);
        readers[i]->begin();
    }
}

void PepperBank::update()
{
#ifdef PEPPER_RAW_DEBUG
    // Diagnose: alles wat de pepper stuurt ongefilterd op USB tonen.
    static uint32_t received[SlaveConfig::PEPPER_COUNT] = {};
    static uint32_t lastReport = 0;

    for (size_t i = 0; i < SlaveConfig::PEPPER_COUNT; i++)
    {
        while (serials[i] && serials[i]->available())
        {
            Serial.write((uint8_t)serials[i]->read());
            received[i]++;
        }
    }

    if (millis() - lastReport >= 3000)
    {
        lastReport = millis();

        for (size_t i = 0; i < SlaveConfig::PEPPER_COUNT; i++)
            Serial.println("[RAW " + String(SlaveConfig::PEPPERS[i].name) +
                           "] bytes ontvangen: " + String((unsigned long)received[i]));
    }

    return;
#endif

    for (size_t i = 0; i < SlaveConfig::PEPPER_COUNT; i++)
    {
        if (readers[i])
            readers[i]->update();
    }
}

const char *PepperBank::name(size_t index) const
{
    return index < SlaveConfig::PEPPER_COUNT ? SlaveConfig::PEPPERS[index].name : "?";
}

bool PepperBank::getEvent(size_t index, RFIDEvent &event)
{
    if (index >= SlaveConfig::PEPPER_COUNT || !readers[index])
        return false;

    return readers[index]->getEvent(event);
}

int PepperBank::presentUids(size_t index, String *out, int maxCount) const
{
    if (index >= SlaveConfig::PEPPER_COUNT || !readers[index])
        return 0;

    return readers[index]->getPresentUids(out, maxCount);
}
