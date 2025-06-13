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
import math


def get_flight_rules(icao_code, api_base_url, api_params, token, max_retries, retry_delay):
    """
    Fetch flight rules for an ICAO code using the same API as the Arduino app.
    Returns the flight rules string or None if unsuccessful.
    """
    url = f"{api_base_url}{icao_code}{api_params}{token}"
    
    for attempt in range(max_retries):
        try:
            response = requests.get(url, timeout=15)
            if response.status_code == 200:
                data = response.json()
                flight_rules = data.get('metar').get('flight_rules')
                return flight_rules
            else:
                print(f"HTTP error {response.status_code} for {icao_code}, attempt {attempt+1}/{max_retries}")
        except Exception as e:
            print(f"Error fetching data for {icao_code}, attempt {attempt+1}/{max_retries}: {str(e)}")
        
        if attempt < max_retries - 1:
            time.sleep(retry_delay)
    
    return None


def get_metar_stations():
    """
    Main function to retrieve METAR stations that match the filter criteria.
    Returns a list of valid station codes.
    """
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

    # Get list of stations that report METARs
    all_stations = avwx.station.station_list(reporting=True)

    # Create an array to collect valid stations
    valid_stations = []

    for s in all_stations:
        # First get the station info to check country/state
        try:
            m = avwx.Metar(s)
            
            # Check if station is in our target region
            if m.station.country in FILTER_COUNTRIES and m.station.state in FILTER_STATES:
                # Use our API call instead of m.update()
                flight_rules = get_flight_rules(
                    s, 
                    AVWX_API_BASE_URL, 
                    AVWX_API_PARAMS, 
                    AVWX_TOKEN,
                    MAX_RETRIES,
                    RETRY_DELAY
                )
                
                if flight_rules:
                    # Just add the ICAO code to the list
                    valid_stations.append(s)
        except Exception as e:
            print(f"Error processing station {s}: {str(e)}")

    return valid_stations


def dijkstra(stations):
    """
    Get detailed airport information for each valid METAR station,
    then calculate the shortest path to visit all airports using Dijkstra's algorithm.
    Starts with the eastern-most airport (highest longitude).
    """
    # Import API key from config file
    try:
        from config import (API_NINJAS_KEY, API_NINJAS_ENDPOINT)
    except ImportError:
        print("Error: config.py not found.")
        print("Please create config.py with your API keys.")
        sys.exit(1)
    
    # API endpoint
    api_url = API_NINJAS_ENDPOINT
    
    # Headers with API key
    headers = {
        'X-Api-Key': API_NINJAS_KEY
    }
    
    # Dictionary to store airport data
    airports = {}
    
    # Process each station to get coordinates
    # print("Fetching airport data...")
    for icao_code in stations:
        try:
            # Prepare the query parameters
            params = {'icao': icao_code}
            
            # Make the API request
            response = requests.get(api_url, headers=headers, params=params)
            
            # Check if the request was successful
            if response.status_code == 200:
                # Parse the JSON response
                airport_data = response.json()
                
                if airport_data and len(airport_data) > 0:
                    # Store the airport data with coordinates
                    airports[icao_code] = {
                        'name': airport_data[0].get('name'),
                        'city': airport_data[0].get('city'),
                        'latitude': airport_data[0].get('latitude'),
                        'longitude': airport_data[0].get('longitude')
                    }
                    # print(f"Retrieved data for {icao_code} - {airports[icao_code]['name']}")
                else:
                    print(f"No data found for {icao_code}")
            else:
                print(f"Error fetching details for {icao_code}: HTTP {response.status_code}")
                
        except Exception as e:
            print(f"Exception when fetching details for {icao_code}: {str(e)}")
            
        # Add a small delay to avoid rate limiting
        time.sleep(0.25)
    
    # Calculate distances between all pairs of airports
    def calculate_distance(lat1, lon1, lat2, lon2):
        """Calculate the great circle distance between two points in kilometers."""
        # Convert decimal degrees to radians
        lat1, lon1, lat2, lon2 = map(math.radians, [lat1, lon1, lat2, lon2])
        
        # Haversine formula
        dlon = lon2 - lon1
        dlat = lat2 - lat1
        a = math.sin(dlat/2)**2 + math.cos(lat1) * math.cos(lat2) * math.sin(dlon/2)**2
        c = 2 * math.asin(math.sqrt(a))
        r = 6371  # Radius of earth in kilometers
        return c * r
    
    # Build a graph of distances between airports
    graph = {}
    for icao1 in airports:
        graph[icao1] = {}
        for icao2 in airports:
            if icao1 != icao2:
                dist = calculate_distance(
                    airports[icao1]['latitude'], airports[icao1]['longitude'],
                    airports[icao2]['latitude'], airports[icao2]['longitude']
                )
                graph[icao1][icao2] = dist
    
    # Find shortest path using a greedy approach (nearest neighbor)
    def find_shortest_path(graph, start):
        """Find shortest path visiting all airports starting from 'start'."""
        path = [start]
        current = start
        unvisited = set(graph.keys()) - {start}
        
        while unvisited:
            # Find the nearest unvisited airport
            nearest = min(unvisited, key=lambda x: graph[current][x])
            path.append(nearest)
            current = nearest
            unvisited.remove(nearest)
        
        return path
    
    # If we have airports with coordinates, find the shortest path
    if airports:
        # Find the eastern-most airport (highest longitude value)
        eastern_most = max(airports.keys(), key=lambda x: airports[x]['longitude'])
        # print(f"\nStarting with eastern-most airport: {eastern_most} - {airports[eastern_most]['name']}")
        # print(f"Longitude: {airports[eastern_most]['longitude']}")
        
        # Start from the eastern-most airport
        shortest_path = find_shortest_path(graph, eastern_most)
        
        # Print the optimized route
        # print("\n--- Optimized Route Using Dijkstra's Algorithm ---")
        total_distance = 0
        for i in range(len(shortest_path)):
            current = shortest_path[i]
            # print(f"{i+1}. {current} - {airports[current]['name']} ({airports[current]['city']}) - Longitude: {airports[current]['longitude']}")
            
            # Calculate total distance
            if i < len(shortest_path) - 1:
                next_airport = shortest_path[i+1]
                distance = graph[current][next_airport]
                total_distance += distance
        
        # print(f"\nTotal distance: {total_distance:.2f} km")
        
        # Return the optimized path
        return shortest_path
    else:
        print("No airport data available to calculate paths.")
        return []


# Entry point
if __name__ == "__main__":
    # Get the valid stations
    stations = get_metar_stations()
    
    if len(sys.argv) > 1 and sys.argv[1] == "--sort":
        shortest_path = dijkstra(stations)
        
        print("Flight Plan: ")
        for airport in shortest_path:
            print(f"{airport} ", end="")
        
        print()
        print("C++ Array")
        print("{")
        for airport in shortest_path:
            print(f'"{airport}", ', end="")
        
        print()
        print("}")
        print()
    else:
        # Print all valid stations
        for station in stations:
            print(f'"{station}",')

# End of script
