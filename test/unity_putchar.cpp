#include <Arduino.h>

// Implementation of unity_putchar for Unity output (renamed from putchar to avoid conflicts)
extern "C" {
    int unity_putchar(int c) {
        Serial.write(c);
        return c;
    }
}
