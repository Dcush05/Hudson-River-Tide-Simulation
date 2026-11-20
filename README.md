# Hudson River Tide Simulation

Run `run-native.bat --build` with Clang and the Windows C++ build tools.
This builds the app and launches it only after a successful build. For the browser build, activate the Emscripten SDK, run
`bbuild.bat web`, then run `run-web.bat`.

Click or drag the NOAA tide prediction slider from launch time to 24 hours ahead in
six-minute steps. Play or pause the forecast, step forward or backward, or switch between 1x and 2x playback. The left view covers The Battery to Beacon via Spuyten Duyvil.
The right view covers Beacon to Turkey Point. The light band marks where the
predicted high tide is passing through a reach. The station panel shows predicted
heights for the selected time and the latest NOAA observations retrieved at
launch for The Battery and Turkey Point.

The simulation uses [NOAA CO-OPS predictions and water-level observations](https://api.tidesandcurrents.noaa.gov/api/prod/).
Heights are in metres above each station's local mean lower low water (MLLW).
The views use schematic terrain and station positions. Between gauges, the
simulation interpolates the timing and height of NOAA high and low tides, then
fits a smooth curve between those turning points.
