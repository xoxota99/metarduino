#include "wifi_manager.h"

WifiManager::WifiManager(const char* ssid, const char* password)
    : _ssid(ssid), _password(password) {
}

bool WifiManager::connect(unsigned long timeout) {
    Serial.print("Connecting to WiFi network: ");
    Serial.println(_ssid);
    
    WiFi.begin(_ssid, _password);
    
    unsigned long startTime = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - startTime > timeout) {
            Serial.println("WiFi connection timeout!");
            return false;
        }
        delay(500);
        Serial.print(".");
    }
    
    Serial.println();
    Serial.println("WiFi connected successfully!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    
    return true;
}

bool WifiManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

bool WifiManager::reconnectIfNeeded() {
    if (isConnected()) {
        return true;
    }
    
    Serial.println("WiFi connection lost. Attempting to reconnect...");
    return connect();
}

String WifiManager::getLocalIP() {
    return WiFi.localIP().toString();
}
