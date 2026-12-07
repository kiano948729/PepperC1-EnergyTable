#pragma once

#include <Arduino.h>

// sLAVE_ID komt uit platformio.ini (-DSLAVE_ID=1, 2, 3).
// alle slaves hebben exact dezelfde bekabeling; alleen de ID verschilt.

#ifndef SLAVE_ID
#define SLAVE_ID 1
#endif

namespace SlaveConfig
{
    constexpr uint8_t ID = SLAVE_ID;

    struct UartPort
    {
        uint8_t uart;
        int8_t rx;
        int8_t tx;
    };

    struct PepperPort
    {
        const char *name;
        UartPort port;
    };

    constexpr PepperPort PEPPERS[] = {
        {"PEPPER 1", {2, 16, 17}},
        //let op voor dat je upload let op welke Dpin je gebruikt voor de connectie tussen de slave <-> pepper c1
        //gebruik pinnen D18, D19 als er geen D16 en D17 beschikbaar is
    };

    constexpr size_t PEPPER_COUNT = sizeof(PEPPERS) / sizeof(PEPPERS[0]);
    constexpr uint32_t PEPPER_BAUD = 115200;

    constexpr UartPort MASTER_LINK = {1, 25, 26};
    constexpr uint32_t LINK_BAUD = 115200;
    constexpr uint32_t HEARTBEAT_MS = 2000;

    constexpr uint32_t PC_BAUD = 115200;

    constexpr uint8_t LED_PIN = 14;
    constexpr uint16_t LED_COUNT = 300;
    constexpr uint8_t LED_BRIGHTNESS = 80;

    constexpr bool pepperUsesUart(uint8_t uart, size_t index = 0)
    {
        return index < PEPPER_COUNT &&
               (PEPPERS[index].port.uart == uart ||
                pepperUsesUart(uart, index + 1));
    }

    static_assert(!pepperUsesUart(MASTER_LINK.uart),
                  "De link naar de master en een Pepper gebruiken dezelfde UART");
    static_assert(MASTER_LINK.uart != 0 || PEPPER_COUNT <= 2,
                  "Te veel Peppers voor het aantal vrije UARTs");
}
