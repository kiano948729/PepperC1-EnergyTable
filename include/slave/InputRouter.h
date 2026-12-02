#pragma once

#include <Arduino.h>
#include "link/LineReader.h"
#include "slave/PcSync.h"
#include "slave/MasterLink.h"

class InputRouter
{
public:
    InputRouter(PcSync &pc, MasterLink &link);

    void poll(Stream &pcStream, Stream &linkStream);

private:
    PcSync &pc;
    MasterLink &link;
    LineReader pcReader;
    LineReader linkReader;

    void route(const String &line);
};
