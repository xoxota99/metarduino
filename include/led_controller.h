#ifndef __LED_CONTROLLER_H__
#define __LED_CONTROLLER_H__

#include <Arduino.h>
#ifdef TESTING
#include "Adafruit_NeoPixel.h" // This will include our mock during testing

#ifndef MOCK_ADAFRUIT_NEOPIXEL_H // double check.
#error "We included the mock Adafruit_NeoPixel.h but instead got the real one. This should not happen."
#endif

#else
#include <Adafruit_NeoPixel.h> // This will include the real library otherwise
#endif
#include <map>
#include <string>

/**
 * A class to handle the NeoPixel LED control for displaying flight rules.
 */
class LedController
{
public:
    /**
     * Constructor for the LedController.
     * @param pin The pin connected to the NeoPixel data line
     * @param numPixels The number of NeoPixels in the strip
     * @param brightness The brightness level (0-255)
     */
    LedController(uint8_t pin, uint16_t numPixels, uint8_t brightness = 50);

    /**
     * Constructor for the LedController that takes an Adafruit_NeoPixel instance.
     * This constructor supports dependency injection for testing.
     * @param pixels An Adafruit_NeoPixel instance to use
     * @param brightness The brightness level (0-255)
     */
    LedController(Adafruit_NeoPixel &pixels, uint8_t brightness = 50);

    /**
     * Initialize the NeoPixel strip.
     */
    void begin();

    /**
     * Set a specific pixel to the color corresponding to the given flight rule.
     * @param pixel The index of the pixel to set
     * @param flightRule The flight rule (VFR, IFR, MVFR, LIFR, or NONE)
     */
    void setPixelByFlightRule(uint16_t pixel, const char *flightRule);

    /**
     * Update the physical LEDs with the current color values.
     */
    void show();

    /**
     * Set the brightness of all pixels.
     * @param brightness The brightness level (0-255)
     */
    void setBrightness(uint8_t brightness);

    /**
     * Get the color for a specific flight rule (for testing).
     * @param flightRule The flight rule (VFR, IFR, MVFR, LIFR, or NONE)
     * @return The color as a uint32_t value
     */
    uint32_t getColorForRule(const char *flightRule);

    /**
     * Get the current color of a specific pixel.
     * @param pixel The index of the pixel to get the color from
     * @return The color as a uint32_t value
     */
    uint32_t getPixelColor(uint16_t pixel);

private:
    Adafruit_NeoPixel &_pixels; // Changed to reference for dependency injection
    uint8_t _brightness;
    std::map<std::string, uint32_t> _ruleColorMap;

    /**
     * Initialize the mapping between flight rules and colors.
     */
    void initRuleColorMap();
};

#endif // __LED_CONTROLLER_H__
