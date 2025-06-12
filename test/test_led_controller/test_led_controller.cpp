#include <unity.h>

// Now include the files we want to test
#include "Adafruit_NeoPixel.h" // Include the mock NeoPixel header

#ifndef MOCK_ADAFRUIT_NEOPIXEL_H // confirm we've included the right one.
#error "Including the real Adafruit_NeoPixel.h is not allowed in test builds. Use test/mock_Adafruit_NeoPixel.h instead."
#endif // MOCK_ADAFRUIT_NEOPIXEL_H

#include "config.h"
#include "led_controller.h"

void setUp(void)
{
    // Set up code before each test
    Adafruit_NeoPixel::reset();
}

void tearDown(void)
{
    // Clean up code after each test
}

// Test the LedController class
void test_led_controller_initialization()
{
    // Create a mock NeoPixel instance
    Adafruit_NeoPixel mockPixels(5, LED_PIN, NEO_GRB + NEO_KHZ800);
    Adafruit_NeoPixel::reset();

    // Use the new constructor to inject the mock
    LedController controller(mockPixels, LED_BRIGHTNESS);
    controller.begin();

    // Verify that the controller was initialized with the correct brightness
    TEST_ASSERT_EQUAL(LED_BRIGHTNESS, Adafruit_NeoPixel::brightness);
}

void test_flight_rule_colors()
{
    // Create a mock NeoPixel instance
    Adafruit_NeoPixel mockPixels(5, LED_PIN, NEO_GRB + NEO_KHZ800);
    Adafruit_NeoPixel::reset();

    // Use the new constructor to inject the mock
    LedController controller(mockPixels, LED_BRIGHTNESS);
    controller.begin();

    // Test VFR color
    uint32_t vfrColor = controller.getColorForRule("VFR");
    TEST_ASSERT_NOT_EQUAL(0, vfrColor);

    // Test IFR color
    uint32_t ifrColor = controller.getColorForRule("IFR");
    TEST_ASSERT_NOT_EQUAL(0, ifrColor);
    TEST_ASSERT_NOT_EQUAL(vfrColor, ifrColor);

    // Test MVFR color
    uint32_t mvfrColor = controller.getColorForRule("MVFR");
    TEST_ASSERT_NOT_EQUAL(0, mvfrColor);
    TEST_ASSERT_NOT_EQUAL(vfrColor, mvfrColor);
    TEST_ASSERT_NOT_EQUAL(ifrColor, mvfrColor);

    // Test LIFR color
    uint32_t lifrColor = controller.getColorForRule("LIFR");
    TEST_ASSERT_NOT_EQUAL(0, lifrColor);
    TEST_ASSERT_NOT_EQUAL(vfrColor, lifrColor);
    TEST_ASSERT_NOT_EQUAL(ifrColor, lifrColor);
    TEST_ASSERT_NOT_EQUAL(mvfrColor, lifrColor);

    // Test unknown rule (should default to NONE/off)
    uint32_t unknownColor = controller.getColorForRule("UNKNOWN");
    TEST_ASSERT_EQUAL_UINT32(0, unknownColor);
}

void test_brightness_control()
{
    // Create a mock NeoPixel instance
    Adafruit_NeoPixel mockPixels(5, LED_PIN, NEO_GRB + NEO_KHZ800);
    Adafruit_NeoPixel::reset();

    // Use the new constructor to inject the mock
    LedController controller(mockPixels, LED_BRIGHTNESS);
    controller.begin();

    // Test changing brightness
    controller.setBrightness(100);
    TEST_ASSERT_EQUAL(100, Adafruit_NeoPixel::brightness);

    controller.setBrightness(255);
    TEST_ASSERT_EQUAL(255, Adafruit_NeoPixel::brightness);
}

void test_pixel_color_retrieval()
{
    // Create a mock NeoPixel instance
    Adafruit_NeoPixel mockPixels(5, LED_PIN, NEO_GRB + NEO_KHZ800);
    Adafruit_NeoPixel::reset();

    // Use the new constructor to inject the mock
    LedController controller(mockPixels, LED_BRIGHTNESS);
    controller.begin();

    // Set pixel colors using flight rules
    controller.setPixelByFlightRule(0, "VFR");
    controller.setPixelByFlightRule(1, "IFR");
    controller.setPixelByFlightRule(2, "MVFR");
    controller.setPixelByFlightRule(3, "LIFR");
    controller.setPixelByFlightRule(4, "NONE");

    // Test that getPixelColor returns the expected colors
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("VFR"), controller.getPixelColor(0));
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("IFR"), controller.getPixelColor(1));
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("MVFR"), controller.getPixelColor(2));
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("LIFR"), controller.getPixelColor(3));
    TEST_ASSERT_EQUAL_UINT32(0, controller.getPixelColor(4));

    // Also verify that the mock's array was updated correctly
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("VFR"), Adafruit_NeoPixel::pixelColors[0]);
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("IFR"), Adafruit_NeoPixel::pixelColors[1]);
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("MVFR"), Adafruit_NeoPixel::pixelColors[2]);
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("LIFR"), Adafruit_NeoPixel::pixelColors[3]);
    TEST_ASSERT_EQUAL_UINT32(0, Adafruit_NeoPixel::pixelColors[4]);
}

void test_show_method()
{
    // Create a mock NeoPixel instance
    Adafruit_NeoPixel mockPixels(5, LED_PIN, NEO_GRB + NEO_KHZ800);
    Adafruit_NeoPixel::reset();

    // Use the new constructor to inject the mock
    LedController controller(mockPixels, LED_BRIGHTNESS);
    controller.begin();

    // Set some pixel colors
    controller.setPixelByFlightRule(0, "VFR");
    controller.setPixelByFlightRule(1, "IFR");

    // Call show() - in a real implementation this would update the physical LEDs
    controller.show();

    // We can't directly test the effect of show() since it's a void method,
    // but we can verify that the colors are still set correctly
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("VFR"), Adafruit_NeoPixel::pixelColors[0]);
    TEST_ASSERT_EQUAL_UINT32(controller.getColorForRule("IFR"), Adafruit_NeoPixel::pixelColors[1]);
}

void RUN_UNITY_TESTS()
{
    // Initialize serial
    delay(2000);
    Serial.begin(115200);

    // Run all the tests
    UNITY_BEGIN();
    RUN_TEST(test_led_controller_initialization);
    RUN_TEST(test_flight_rule_colors);
    RUN_TEST(test_brightness_control);
    RUN_TEST(test_pixel_color_retrieval);
    RUN_TEST(test_show_method);
    UNITY_END();
}

#ifdef ARDUINO

#include <Arduino.h>
void setup()
{
    // NOTE!!! Wait for >2 secs
    // if board doesn't support software reset via Serial.DTR/RTS
    delay(2000);

    RUN_UNITY_TESTS();
}

void loop()
{
    digitalWrite(13, HIGH);
    delay(100);
    digitalWrite(13, LOW);
    delay(500);
}

#else

int main(int argc, char **argv)
{
    RUN_UNITY_TESTS();
    return 0;
}

#endif