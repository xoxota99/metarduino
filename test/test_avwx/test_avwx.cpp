#include <unity.h>
#include "mock_avwx_api.h"
#include "config.h"

void setUp(void)
{
    // Set up code before each test
}

void tearDown(void)
{
    // Clean up code after each test
}

// Sample airport mapping for testing
char testAirportMapping[][5] = {
    "KJFK",
    "KLGA",
    "KEWR"};

// Mock for the main components
MockAvwxApi mockApi;

// Test the main functionality
void test_update_airport_weather()
{
    // Set up mock responses
    mockApi.reset();
    mockApi.setResponse("KJFK", "{\"flight_rules\":\"VFR\"}");
    mockApi.setResponse("KLGA", "{\"flight_rules\":\"IFR\"}");
    mockApi.setResponse("KEWR", "{\"flight_rules\":\"MVFR\"}");

    // Test updating each airport
    for (uint16_t i = 0; i < 3; i++)
    {
        auto response = mockApi.getResponse(testAirportMapping[i]);

        TEST_ASSERT_EQUAL(200, response.first);

        // Verify the flight rules in the response
        if (i == 0)
        {
            TEST_ASSERT_TRUE(response.second.indexOf("VFR") >= 0);
        }
        else if (i == 1)
        {
            TEST_ASSERT_TRUE(response.second.indexOf("IFR") >= 0);
        }
        else if (i == 2)
        {
            TEST_ASSERT_TRUE(response.second.indexOf("MVFR") >= 0);
        }
    }
}

void test_api_failure_handling()
{
    // Set up mock to simulate API failure
    mockApi.reset();
    mockApi.setFailure(true, 500);

    auto response = mockApi.getResponse("KJFK");

    TEST_ASSERT_EQUAL(500, response.first);
    TEST_ASSERT_EQUAL_STRING("", response.second.c_str());
}

void test_update_interval()
{
    // Test that the update interval is respected
    unsigned long currentTime = 0;
    unsigned long lastUpdate = 0;

    // Should update on first run
    TEST_ASSERT_TRUE(currentTime - lastUpdate > INTERVAL_MILLIS || lastUpdate == 0);

    // After update, should not update again immediately
    lastUpdate = 1000;
    currentTime = 2000;
    TEST_ASSERT_FALSE(currentTime - lastUpdate > INTERVAL_MILLIS);

    // After interval has passed, should update again
    currentTime = lastUpdate + INTERVAL_MILLIS + 1000;
    TEST_ASSERT_TRUE(currentTime - lastUpdate > INTERVAL_MILLIS);
}

void RUN_UNITY_TESTS()
{
    // Initialize serial
    delay(2000);
    Serial.begin(115200);

    // Run all the tests
    UNITY_BEGIN();
    RUN_TEST(test_update_airport_weather);
    RUN_TEST(test_api_failure_handling);
    RUN_TEST(test_update_interval);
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