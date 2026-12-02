#pragma once

#include <Arduino.h>
#include "link/LineReader.h"
#include "master/LinkListener.h"
#include "master/LinkManager.h"
#include "master/TagRegistry.h"
#include "master/Console.h"

// Verbindt links, register en console met elkaar.
class MasterApp : public LinkListener
{
public:
    MasterApp();

    void begin();
    void update();

    // LinkListener
    void onLinkUp(SlaveLink &link) override;
    void onLinkDown(SlaveLink &link) override;
    void onEvent(SlaveLink &link, const Link::EventMessage &event) override;
    void onWarning(SlaveLink &link, const String &text) override;

private:
    LinkManager links;
    TagRegistry registry;
    Console console;
    LineReader commandReader;

    void handleCommand(const String &line);
};
