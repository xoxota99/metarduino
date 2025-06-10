#include <Arduino.h>
#include "credentials.h"
#include "airports.h"
#include "wifi_manager.h"
#include "metar_client.h"
#include "led_controller.h"

// Constants
#define BAUD_RATE 115200
#define INTERVAL_MILLIS 300000 // every five minutes
#define HTTP_TIMEOUT_MILLIS 15000
#define LED_PIN D2
#define LED_BRIGHTNESS 50

#ifndef __AIRPORTS_H__
// Define these in include/airports.h, so they're specific to your setup.
char airportMapping[][5] = {
    "KJFK"};
#endif

#define NUM_AIRPORTS (sizeof airportMapping / sizeof airportMapping[0])

// Global objects
WifiManager wifiManager(SECRET_SSID, SECRET_PASS);
MetarClient metarClient(SECRET_AVWX_TOKEN, HTTP_TIMEOUT_MILLIS);
LedController ledController(LED_PIN, NUM_AIRPORTS, LED_BRIGHTNESS);

unsigned long lastUpdate = 0;

/**
 * Update the weather data for a specific airport and set the corresponding LED.
 * @param code The ICAO code of the airport
 * @param pixelIndex The index of the LED to update
 */
void updateAirportWeather(char* code, int pixelIndex) {
    digitalWrite(LED_BUILTIN, LOW); // turn on built-in LED to indicate activity
    
    String flightRules = metarClient.fetchFlightRules(code);
    ledController.setPixelByFlightRule(pixelIndex, flightRules.c_str());
    
    delay(10);
    digitalWrite(LED_BUILTIN, HIGH); // turn off built-in LED
    delay(10);
}

/**
 * Update weather data for all airports.
 */
void updateAllAirports() {
    if (wifiManager.isConnected()) {
        for (uint16_t i = 0; i < NUM_AIRPORTS; i++) {
            updateAirportWeather(airportMapping[i], i);
        }
        ledController.show();
        Serial.println("=========");
        lastUpdate = millis();
    } else {
        Serial.println("WiFi disconnected. Attempting to reconnect...");
        wifiManager.reconnectIfNeeded();
        lastUpdate = millis();
    }
}

void setup() {
    // Initialize Serial
    Serial.begin(BAUD_RATE);
    Serial.println("\nMetarduino starting up...");
    
    // Initialize built-in LED
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH); // Turn off (it's active LOW)
    
    // Initialize LED controller
    ledController.begin();
    
    // Connect to WiFi
    wifiManager.connect();
}

void loop() {
    unsigned long currentTime = millis();
    
    // Check if it's time to update or if this is the first run
    if (currentTime - lastUpdate > INTERVAL_MILLIS || lastUpdate == 0) {
        updateAllAirports();
    }
}
