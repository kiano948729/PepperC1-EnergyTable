#pragma once

#include <Arduino.h>
#include <functional>

// Bouwt regels op uit een Stream zonder te blokkeren.
// Laat lege regels weg en gooit te lange regels volledig weg.
class LineReader
{
public:
    using Handler = std::function<void(const String &)>;

    explicit LineReader(size_t maxLength = 256);

    void poll(Stream &stream, const Handler &handler);

    uint32_t overflowCount() const { return overflows; }

private:
    String buffer;
    size_t maxLength;
    bool discarding = false;
    uint32_t overflows = 0;
};
