#pragma once

#include <Arduino.h>
#include <vector>

struct TagEntry
{
    size_t link;   // index van de link (de poort waar de data binnenkomt)
    uint8_t pepper; // 1-based
    String uid;
    String consumption;
    String generation;
};

// Houdt bij welke tags er nu op welke slave en pepper liggen.
class TagRegistry
{
public:
    void set(size_t link, uint8_t pepper, const String &uid, const String &consumption, const String &generation);

    bool remove(size_t link, uint8_t pepper, const String &uid);
    void clearLink(size_t link);

    size_t count() const { return entries_.size(); }
    size_t countForLink(size_t link) const;

    const std::vector<TagEntry> &entries() const { return entries_; }

private:
    std::vector<TagEntry> entries_;
};
