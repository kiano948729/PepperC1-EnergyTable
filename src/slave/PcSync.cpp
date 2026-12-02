#include "slave/PcSync.h"

PcSync::PcSync(CSVManager &csv, Print &out)
    : csv(csv), out(out) {}

void PcSync::handleLine(const String &line)
{
    if (line == "HELLO")
        handleHello();
    else if (line.startsWith("SET\t"))
        handleSet(line);
}

void PcSync::handleHello()
{
    if (!csv.isReady())
    {
        out.println("SYNC_ERROR\tSTORAGE_NOT_READY");
        return;
    }

    out.println("SYNC_READY");

    // Stuur alle bestaande tags naar de computer.
    csv.sendAll(Serial);
}

void PcSync::handleSet(const String &line)
{
    int first = line.indexOf('\t');
    int second = line.indexOf('\t', first + 1);
    int third = line.indexOf('\t', second + 1);

    if (first < 0 || second < 0 || third < 0 || !csv.isReady())
    {
        out.println("SYNC_ERROR\tBAD_COMMAND_OR_STORAGE");
        return;
    }

    String uid = line.substring(first + 1, second);
    String consumption = line.substring(second + 1, third);
    String generation = line.substring(third + 1);

    uid.trim();
    consumption.trim();
    generation.trim();

    if (uid.length() == 0 ||
        uid.indexOf(',') >= 0 ||
        consumption.indexOf(',') >= 0 ||
        generation.indexOf(',') >= 0)
    {
        out.println("SYNC_ERROR\tINVALID_FIELD");
        return;
    }

    bool wasAdded = false;

    if (!csv.ensureTag(uid, wasAdded) ||
        !csv.updateTagData(uid, consumption, generation))
    {
        out.println("SYNC_ERROR\tWRITE_FAILED");
        return;
    }

    out.println("SYNC_OK");
}
