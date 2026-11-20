@echo off
setlocal
pushd "%~dp0" || exit /b 1

if /i "%~1"=="--build" (
    call bbuild.bat native
    if errorlevel 1 (
        popd
        exit /b 1
    )
)

pushd "build\native" || (popd & exit /b 1)
set "TIDE_RUN_EXE=HudRiverTideSim.exe"
if exist "latest-native.txt" set /p TIDE_RUN_EXE=<"latest-native.txt"
if not exist "%TIDE_RUN_EXE%" (
    echo [ERROR] Native executable missing. Run run-native.bat --build.
    popd
    popd
    exit /b 1
)
echo Running %TIDE_RUN_EXE%
"%TIDE_RUN_EXE%"
set "TIDE_RUN_EXIT=%ERRORLEVEL%"
popd
popd
exit /b %TIDE_RUN_EXIT%
