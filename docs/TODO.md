# 1. [DONE] Code Organization
   • Create a separate src/metar_client.cpp and include/metar_client.h to encapsulate the AVWX API interaction
   • Move the NeoPixel handling to a dedicated src/led_controller.cpp and include/led_controller.h
   • Create a src/wifi_manager.cpp and include/wifi_manager.h to handle WiFi connection and reconnection

# 2. [DONE] Configuration Management
   • Create a config.h file for all configurable parameters (currently scattered in main.cpp)
   • Move hardcoded values like PIN D2, INTERVAL_MILLIS, etc. to this configuration file
   • Add sample configuration files with .example extensions that can be committed to git

# 3. [DONE] Security Improvements
   • The credentials.h file contains actual credentials that should not be in version control
   • Create a credentials.h.example file with placeholder values
   • Add credentials.h to .gitignore (check if it's already there)

# 4. Error Handling
   • Add better error handling for API failures
   • Implement a visual indicator (blinking pattern) for connection issues
   • Add retry logic for failed API calls

# 5. Feature Implementations
   • Implement the dimmer knob feature mentioned in the README using the analog input
   • Add OTA (Over-the-Air) updates capability
   • Add a web interface for configuration without recompiling

# 6. Documentation
   • Create a docs directory with:
     • Wiring diagram
     • Hardware components list
     • Setup instructions
     • API documentation

# 7. [DONE] Testing
   • The test directory exists but appears empty
   • Add unit tests for the core functionality
   • Create a mock for the AVWX API for testing without internet
   • Implement unit tests for the LedController class
   • Add integration tests for the main loop logic   

# 8. Utility Scripts
   • Enhance the existing metar_list.py script with more filtering options
   • Add a script to validate the airport list
   • Create a tool to help with physical layout planning

# 9. Build System
   • Add different build environments in platformio.ini (debug, release)
   • Configure CI/CD for automated testing

# 10. Code Quality
    • Add comments to explain the color mapping logic
    • Implement a more robust state machine for the main loop
    • Add logging levels (debug, info, error)
