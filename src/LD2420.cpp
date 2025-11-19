#include "ld2420.h"

#define TIMEOUT_MS 1500

LD2420::LD2420(Stream &stream)
{
    this->_stream = &stream;
}

LD2420::LD2420(Stream &stream, boolean debug)
{
    this->_stream = &stream;
    this->_debug = debug;
}

bool LD2420::readState(DATA &ld_report)
{
    // Clear any old extraneous input buffer data.
    while (_stream->available()) _stream->read();  
    int idx = 0;
    unsigned long start = millis();
    bool gotRange = false;
    bool gotON = false;
    bool gotOFF = false;
    while (millis() - start < TIMEOUT_MS)
    {
        while (_stream->available() > 0)
        {
            char c = _stream->read();

            if (c == '\r')
                continue; // ignore CR

            if (c == '\n')
            {
                _input_buffer[idx] = '\0'; // terminate line
                if (idx > 0)
                { // ignore empty lines
                    if (gotON && !gotRange && strncmp(_input_buffer, "Range", 5) == 0)
                    {
                        if (_debug)
                        {
                            Serial.print("Received Raw Range: ");
                            Serial.println(_input_buffer);
                        }
                        int tmp;
                        if (sscanf(_input_buffer, "Range %d", &tmp) == 1)
                        {
                            ld_report.range = (uint16_t)tmp;
                            if (_debug)
                            {
                                Serial.print("Extracted Range: ");
                                Serial.println(ld_report.range);
                            }
                        }
                        gotRange = true;
                    }
                    else if (!gotOFF && !gotON && strcmp(_input_buffer, "ON") == 0)
                    {
                        if (_debug)
                        {
                            Serial.print("Received ON line: ");
                            Serial.println(_input_buffer);
                        }
                        ld_report.triggered = true;
                        gotON = true;
                    }
                    else if (!gotON && !gotOFF && strcmp(_input_buffer, "OFF") == 0)
                    {
                        if (_debug)
                        {
                            Serial.println("Received OFF line: ");
                            Serial.println(_input_buffer);
                        }
                        ld_report.triggered = false;
                        ld_report.range = 0;
                        gotOFF = true;
                    }
                    idx = 0;  // reset for next message
                    continue; // keep reading if more complete lines are in buffer
                }
            }

            // Store char in buffer if not full
            if (idx < MAX_LEN)
            {
                _input_buffer[idx++] = c;
            }
            else
            {
                // Overflow: process what we have
                _input_buffer[idx] = '\0';
                if (_debug)
                    Serial.println("Warning: input too long, truncated.");
                idx = 0;
            }
        }
        if (gotOFF || (gotON && gotRange))
        {
            if (_debug)
                Serial.println("Got Status, breaking...");
            return true;
        }
    }
    if (_debug)
        Serial.println("Failed Reading Status.");
    return false;
}