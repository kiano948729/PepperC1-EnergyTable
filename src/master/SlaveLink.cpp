#include "master/SlaveLink.h"
#include "protocol/LinkCodec.h"
#include <SoftwareSerial.h>

SlaveLink::SlaveLink(size_t index, const MasterConfig::LinkConfig &config)
    : linkIndex(index), config(config), reader(256) {}

void SlaveLink::begin(LinkListener &newListener)
{
    listener = &newListener;

    if (config.uart == MasterConfig::SOFTWARE_UART)
    {
        // Software-serial: geen hardware-UART nodig.
        EspSoftwareSerial::UART *soft = new EspSoftwareSerial::UART();
        soft->begin(
            MasterConfig::LINK_BAUD,
            SWSERIAL_8N1,
            config.rx,
            config.tx,
            false,
            MasterConfig::LINK_RX_BUFFER);
        serial = soft;
        return;
    }

    HardwareSerial *hard;

    if (config.uart == 0)
    {
        hard = &Serial; // UART0 bestaat al als Serial
    }
    else
    {
        hard = new HardwareSerial(config.uart);
    }

    hard->setRxBufferSize(MasterConfig::LINK_RX_BUFFER);
    hard->begin(MasterConfig::LINK_BAUD, SERIAL_8N1, config.rx, config.tx);
    serial = hard;
}

void SlaveLink::poll(uint32_t now)
{
    if (!serial)
        return;

    reader.poll(*serial, [this, now](const String &line)
        { handleLine(line, now); });

    checkTimeout(now);
}

void SlaveLink::sendSyncRequest()
{
    if (serial)
        serial->println(LinkCodec::encodeSyncRequest());
}

void SlaveLink::handleLine(const String &line, uint32_t now)
{
    // Debugtekst van de slave (zonder '@') negeren we stilletjes.
    if (line.indexOf(Link::START) < 0)
    {
        linkStats.ignoredLines++;
        return;
    }

    Link::Message message;

    if (!LinkCodec::decode(line, message))
    {
        linkStats.badFrames++;
        return;
    }

    linkStats.frames++;

    bool restarted = false;

    if (message.kind == Link::MessageKind::Heartbeat)
    {
        linkStats.heartbeats++;

        // Uptime die terugloopt = de slave is herstart.
        restarted = isOnline && message.heartbeat.uptimeSec < lastUptimeSec;
        lastUptimeSec = message.heartbeat.uptimeSec;
        reportedPepperCount = message.heartbeat.pepperCount;

        if (message.heartbeat.slaveId != config.expectedSlaveId && !mismatchReported)
        {
            mismatchReported = true;
            listener->onWarning(
                *this,
                "SLAVE ID MISMATCH: expected " + String((unsigned int)config.expectedSlaveId) +
                    ", slave reports " + String((unsigned int)message.heartbeat.slaveId));
        }
    }

    markAlive(now, restarted);

    if (message.kind == Link::MessageKind::Event)
    {
        linkStats.events++;
        listener->onEvent(*this, message.event);
    }
}

void SlaveLink::markAlive(uint32_t now, bool restarted)
{
    lastSeenMs = now;

    if (isOnline && !restarted)
        return;

    isOnline = true;
    listener->onLinkUp(*this);

    // Alles wat er al ligt opnieuw laten melden.
    sendSyncRequest();
}

void SlaveLink::checkTimeout(uint32_t now)
{
    if (!isOnline)
        return;

    if (now - lastSeenMs > MasterConfig::LINK_TIMEOUT_MS)
    {
        isOnline = false;
        lastUptimeSec = 0;
        listener->onLinkDown(*this);
    }
}
