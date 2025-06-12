#!python3

# This script generates a list of METAR stations for a specific region.
# requires the avwx package to be installed (pip3 install avwx-engine)

import avwx
import time

FILTER_COUNTRIES = ["CA"]
FILTER_STATES = ["ON"]

MAX_RETRIES = 3
RETRY_DELAY = 2  # seconds

stations = avwx.station.station_list(reporting=True)

for s in stations:
    retries = 0
    success = False
    
    while retries < MAX_RETRIES and not success:
        try:
            m = avwx.Metar(s)
            success = True
        except Exception as e:
            retries += 1
            if retries < MAX_RETRIES:
                # print(f"Error fetching METAR for {s}, retry {retries}/{MAX_RETRIES}: {str(e)}")
                time.sleep(RETRY_DELAY)
            else:
                print(f"Failed to fetch METAR for {s} after {MAX_RETRIES} attempts: {str(e)}")
                continue
    
    if not success:
        continue
        
    try:
        if m.station.country in FILTER_COUNTRIES and \
                m.station.state in FILTER_STATES:
            retries = 0
            update_success = False
            
            while retries < MAX_RETRIES and not update_success:
                try:
                    update_success = m.update()
                    if update_success:
                        print(f'"{m.station.icao}",')
                    # else:
                    #     print(f"Failed to update {m.station.icao} - {m.station.name}")
                except Exception as e:
                    retries += 1
                    if retries < MAX_RETRIES:
                        # print(f"Error updating METAR for {m.station.icao}, retry {retries}/{MAX_RETRIES}: {str(e)}")
                        time.sleep(RETRY_DELAY)
                    else:
                        print(f"Failed to update METAR for {m.station.icao} after {MAX_RETRIES} attempts: {str(e)}")
        else:
            pass
            # print(f"Skipping {m.station.icao} - {m.station.name} "
            #       f"({m.station.country}, {m.station.state})")
    except Exception as e:
        print(f"Error processing station {s}: {str(e)}")
# End of script
