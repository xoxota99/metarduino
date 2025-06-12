#!python3

# This script generates a list of METAR stations for a specific region.
# It uses the same API endpoint as the Arduino application.
# requires the avwx package to be installed (pip3 install avwx-engine)
# requires the requests package to be installed (pip3 install requests)

import avwx
import requests
import time
import json
import os
import sys

# Import configuration from external file
try:
    from config import (
        AVWX_API_BASE_URL, 
        AVWX_API_PARAMS, 
        AVWX_TOKEN,
        FILTER_COUNTRIES,
        FILTER_STATES,
        MAX_RETRIES,
        RETRY_DELAY
    )
except ImportError:
    print("Error: config.py not found.")
    print("Please copy config.py.example to config.py and update with your credentials.")
    sys.exit(1)

def get_flight_rules(icao_code):
    """
    Fetch flight rules for an ICAO code using the same API as the Arduino app.
    Returns the flight rules string or None if unsuccessful.
    """
    url = f"{AVWX_API_BASE_URL}{icao_code}{AVWX_API_PARAMS}{AVWX_TOKEN}"
    
    for attempt in range(MAX_RETRIES):
        try:
            response = requests.get(url, timeout=15)
            if response.status_code == 200:
                data = response.json()
                flight_rules = data.get('metar').get('flight_rules')
                return flight_rules
            else:
                print(f"HTTP error {response.status_code} for {icao_code}, attempt {attempt+1}/{MAX_RETRIES}")
        except Exception as e:
            print(f"Error fetching data for {icao_code}, attempt {attempt+1}/{MAX_RETRIES}: {str(e)}")
        
        if attempt < MAX_RETRIES - 1:
            time.sleep(RETRY_DELAY)
    
    return None

# Get list of stations that report METARs
stations = avwx.station.station_list(reporting=True)

for s in stations:
    # print(f"Verifying '{s}'")
    
    # First get the station info to check country/state
    try:
        m = avwx.Metar(s)
        
        # Check if station is in our target region
        if m.station.country in FILTER_COUNTRIES and m.station.state in FILTER_STATES:
            # Use our API call instead of m.update()
            flight_rules = get_flight_rules(s)
            
            if flight_rules:
                print(f'"{s}",  # {m.station.name}')
            # else:
                # print(f"Skipping {s} - {m.station.name} (No flight rules data available)")
        # else:
        #     print(f"Skipping {s} - {m.station.name} "
                #   f"({m.station.country}, {m.station.state})")
    except Exception as e:
        print(f"Error processing station {s}: {str(e)}")

# End of script
