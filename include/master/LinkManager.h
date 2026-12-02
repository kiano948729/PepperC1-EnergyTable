#pragma once

#include <Arduino.h>
#include "master/MasterConfig.h"
#include "master/SlaveLink.h"

// Maakt een SlaveLink voor elke regel in MasterConfig::LINKS.
class LinkManager
{
public:
    void begin(LinkListener &listener);
    void update(uint32_t now);

    size_t count() const { return MasterConfig::LINK_COUNT; }
    SlaveLink &link(size_t index) { return *links[index]; }

private:
    SlaveLink *links[MasterConfig::LINK_COUNT] = {};
};
