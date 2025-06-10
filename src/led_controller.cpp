#include "led_controller.h"

LedController::LedController(uint8_t pin, uint16_t numPixels, uint8_t brightness)
    : _pixels(numPixels, pin, NEO_GRB + NEO_KHZ800), _brightness(brightness) {
    initRuleColorMap();
}

void LedController::begin() {
    _pixels.begin();
    _pixels.setBrightness(_brightness);
    _pixels.show(); // Initialize all pixels to 'off'
}

void LedController::setPixelByFlightRule(uint16_t pixel, const char* flightRule) {
    uint32_t color = getColorForRule(flightRule);
    _pixels.setPixelColor(pixel, color);
}

void LedController::show() {
    _pixels.show();
}

void LedController::setBrightness(uint8_t brightness) {
    _brightness = brightness;
    _pixels.setBrightness(_brightness);
}

uint32_t LedController::getColorForRule(const char* flightRule) {
    std::string rule(flightRule);
    if (_ruleColorMap.find(rule) != _ruleColorMap.end()) {
        return _ruleColorMap[rule];
    }
    return _ruleColorMap["NONE"]; // Default to 'off' if rule not found
}

void LedController::initRuleColorMap() {
    _ruleColorMap["VFR"] = _pixels.Color(0, _brightness, 0);               // green
    _ruleColorMap["IFR"] = _pixels.Color(_brightness, 0, 0);               // red
    _ruleColorMap["MVFR"] = _pixels.Color(0, 0, _brightness);              // blue
    _ruleColorMap["LIFR"] = _pixels.Color(_brightness, 0, _brightness);    // magenta
    _ruleColorMap["NONE"] = 0;                                             // off
}
