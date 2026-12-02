#pragma once

#include <Arduino.h>
#include "master/SlaveLink.h"
#include "master/TagRegistry.h"
#include "master/LinkManager.h"
#include "protocol/LinkMessage.h"

// Alle tekst naar de USB-console van de master.
// Doet niets als de console uit staat (UART0 gebruikt voor een link).
class Console
{
public:
    void begin();

    void info(const String &text);
    void linkState(const SlaveLink &link, bool online);
    void event(const SlaveLink &link, const Link::EventMessage &event);
    void warning(const SlaveLink &link, const String &text);
    void status(LinkManager &links, const TagRegistry &registry, uint32_t now);
};
