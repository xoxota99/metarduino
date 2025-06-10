#ifndef __LED_CONTROLLER_H__
#define __LED_CONTROLLER_H__

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <map>
#include <string>

/**
 * A class to handle the NeoPixel LED control for displaying flight rules.
 */
class LedController {
public:
    /**
     * Constructor for the LedController.
     * @param pin The pin connected to the NeoPixel data line
     * @param numPixels The number of NeoPixels in the strip
     * @param brightness The brightness level (0-255)
     */
    LedController(uint8_t pin, uint16_t numPixels, uint8_t brightness = 50);

    /**
     * Initialize the NeoPixel strip.
     */
    void begin();

    /**
     * Set a specific pixel to the color corresponding to the given flight rule.
     * @param pixel The index of the pixel to set
     * @param flightRule The flight rule (VFR, IFR, MVFR, LIFR, or NONE)
     */
    void setPixelByFlightRule(uint16_t pixel, const char* flightRule);

    /**
     * Update the physical LEDs with the current color values.
     */
    void show();

    /**
     * Set the brightness of all pixels.
     * @param brightness The brightness level (0-255)
     */
    void setBrightness(uint8_t brightness);

private:
    Adafruit_NeoPixel _pixels;
    uint8_t _brightness;
    std::map<std::string, uint32_t> _ruleColorMap;

    /**
     * Get the color for a specific flight rule.
     * @param flightRule The flight rule (VFR, IFR, MVFR, LIFR, or NONE)
     * @return The color as a uint32_t value
     */
    uint32_t getColorForRule(const char* flightRule);

    /**
     * Initialize the mapping between flight rules and colors.
     */
    void initRuleColorMap();
};

#endif // __LED_CONTROLLER_H__
