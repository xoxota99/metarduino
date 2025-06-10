#ifndef __WIFI_MANAGER_H__
#define __WIFI_MANAGER_H__

#include <Arduino.h>
#include <ESP8266WiFi.h>

/**
 * A class to handle WiFi connection management.
 */
class WifiManager {
public:
    /**
     * Constructor for the WifiManager.
     * @param ssid The WiFi network SSID
     * @param password The WiFi network password
     */
    WifiManager(const char* ssid, const char* password);

    /**
     * Initialize and connect to the WiFi network.
     * @param timeout Maximum time to wait for connection in milliseconds
     * @return true if connected successfully, false otherwise
     */
    bool connect(unsigned long timeout = 30000);

    /**
     * Check if the device is currently connected to WiFi.
     * @return true if connected, false otherwise
     */
    bool isConnected();

    /**
     * Attempt to reconnect if the connection is lost.
     * @return true if reconnected successfully, false otherwise
     */
    bool reconnectIfNeeded();

    /**
     * Get the local IP address.
     * @return The IP address as a String
     */
    String getLocalIP();

private:
    const char* _ssid;
    const char* _password;
};

#endif // __WIFI_MANAGER_H__
