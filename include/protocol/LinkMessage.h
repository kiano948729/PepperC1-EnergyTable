#pragma once

#include <Arduino.h>

// Berichten tussen slave en master over UART.

// Elke regel heeft de vorm:
// @<COMMANDO>\t<veld>\t<veld>...*<XOR-checksum in 2 hex-tekens>\n
// Slave -> master:
//   @HB\t<slaveId>\t<pepperCount>\t<uptimeSec>*CC
//   @EVT\t<slaveId>\t<pepper>\t<ADD|REM>\t<uid>\t<consumption>\t<generation>*CC
// Master -> slave:
//@SYNCREQ*CC(slave moet alle aanwezige tags opnieuw melden)

namespace Link
{
    constexpr char START = '@';
    constexpr char SEPARATOR = '\t';
    constexpr char CHECKSUM_MARK = '*';

    constexpr const char *CMD_HEARTBEAT = "HB";
    constexpr const char *CMD_EVENT = "EVT";
    constexpr const char *CMD_SYNC_REQUEST = "SYNCREQ";

    enum class EventType : uint8_t
    {
        Added,
        Removed
    };

    enum class MessageKind : uint8_t
    {
        Invalid,
        Heartbeat,
        Event,
        SyncRequest
    };

    struct EventMessage
    {
        uint8_t slaveId = 0;
        uint8_t pepper = 0; // 1-based
        EventType type = EventType::Added;
        String uid;
        String consumption;
        String generation;
        uint8_t antenna = 0;
    };

    struct HeartbeatMessage
    {
        uint8_t slaveId = 0;
        uint8_t pepperCount = 0;
        uint32_t uptimeSec = 0;
    };

    struct Message
    {
        MessageKind kind = MessageKind::Invalid;
        EventMessage event;
        HeartbeatMessage heartbeat;
    };
}
