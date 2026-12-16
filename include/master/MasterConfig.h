#pragma once

#include <Arduino.h>

// Een ESP32 heeft maar 3 hardware-UARTs:
//   UART2 -> vrij te kiezen pinnen (standaard 16/17)
//   UART1 -> vrij te kiezen pinnen (hier 25/26; de standaardpinnen 9/10 zitten aan het flash-geheugen)
//   UART0 -> GPIO3/GPIO1, dit is de USB-poort (console)
//
// De derde slave draait standaard op SOFTWARE-serial (pinnen 18/19), zodat de
// USB-console van de master blijft werken. De master doet verder weinig, dus
// dat is stabiel op 115200 baud.
//
// Alternatief: echte hardware-UART0 op pinnen 18/19 met -DMASTER_LINK3_ON_UART0
// in platformio.ini. Dan staat de USB-console van de master uit.

namespace MasterConfig
{
    // Waarde voor 'uart' die staat voor software-serial (geen hardware-UART).
    constexpr uint8_t SOFTWARE_UART = 255;

    struct LinkConfig
    {
        const char *name;
        uint8_t expectedSlaveId; // controle: welke SLAVE_ID hoort hier aan te hangen
        uint8_t uart;
        int8_t rx; // master RX  <- TX van de slave
        int8_t tx; // master TX  -> RX van de slave
    };

    constexpr LinkConfig LINKS[] = {
        {"SLAVE-1", 1, 2, 16, 17},
        {"SLAVE-2", 2, 1, 25, 26},
#ifdef MASTER_LINK3_ON_UART0
        {"SLAVE-3", 3, 0, 18, 19},
#else
        {"SLAVE-3", 3, SOFTWARE_UART, 18, 19},
        // {"SLAVE-4", 4, SOFTWARE_UART, 18, 19},

#endif
    };

    constexpr size_t LINK_COUNT = sizeof(LINKS) / sizeof(LINKS[0]);

#ifdef MASTER_LINK3_ON_UART0
    constexpr bool CONSOLE_ENABLED = false;
#else
    constexpr bool CONSOLE_ENABLED = true;
#endif

    constexpr uint32_t LINK_BAUD = 115200;
    constexpr uint32_t CONSOLE_BAUD = 115200;
    constexpr size_t LINK_RX_BUFFER = 512;

    // een slave telt als offline na zoveel ms zonder bericht (heartbeat = 2000 ms).
    constexpr uint32_t LINK_TIMEOUT_MS = 6500;
}
