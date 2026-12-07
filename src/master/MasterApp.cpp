#include "master/MasterApp.h"

MasterApp::MasterApp()
    : commandReader(64) {}

void MasterApp::begin()
{
    console.begin();
    console.info("MASTER STARTING...");

    links.begin(*this);

    for (size_t i = 0; i < links.count(); i++)
    {
        const MasterConfig::LinkConfig &config = MasterConfig::LINKS[i];

        String uartName = config.uart == MasterConfig::SOFTWARE_UART
            ? String("SOFTWARE-SERIAL")
            : "UART" + String((unsigned int)config.uart);

        console.info(
            "LINK " + String(config.name) +
            ": " + uartName +
            " RX=" + String((int)config.rx) +
            " TX=" + String((int)config.tx));
    }

    console.info("MASTER READY (type STATUS for an overview)");
}

void MasterApp::update()
{
    uint32_t now = millis();

    links.update(now);

    if (MasterConfig::CONSOLE_ENABLED)
    {
        commandReader.poll(Serial, [this](const String &line)
            { handleCommand(line); });
    }
}

void MasterApp::onLinkUp(SlaveLink &link)
{
    // Oude gegevens van deze slave zijn niet meer betrouwbaar.
    registry.clearLink(link.index());
    console.linkState(link, true);
}

void MasterApp::onLinkDown(SlaveLink &link)
{
    registry.clearLink(link.index());
    console.linkState(link, false);
}

void MasterApp::onEvent(SlaveLink &link, const Link::EventMessage &event)
{
    // De data hoort bij de poort waar hij binnenkomt, niet bij een id in het bericht.
    if (event.type == Link::EventType::Added)
        registry.set(link.index(), event.pepper, event.uid, event.consumption, event.generation);
    else
        registry.remove(link.index(), event.pepper, event.uid);

    console.event(link, event);
}

void MasterApp::onWarning(SlaveLink &link, const String &text)
{
    console.warning(link, text);
}

void MasterApp::handleCommand(const String &line)
{
    String command = line;
    command.trim();
    command.toUpperCase();

    if (command == "STATUS")
        console.status(links, registry, millis());
}
