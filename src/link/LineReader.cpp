#include "link/LineReader.h"

LineReader::LineReader(size_t maxLength)
    : maxLength(maxLength)
{
    buffer.reserve(maxLength);
}

void LineReader::poll(Stream &stream, const Handler &handler)
{
    while (stream.available())
    {
        int value = stream.read();

        if (value < 0)
            break;

        char c = (char)value;

        if (c == '\n' || c == '\r')
        {
            if (!discarding && buffer.length() > 0)
                handler(buffer);

            buffer = "";
            discarding = false;
            continue;
        }

        if (discarding)
            continue;

        if (buffer.length() >= maxLength)
        {
            buffer = "";
            discarding = true;
            overflows++;
            continue;
        }

        buffer += c;
    }
}
