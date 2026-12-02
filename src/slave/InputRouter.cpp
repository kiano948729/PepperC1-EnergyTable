#include "slave/InputRouter.h"

InputRouter::InputRouter(PcSync &pc, MasterLink &link)
    : pc(pc), link(link), pcReader(240), linkReader(240) {}

void InputRouter::poll(Stream &pcStream, Stream &linkStream)
{
    pcReader.poll(pcStream, [this](const String &line)
        { route(line); });

    if (&pcStream != &linkStream)
    {
        linkReader.poll(linkStream, [this](const String &line)
            { route(line); });
    }
}

void InputRouter::route(const String &line)
{
    if (line.startsWith("@"))
        link.handleLine(line);
    else
        pc.handleLine(line);
}
