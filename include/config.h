#ifndef __CONFIG_H__
#define __CONFIG_H__

/**
 * Configuration file for Metarduino project
 * Contains all configurable parameters in one central location
 */

// Serial communication settings
#define BAUD_RATE 115200

// Update interval
#define INTERVAL_MILLIS 300000 // Update every five minutes (300,000 ms)

// HTTP client settings
#define HTTP_TIMEOUT_MILLIS 15000 // 15 seconds timeout for HTTP requests

// NeoPixel settings
#define LED_PIN D2        // Data pin connected to the NeoPixels
#define LED_BRIGHTNESS 50 // Default brightness level (0-255)

// LED color mappings for flight rules
#define COLOR_VFR 0, 50, 0   // Green for VFR (Visual Flight Rules)
#define COLOR_IFR 50, 0, 0   // Red for IFR (Instrument Flight Rules)
#define COLOR_MVFR 0, 0, 50  // Blue for MVFR (Marginal Visual Flight Rules)
#define COLOR_LIFR 50, 0, 50 // Magenta for LIFR (Low Instrument Flight Rules)

// API settings
#define AVWX_API_BASE_URL "http://avwx.rest/api/summary/"
#define AVWX_API_PARAMS "?format=json&onfail=cache&token="

// Debug settings
#define DEBUG_MODE true // Enable/disable debug output

#endif // __CONFIG_H__
