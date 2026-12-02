#include "slave/MasterLink.h"
#include "slave/SlaveConfig.h"
#include "protocol/LinkCodec.h"

MasterLink::MasterLink(uint8_t slaveId, uint8_t pepperCount)
    : slaveId(slaveId), pepperCount(pepperCount) {}

void MasterLink::begin(Stream &linkStream)
{
    stream = &linkStream;
    sendHeartbeat(millis());
}

void MasterLink::update(uint32_t now)
{
    if (stream && now - lastHeartbeat >= SlaveConfig::HEARTBEAT_MS)
        sendHeartbeat(now);
}

void MasterLink::sendHeartbeat(uint32_t now)
{
    lastHeartbeat = now;

    Link::HeartbeatMessage heartbeat;
    heartbeat.slaveId = slaveId;
    heartbeat.pepperCount = pepperCount;
    heartbeat.uptimeSec = now / 1000;

    if (stream)
        stream->println(LinkCodec::encodeHeartbeat(heartbeat));
}

void MasterLink::sendEvent(uint8_t pepper, Link::EventType type, const String &uid, const String &consumption, const String &generation, uint8_t &antenna)
{
    if (!stream)
        return;

    Link::EventMessage event;
    event.slaveId = slaveId;
    event.pepper = pepper;
    event.type = type;
    event.uid = uid;
    event.consumption = consumption;
    event.generation = generation;
    event.antenna = antenna;

    stream->println(LinkCodec::encodeEvent(event));
}

void MasterLink::handleLine(const String &line)
{
    Link::Message message;

    if (!LinkCodec::decode(line, message))
        return;

    if (message.kind == Link::MessageKind::SyncRequest && syncCallback)
        syncCallback();
}
