#ifndef MOCK_WIFI_H
#define MOCK_WIFI_H

#include <Arduino.h>

// Mock for WiFi used by multiple test files
class MockWiFi {
public:
    static inline bool connected = false;
    static inline String ipAddress = "0.0.0.0";
    
    static void setConnected(bool isConnected) {
        connected = isConnected;
    }
    
    static void setIpAddress(const String& ip) {
        ipAddress = ip;
    }
    
    static void reset() {
        connected = false;
        ipAddress = "0.0.0.0";
    }
};

#endif // MOCK_WIFI_H
