# Hudson-River-Tide-Simulation

Build the native app with `build.bat native` (requires Clang, CMake and Ninja).

The NOAA API returns observed water levels from The Battery (station 8518750)
by default. Heights are metres above MLLW and timestamps are UTC. Missing
heights are represented by `std::nullopt`; quality codes and flags are preserved.

```cpp
#include "api/api.hpp"

Station station = noaa::get_water_levels();
// Or request a specific station and day (YYYYMMDD):
Station historical = noaa::get_water_levels("8518750", "20261006");
```

Transport failures, NOAA API errors, and malformed responses throw exceptions.
These are water-height observations; the API does not fetch current velocities.

Run the parser tests and an optional live NOAA request:

```powershell
cmake --build build/native --target noaa_test
ctest --test-dir build/native --output-on-failure
./build/native/noaa_test.exe --live
```

The live check requires internet access. Native fetching has been verified;
browser fetching still requires an Emscripten-compatible networking path.
