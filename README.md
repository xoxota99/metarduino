# Metarduino

## Purpose
Metarduino is an ESP8266/Arduino project that creates a visual weather map for airports using LED lights. It's similar to commercial [METARMaps](https://metarmaps.com/) but is open-source under the GPLv3 license. This implementation uses the [Wemos D1 Mini Pro](https://www.amazon.com/dp/B07G9HZ5LM) (16MB), and [Adafruit NeoPixels](https://www.adafruit.com/product/1938) to represent different airports, with each LED's color indicating the current flight conditions (VFR, IFR, MVFR, or LIFR) at that airport based on METAR weather data. 

## Hardware Components
* **Microcontroller**: Wemos D1 Mini Pro (ESP8266-based)
* **LEDs**: Adafruit NeoPixels (addressable RGB LEDs)
* **Physical Setup**: The LEDs are mounted on a VFR Sectional chart (aviation map), with each LED positioned at the location of a specific airport

## Dependencies
* __Platform:__ "D1 Mini Pro"
* Adafruit NeoPixel 1.10.7 or greater
* bblanchon/ArduinoJson 6.19.4 or greater
* Unity testing framework for unit tests

## Software Architecture
The project is organized as a PlatformIO/VSCode project with several key components:

1. Main Controller (main.cpp):
   * Initializes the system
   * Manages the update cycle (every 5 minutes)
   * Coordinates between WiFi, API calls, and LED control

2. WiFi Manager (wifi_manager.h):
   * Handles WiFi connectivity
   * Manages reconnection if the connection is lost

3. METAR Client (metar_client.cpp):
   * Communicates with the AVWX REST API
   * Fetches and parses METAR data for each airport
   * Extracts flight rules information (VFR, IFR, MVFR, LIFR)

4. LED Controller (led_controller.cpp):
   * Controls the NeoPixel LEDs
   * Maps flight rules to specific colors:
     * VFR (Visual Flight Rules): Green
     * IFR (Instrument Flight Rules): Red
     * MVFR (Marginal Visual Flight Rules): Blue
     * LIFR (Low Instrument Flight Rules): Magenta

5. Configuration (config.h):
   * Central location for all configurable parameters
   * Includes LED pin assignments, update intervals, API settings, etc.

## Workflow
1. The system connects to WiFi
2. Every 5 minutes, it loops through the configured airports
3. For each airport, it fetches the current METAR data from AVWX API
4. It parses the flight rules from the METAR data
5. It sets the corresponding LED color based on the flight rules
6. The LEDs display the current flight conditions at each airport

## Technical Details
* Uses the ESP8266 WiFi capabilities to connect to the internet
* Makes HTTP requests to the AVWX API to fetch METAR data
* Parses JSON responses using ArduinoJson library
* Controls NeoPixel LEDs using the Adafruit NeoPixel library
* Includes a testing framework (Unity) for unit tests
* Has proper error handling for network issues and API failures

## Future Improvements
* It might be cool to add a dimmer knob, connected to the Analog input on the Wemos, to control the NeoPixel brightness.
* Parse weather information from other sources (such as [NemoWX](https://nemowx.com/)). AVWX has a [parser API](https://avwx.docs.apiary.io/#reference/0/parse-metar/parse-a-given-metar).
* Make a version that parses TAFs, with a dimmer knob that moves the display forward / backward in time?
* Open to other suggestions.
* For airports where thunderstorms are reported, occasionally flash the corresponding LED to indicate a warning.
* Airports where it is night should be displayed at half brightness.
* For airports with gusting winds, dim/brighten the LED based on the gust speed.

## Caveats
* The Wemos D1 Mini Pro operates at 3.3V, while NeoPixels require 5V. A level shifter is needed on the data pin, and the NeoPixels should be powered by a separate 5V supply to ensure proper operation.