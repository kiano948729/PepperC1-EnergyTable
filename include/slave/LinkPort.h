#pragma once

#include <Arduino.h>

// Opent de UART naar de master (SlaveConfig::MASTER_LINK).
// Bij UART0 wordt de USB-Serial hergebruikt.
namespace LinkPort
{
    Stream &open();
}
