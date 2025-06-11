#include "metar_client.h"
#include "config.h"
#include <WiFiClient.h>
#include <ESP8266WiFi.h>

MetarClient::MetarClient(const char *avwxToken, unsigned long httpTimeoutMs)
    : _avwxToken(avwxToken), _httpTimeoutMs(httpTimeoutMs)
{
    // Initialize JSON filter to only extract flight_rules field
    _filter["flight_rules"] = true;
}

String MetarClient::fetchFlightRules(const char *icaoCode)
{
    String flightRules = "NONE"; // Default value if something goes wrong

    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi not connected. Cannot fetch weather data.");
        return flightRules;
    }

    WiFiClient client;
    HTTPClient http;

    String url = AVWX_API_BASE_URL;
    url += icaoCode;
    url += AVWX_API_PARAMS;
    url += _avwxToken;

    // Configure HTTP client
    http.useHTTP10(true); // to avoid chunked responses and timeouts
    http.setTimeout(_httpTimeoutMs);
    http.begin(client, url);

    int httpResponseCode = http.GET();

    if (httpResponseCode > 0)
    {
        String json = http.getString();

        // Parse the JSON
        DynamicJsonDocument doc(1024);
        DeserializationError error = deserializeJson(doc, json, DeserializationOption::Filter(_filter));

        if (!error)
        {
            const char *rules = doc["flight_rules"];
            if (rules)
            {
                flightRules = rules;
                if (DEBUG_MODE)
                {
                    Serial.printf("%s:%s\n", icaoCode, rules);
                }
            }
        }
        else
        {
            Serial.print(F("deserializeJson() failed: "));
            Serial.println(error.f_str());
        }
    }
    else
    {
        Serial.printf("Error code %d for url %s\n", httpResponseCode, url.c_str());
    }

    http.end();
    return flightRules;
}
