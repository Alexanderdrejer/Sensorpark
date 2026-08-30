#include "HttpSender.h"
#include <HTTPClient.h>

void HttpSender::send(const char* url, const char* token, const char* org, const char* bucket,
                      float temperature, float humidity, int co2) {
    HTTPClient http;

    String fullUrl = String(url) + "/api/v2/write?org=" + org + "&bucket=" + bucket + "&precision=s";
    http.begin(fullUrl);
    http.addHeader("Authorization", String("Token ") + token);
    http.addHeader("Content-Type", "text/plain; charset=utf-8");

    String body = "sensorpark temperature=" + String(temperature) +
                  ",humidity=" + String(humidity) +
                  ",co2=" + String(co2) + "i";

    int responseCode = http.POST(body);
    Serial.println(responseCode);

    http.end();
}
