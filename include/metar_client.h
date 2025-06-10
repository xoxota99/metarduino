#ifndef __METAR_CLIENT_H__
#define __METAR_CLIENT_H__

#include <Arduino.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

/**
 * A class to handle interactions with the AVWX API for fetching METAR data.
 */
class MetarClient {
public:
    /**
     * Constructor for the MetarClient.
     * @param avwxToken The API token for AVWX service
     * @param httpTimeoutMs Timeout for HTTP requests in milliseconds
     */
    MetarClient(const char* avwxToken, unsigned long httpTimeoutMs = 15000);

    /**
     * Fetch weather data for a specific airport.
     * @param icaoCode The ICAO code of the airport
     * @return A string representing the flight rules (VFR, IFR, MVFR, LIFR, or NONE if error)
     */
    String fetchFlightRules(const char* icaoCode);

private:
    const char* _avwxToken;
    unsigned long _httpTimeoutMs;
    StaticJsonDocument<200> _filter;
};

#endif // __METAR_CLIENT_H__
