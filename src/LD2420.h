#pragma once

#include <Arduino.h>

class LD2420
{
public:
    static const uint32_t BAUD_RATE = 115200;

    struct DATA
    {
        uint16_t range;
        bool triggered;
    };
    LD2420(Stream &);
    LD2420(Stream &, boolean debug);
    bool readState(DATA &);

private:
    static const int8_t MAX_LEN = 64;
    char _input_buffer[MAX_LEN + 1];
    Stream *_stream;
    boolean _debug;
};
