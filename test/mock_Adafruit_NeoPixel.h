#ifndef MOCK_ADAFRUIT_NEOPIXEL_H
#define MOCK_ADAFRUIT_NEOPIXEL_H

#ifdef TESTING // defined in the build system for test builds

/**
 * Mock implementation of Adafruit_NeoPixel for testing
 *
 * This file intercepts includes of the real Adafruit_NeoPixel.h during testing.
 * It provides a complete mock implementation that tracks interactions with the
 * NeoPixel library through static variables, allowing tests to verify behavior
 * without requiring actual hardware.
 */
class Adafruit_NeoPixel
{
public:
    // Static variables to track interactions
    static uint32_t lastColor;
    static uint16_t lastPixel;
    static uint8_t brightness;
    static uint16_t numPixels;
    static uint8_t pin;
    static uint32_t pixelColors[100]; // Array to store colors for up to 100 pixels

    // Constructor matching Adafruit_NeoPixel
    Adafruit_NeoPixel(uint16_t n, uint8_t p, uint8_t t) : _numPixels(n), _pin(p), _type(t)
    {
        numPixels = n;
        pin = p;

        // Initialize the pixel array
        for (int i = 0; i < 100; i++)
        {
            pixelColors[i] = 0;
        }
    }

    // Reset all static variables for a clean test state
    static void reset()
    {
        lastColor = 0;
        lastPixel = 0;
        brightness = 0;
        numPixels = 0;
        pin = 0;

        for (int i = 0; i < 100; i++)
        {
            pixelColors[i] = 0;
        }
    }

    // Mock implementations of Adafruit_NeoPixel methods
    void begin()
    {
        // Nothing to do in the mock
    }

    void show()
    {
        // Nothing to do in the mock
    }

    void setBrightness(uint8_t b)
    {
        brightness = b;
    }

    void setPixelColor(uint16_t n, uint32_t c)
    {
        lastPixel = n;
        lastColor = c;

        // Store the color in our array
        if (n < 100)
        {
            pixelColors[n] = c;
        }
    }

    uint32_t getPixelColor(uint16_t n) const
    {
        if (n < 100)
        {
            return pixelColors[n];
        }
        return 0;
    }

    // Color utility function
    static uint32_t Color(uint8_t r, uint8_t g, uint8_t b)
    {
        return ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
    }

    uint16_t numLEDs() const
    {
        return _numPixels;
    }

private:
    uint16_t _numPixels;
    uint8_t _pin;
    uint8_t _type;
};

// Define the static variables directly in the header file
inline uint32_t Adafruit_NeoPixel::lastColor = 0;
inline uint16_t Adafruit_NeoPixel::lastPixel = 0;
inline uint8_t Adafruit_NeoPixel::brightness = 0;
inline uint16_t Adafruit_NeoPixel::numPixels = 0;
inline uint8_t Adafruit_NeoPixel::pin = 0;
inline uint32_t Adafruit_NeoPixel::pixelColors[100] = {0};

// Define constants used by the NeoPixel library
#define NEO_GRB 0x52
#define NEO_KHZ800 0x0000

#else
// For non-test builds, include the real library. This should happen automatically,
// but spit out a build-time error if it doesn't.
#pragma error("Including the real Adafruit_NeoPixel.h is not allowed in test builds. Use test/Adafruit_NeoPixel.h instead.")

#endif // TESTING

#endif // ADAFRUIT_NEOPIXEL_H
