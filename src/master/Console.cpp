#include "master/Console.h"
#include "master/MasterConfig.h"

void Console::begin()
{
    if (MasterConfig::CONSOLE_ENABLED)
        Serial.begin(MasterConfig::CONSOLE_BAUD);
}

void Console::info(const String &text)
{
    if (MasterConfig::CONSOLE_ENABLED)
        Serial.println(text);
}

void Console::linkState(const SlaveLink &link, bool online)
{
    info("[" + String(link.name()) + "] " + (online ? "ONLINE" : "OFFLINE"));
}

void Console::event(const SlaveLink &link, const Link::EventMessage &event)
{
    String text = "[" + String(link.name()) + " | PEPPER " +
                  String((unsigned int)event.pepper) + "] ";

    if (event.type == Link::EventType::Added)
    {
        text += "OBJECT ADDED: " + event.uid +
                " | CONSUMPTION= " + event.consumption +
                " | GENERATION= " + event.generation +
                " | ANTENNA= " + event.antenna;
                //moet nog even kijken voor type antenna    
    }
    else
    {
        text += "OBJECT REMOVED: " + event.uid;
    }

    info(text);
}

void Console::warning(const SlaveLink &link, const String &text)
{
    info("[" + String(link.name()) + "] WARNING: " + text);
}

void Console::status(LinkManager &links, const TagRegistry &registry, uint32_t now)
{
    info("---------------- STATUS ----------------");

    for (size_t i = 0; i < links.count(); i++)
    {
        SlaveLink &link = links.link(i);
        const LinkStats &stats = link.stats();

        String line = String(link.name()) + ": " +
                      (link.online() ? "ONLINE" : "OFFLINE");

        if (link.online())
            line += " (last seen " + String((unsigned long)(now - link.lastSeen())) + " ms ago)";

        line += " | frames=" + String((unsigned long)stats.frames) +
                " events=" + String((unsigned long)stats.events) +
                " bad=" + String((unsigned long)stats.badFrames) +
                " ignored=" + String((unsigned long)stats.ignoredLines);

        info(line);

        const std::vector<TagEntry> &entries = registry.entries();

        for (size_t j = 0; j < entries.size(); j++)
        {
            const TagEntry &entry = entries[j];

            if (entry.link != i)
                continue;

            info("    PEPPER " + String((unsigned int)entry.pepper) + ": " + entry.uid +
                 " | CONSUMPTION=" + entry.consumption +
                 " | GENERATION=" + entry.generation);
        }
    }

    info("----------------------------------------");
}
