# Metarduino Tests

This directory contains unit tests for the Metarduino project using the Unity testing framework.

## Test Structure

Tests are organized into subdirectories following PlatformIO's conventions:

- `test_led_controller/`: Tests for the LED controller functionality
- `test_main/`: Tests for the main application logic
- `test_wifi_manager/`: Tests for WiFi connection management

## Running Tests

To run the tests, use the following command:

```bash
pio test -e test
```

To run tests without uploading to the device (compilation only):

```bash
pio test -e test --without-uploading
```

For verbose output to debug issues:

```bash
pio test -e test -vvv
```

## Mock Implementations

The project uses several mock implementations for testing:

- `Adafruit_NeoPixel.h`: Mock implementation of the Adafruit NeoPixel library
- `test_main/mock_avwx_api.h`: Mock implementation of the AVWX API
- `mock_wifi.h`: Mock implementation of WiFi functionality

The mock implementations allow testing without requiring actual hardware or internet connectivity.

## Test Files Structure

Each test file follows this structure:

1. `setUp()` and `tearDown()` functions for test initialization and cleanup
2. Individual test functions that start with `test_`
3. A `RUN_UNITY_TESTS()` function that runs all tests
4. Arduino-specific `setup()` and `loop()` functions that call `RUN_UNITY_TESTS()`

## Configuration

Tests are configured in `platformio.ini` under the `[env:test]` environment:

- Uses the Unity testing framework
- Includes the test directory in the include path
- Defines the `TESTING` macro to enable mock implementations
- Excludes `main.cpp` from the test build to avoid conflicts

## Helper Files

- `unity_config.h`: Configuration for the Unity test framework
- `unity_putchar.cpp`: Implementation of the output function for Unity

## Adding New Tests

To add a new test file:

1. Create a new subdirectory starting with `test_`
2. Create a `.cpp` file in that directory
3. Include the Unity framework and the module you want to test
4. Implement `setUp()`, `tearDown()`, and test functions
5. Add a `RUN_UNITY_TESTS()` function that calls `UNITY_BEGIN()`, `RUN_TEST()`, and `UNITY_END()`
6. Implement `setup()` and `loop()` functions that call `RUN_UNITY_TESTS()`

## Dependency Injection

The project uses dependency injection to facilitate testing:

- `LedController` accepts an `Adafruit_NeoPixel` instance in its constructor
- This allows tests to inject mock implementations for verification

## Known Issues

- When running tests on the device, you may encounter upload errors if the device is not properly connected
- Memory constraints on the ESP8266 may limit the number of tests that can be run at once
