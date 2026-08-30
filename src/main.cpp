#include <Arduino.h>
#include "Maaling.h"
#include "payload.h"
#include "CO2.h"
#include "Temp.h"
#include <vector>
#include <Wire.h>
#include "WiFimanager.h"
#include "secrets.h"
#include "HttpSender.h"

#define SDA 21
#define SCL 22

std::vector<Maaling*> sensors;
CO2 Carbon_;
Temp Temperature_humidity;
WifiManager Wifi_;
HttpSender HttpSend;

unsigned long lastMeasurement = -600000UL;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA, SCL);
  delay(1000);
  Carbon_.begin();
  Temperature_humidity.begin();
  sensors.push_back(&Carbon_);
  sensors.push_back(&Temperature_humidity);
  Wifi_.connect(ssid, password);
  configTime(3600, 0, "pool.ntp.org");
}

void loop() {

    if (millis() - lastMeasurement >= 600000UL) {
        lastMeasurement = millis();

        Payload Payload_;
        for (auto &sensor : sensors) {
            sensor->fillPayload(Payload_);
        }
        Serial.println(Payload_.humidity);


        HttpSend.send(influxUrl, influxToken, influxOrg, influxBucket,
                      Payload_.temperature, Payload_.humidity, Payload_.CO2);
    }
}


