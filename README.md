# Hudson River Tide Simulation

Run `run-native.bat --build` with Clang and the Windows C++ build tools.
This builds the app and launches it only after a successful build. For the browser build, activate the Emscripten SDK, run
`bbuild.bat web`, then run `run-web.bat`.

The station views support playback and 2D/3D display. Live water levels come from
[NOAA CO-OPS](https://api.tidesandcurrents.noaa.gov/api/prod/) in metres above
local MLLW with station-local timestamps. The app uses harmonic predictions
when a live request fails or returns no usable readings.

## Windows tests

Run from the repository root with the same Clang toolchain as the native build.

~~~powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-tests.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\run-tests.ps1 -Live
~~~

The first command runs launcher simulations and offline NOAA tests. Invalid
response diagnostics are expected for the negative cases. The second also
requests observations from The Battery over HTTPS. The launcher tests mock
release downloads, signatures, prompts and processes. They compute real SHA-256
hashes on temporary test files and never install an update.

## Windows installer and updates

The installed Start Menu shortcut opens High Tide and checks the latest stable
GitHub release in the background. When a newer installer has downloaded and
passed verification, High Tide shows **Restart to update**. Declining keeps the
current session open. Accepting closes High Tide, installs the update for the
current Windows user, and opens it again.

Build the installer from a Visual Studio developer PowerShell with Clang,
Inno Setup (ISCC), the Windows SDK, and an x64 zlib DLL available:

```powershell
.\packaging\windows\build-installer.ps1 -Version 1.0.0 -SignerThumbprint CERTIFICATE_THUMBPRINT -ZlibPath C:\path\to\zlib1.dll
```

Replace the example certificate thumbprint with the one for your Windows
code-signing certificate. The updater expects the same signing certificate
on subsequent releases. For a local installer preview, use
`-UnsignedPreview` instead of `-SignerThumbprint`. Preview installs skip
automatic update checks.

Publish `build/installer/v1.0.0/HighTide-Setup.exe` as an asset named
`HighTide-Setup.exe` on the repository's stable `v1.0.0` GitHub release.
Increment the version for each release. Both the browser download link and
the installed updater use the latest stable release. The updater compares
the installer with GitHub's SHA-256 digest and verifies its Authenticode
signature before offering to restart.
