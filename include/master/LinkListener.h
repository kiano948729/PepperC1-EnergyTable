#pragma once

#include <Arduino.h>
#include "protocol/LinkMessage.h"

class SlaveLink;

// Wie naar de links luistert, implementeert deze interface.
class LinkListener
{
public:
    virtual ~LinkListener() {}

    virtual void onLinkUp(SlaveLink &link) = 0;
    virtual void onLinkDown(SlaveLink &link) = 0;
    virtual void onEvent(SlaveLink &link, const Link::EventMessage &event) = 0;
    virtual void onWarning(SlaveLink &link, const String &text) = 0;
};
