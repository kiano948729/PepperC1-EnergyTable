#include "protocol/LinkCodec.h"

namespace
{
    const int MAX_PARTS = 8;

    // Haalt tekens weg die het formaat kapot zouden maken.
    String sanitize(const String &value)
    {
        String result = value;
        result.trim();

        for (unsigned int i = 0; i < result.length(); i++)
        {
            char c = result[i];

            if (c == Link::SEPARATOR || c == Link::CHECKSUM_MARK ||
                c == Link::START || c == '\r' || c == '\n')
            {
                result.setCharAt(i, '_');
            }
        }

        return result;
    }

    // Splitst op tabs en behoudt lege velden ("a\t\t" -> a, "", "").
    int splitTabs(const String &text, String *parts, int maxParts)
    {
        int count = 0;
        int start = 0;

        while (count < maxParts)
        {
            int pos = text.indexOf(Link::SEPARATOR, start);

            if (pos < 0)
            {
                parts[count++] = text.substring(start);
                return count;
            }

            parts[count++] = text.substring(start, pos);
            start = pos + 1;
        }

        return -1; // te veel velden
    }

    bool parseUInt(const String &text, uint32_t &value)
    {
        if (text.length() == 0 || text.length() > 10)
            return false;

        uint32_t result = 0;

        for (unsigned int i = 0; i < text.length(); i++)
        {
            char c = text[i];

            if (c < '0' || c > '9')
                return false;

            result = result * 10 + (uint32_t)(c - '0');
        }

        value = result;
        return true;
    }

    int hexValue(char c)
    {
        if (c >= '0' && c <= '9')
            return c - '0';
        if (c >= 'A' && c <= 'F')
            return c - 'A' + 10;
        if (c >= 'a' && c <= 'f')
            return c - 'a' + 10;
        return -1;
    }

    String frame(const String &payload)
    {
        const char *digits = "0123456789ABCDEF";
        uint8_t sum = LinkCodec::checksum(payload);

        String line;
        line += Link::START;
        line += payload;
        line += Link::CHECKSUM_MARK;
        line += digits[(sum >> 4) & 0x0F];
        line += digits[sum & 0x0F];

        return line;
    }

    bool decodeEvent(String *parts, int count, Link::Message &out)
    {
        if (count != 8)
            return false;

        uint32_t slaveId, pepper, antenna;

        if (!parseUInt(parts[1], slaveId) || slaveId > 255 ||
            !parseUInt(parts[2], pepper) || pepper > 255)
            return false;

        if (parts[3] == "ADD")
            out.event.type = Link::EventType::Added;
        else if (parts[3] == "REM")
            out.event.type = Link::EventType::Removed;
        else
            return false;

        if (parts[4].length() == 0)
            return false;

        if (!parseUInt(parts[7], antenna) || antenna > 255)
            return false;

        out.event.slaveId = (uint8_t)slaveId;
        out.event.pepper = (uint8_t)pepper;
        out.event.uid = parts[4];
        out.event.consumption = parts[5];
        out.event.generation = parts[6];
        out.event.antenna = (uint8_t)antenna;
        out.kind = Link::MessageKind::Event;

        return true;
    }

    bool decodeHeartbeat(String *parts, int count, Link::Message &out)
    {
        if (count != 4)
            return false;

        uint32_t slaveId, pepperCount, uptime;

        if (!parseUInt(parts[1], slaveId) || slaveId > 255 ||
            !parseUInt(parts[2], pepperCount) || pepperCount > 255 ||
            !parseUInt(parts[3], uptime))
            return false;

        out.heartbeat.slaveId = (uint8_t)slaveId;
        out.heartbeat.pepperCount = (uint8_t)pepperCount;
        out.heartbeat.uptimeSec = uptime;
        out.kind = Link::MessageKind::Heartbeat;

        return true;
    }
}

uint8_t LinkCodec::checksum(const String &payload)
{
    uint8_t sum = 0;

    for (unsigned int i = 0; i < payload.length(); i++)
        sum ^= (uint8_t)payload[i];

    return sum;
}

String LinkCodec::encodeEvent(const Link::EventMessage &event)
{
    String payload = Link::CMD_EVENT;
    payload += Link::SEPARATOR;
    payload += String((unsigned int)event.slaveId);
    payload += Link::SEPARATOR;
    payload += String((unsigned int)event.pepper);
    payload += Link::SEPARATOR;
    payload += (event.type == Link::EventType::Added) ? "ADD" : "REM";
    payload += Link::SEPARATOR;
    payload += sanitize(event.uid);
    payload += Link::SEPARATOR;
    payload += sanitize(event.consumption);
    payload += Link::SEPARATOR;
    payload += sanitize(event.generation);
    payload += Link::SEPARATOR;
    payload += String((unsigned int)event.antenna);

    return frame(payload);
}

String LinkCodec::encodeHeartbeat(const Link::HeartbeatMessage &heartbeat)
{
    String payload = Link::CMD_HEARTBEAT;
    payload += Link::SEPARATOR;
    payload += String((unsigned int)heartbeat.slaveId);
    payload += Link::SEPARATOR;
    payload += String((unsigned int)heartbeat.pepperCount);
    payload += Link::SEPARATOR;
    payload += String((unsigned long)heartbeat.uptimeSec);

    return frame(payload);
}

String LinkCodec::encodeSyncRequest()
{
    return frame(String(Link::CMD_SYNC_REQUEST));
}

bool LinkCodec::decode(const String &line, Link::Message &out)
{
    out = Link::Message();

    // Tolerant voor rommel voor het startteken (bijv. boot-meldingen).
    int start = line.indexOf(Link::START);
    int mark = line.lastIndexOf(Link::CHECKSUM_MARK);

    if (start < 0 || mark < start + 2 || (unsigned int)mark + 3 > line.length())
        return false;

    int high = hexValue(line[mark + 1]);
    int low = hexValue(line[mark + 2]);

    if (high < 0 || low < 0)
        return false;

    String payload = line.substring(start + 1, mark);

    if (checksum(payload) != (uint8_t)((high << 4) | low))
        return false;

    String parts[MAX_PARTS];
    int count = splitTabs(payload, parts, MAX_PARTS);

    if (count < 1)
        return false;

    if (parts[0] == Link::CMD_EVENT)
        return decodeEvent(parts, count, out);

    if (parts[0] == Link::CMD_HEARTBEAT)
        return decodeHeartbeat(parts, count, out);

    if (parts[0] == Link::CMD_SYNC_REQUEST && count == 1)
    {
        out.kind = Link::MessageKind::SyncRequest;
        return true;
    }

    return false;
}
