#pragma once
#include <Arduino.h>

class HttpSender {
public:
    void send(const char* url, const char* token, const char* org, const char* bucket,
              float temperature, float humidity, int co2);
};
