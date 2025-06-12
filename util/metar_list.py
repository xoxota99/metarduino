#!python3

# This script generates a list of METAR stations for a specific region.

import avwx

FILTER_COUNTRIES = ["CA"]
FILTER_STATES = ["ON"]

stations = avwx.station.station_list(reporting=True)
for s in stations:
    print(f"verifying '{s}'")
    m = avwx.Metar(s)
    if m.station.country in FILTER_COUNTRIES and \
            m.station.state in FILTER_STATES:
        if m.update():
            print(f'"{m.station.icao}",')
        else:
            print(f"Failed to update {m.station.icao} - {m.station.name}")
    else:
        print(f"Skipping {m.station.icao} - {m.station.name} "
              f"({m.station.country}, {m.station.state})")
# End of script
