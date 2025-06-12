#ifndef __MOCK_AVWX_API_H__
#define __MOCK_AVWX_API_H__

#include <Arduino.h>
#include <map>
#include <string>

/**
 * A mock for the AVWX API to use in testing.
 * This allows testing without an internet connection.
 */
class MockAvwxApi {
public:
    /**
     * Constructor for the MockAvwxApi.
     */
    MockAvwxApi() {
        reset();
    }
    
    /**
     * Reset the mock to its default state.
     */
    void reset() {
        _responses.clear();
        _defaultResponse = "{\"flight_rules\":\"VFR\"}";
        _shouldFail = false;
        _failureCode = 404;
    }
    
    /**
     * Set a specific response for an ICAO code.
     * @param icaoCode The ICAO code to set a response for
     * @param response The JSON response string
     */
    void setResponse(const String& icaoCode, const String& response) {
        _responses[icaoCode.c_str()] = response.c_str();
    }
    
    /**
     * Set the default response for any ICAO code without a specific response.
     * @param response The JSON response string
     */
    void setDefaultResponse(const String& response) {
        _defaultResponse = response;
    }
    
    /**
     * Configure the mock to simulate API failures.
     * @param shouldFail Whether the API should fail
     * @param failureCode The HTTP status code to return on failure
     */
    void setFailure(bool shouldFail, int failureCode = 404) {
        _shouldFail = shouldFail;
        _failureCode = failureCode;
    }
    
    /**
     * Get the response for a specific ICAO code.
     * @param icaoCode The ICAO code to get a response for
     * @return A pair containing the HTTP status code and response string
     */
    std::pair<int, String> getResponse(const String& icaoCode) {
        if (_shouldFail) {
            return std::make_pair(_failureCode, String(""));
        }
        
        std::string code = icaoCode.c_str();
        if (_responses.find(code) != _responses.end()) {
            return std::make_pair(200, String(_responses[code].c_str()));
        }
        
        return std::make_pair(200, _defaultResponse);
    }
    
private:
    std::map<std::string, std::string> _responses;
    String _defaultResponse;
    bool _shouldFail;
    int _failureCode;
};

#endif // __MOCK_AVWX_API_H__
