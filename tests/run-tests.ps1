param([switch]$Live)
$ErrorActionPreference = 'Stop'
Push-Location "$PSScriptRoot/.."
try {
    & ./tests/launcher_test.ps1
    $flags = @('-std=c++20','-Isrc','-Iinclude','-Iinclude/curl/include')
    foreach ($mode in @('offline','live')) {
        if ($mode -eq 'live') {
            if (!$Live) { break }
            $flags += @('-DNOAA_LIVE','-Llib','-llibcurl')
        }
        $exe = "./build/native/noaa-$mode-check.exe"
        & clang++ @flags tests/noaa_test.cpp src/simdjson.cpp -o $exe
        if ($LASTEXITCODE) { throw "NOAA $mode build failed" }
        & $exe
        if ($LASTEXITCODE) { throw "NOAA $mode checks failed" }
    }
} finally { Pop-Location }
