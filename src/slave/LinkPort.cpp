#include "slave/LinkPort.h"
#include "slave/SlaveConfig.h"

Stream &LinkPort::open()
{
    const SlaveConfig::UartPort &config = SlaveConfig::MASTER_LINK;

    if (config.uart == 0)
        return Serial; // gedeeld met USB; al gestart in setup()

    HardwareSerial *serial = new HardwareSerial(config.uart);
    serial->begin(SlaveConfig::LINK_BAUD, SERIAL_8N1, config.rx, config.tx);

    return *serial;
}
