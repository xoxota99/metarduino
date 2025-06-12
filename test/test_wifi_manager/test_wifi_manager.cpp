#include <unity.h>
#include "wifi_manager.h"
#include "mock_wifi.h" // Include the shared MockWiFi class

void setUp(void)
{
    // Set up code before each test
    MockWiFi::reset();
}

void tearDown(void)
{
    // Clean up code after each test
}

// Test the WifiManager class
void test_wifi_connect_success()
{
    MockWiFi::setConnected(true);
    MockWiFi::setIpAddress("192.168.1.100");

    WifiManager manager("test_ssid", "test_password");
    bool result = manager.connect(1000);

    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_TRUE(manager.isConnected());
    TEST_ASSERT_EQUAL_STRING("192.168.1.100", manager.getLocalIP().c_str());
}

void test_wifi_connect_failure()
{
    MockWiFi::setConnected(false);

    WifiManager manager("test_ssid", "test_password");
    bool result = manager.connect(1000);

    TEST_ASSERT_FALSE(result);
    TEST_ASSERT_FALSE(manager.isConnected());
}

void test_wifi_reconnect()
{
    MockWiFi::setConnected(false);

    WifiManager manager("test_ssid", "test_password");
    bool initialConnect = manager.connect(1000);
    TEST_ASSERT_FALSE(initialConnect);

    // Now simulate successful reconnection
    MockWiFi::setConnected(true);
    bool reconnectResult = manager.reconnectIfNeeded();

    TEST_ASSERT_TRUE(reconnectResult);
    TEST_ASSERT_TRUE(manager.isConnected());
}

void RUN_UNITY_TESTS()
{
    // Initialize serial
    delay(2000);
    Serial.begin(115200);

    // Run all the tests
    UNITY_BEGIN();
    RUN_TEST(test_wifi_connect_success);
    RUN_TEST(test_wifi_connect_failure);
    RUN_TEST(test_wifi_reconnect);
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