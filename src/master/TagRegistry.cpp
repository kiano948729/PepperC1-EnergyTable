#include "master/TagRegistry.h"

void TagRegistry::set(size_t link, uint8_t pepper, const String &uid, const String &consumption, const String &generation)
{
    for (size_t i = 0; i < entries_.size(); i++)
    {
        TagEntry &entry = entries_[i];

        if (entry.link == link && entry.pepper == pepper && entry.uid == uid)
        {
            entry.consumption = consumption;
            entry.generation = generation;
            return;
        }
    }

    entries_.push_back({link, pepper, uid, consumption, generation});
}

bool TagRegistry::remove(size_t link, uint8_t pepper, const String &uid)
{
    for (size_t i = 0; i < entries_.size(); i++)
    {
        const TagEntry &entry = entries_[i];

        if (entry.link == link && entry.pepper == pepper && entry.uid == uid)
        {
            entries_.erase(entries_.begin() + i);
            return true;
        }
    }

    return false;
}

void TagRegistry::clearLink(size_t link)
{
    for (size_t i = entries_.size(); i > 0; i--)
    {
        if (entries_[i - 1].link == link)
            entries_.erase(entries_.begin() + (i - 1));
    }
}

size_t TagRegistry::countForLink(size_t link) const
{
    size_t total = 0;

    for (size_t i = 0; i < entries_.size(); i++)
    {
        if (entries_[i].link == link)
            total++;
    }

    return total;
}
