@echo off
setlocal enabledelayedexpansion

:: Check arguments
set "TARGET=%~1"
if "%TARGET%"=="" set "TARGET=all"

if /i "%TARGET%"=="native" goto :build_native
if /i "%TARGET%"=="web"    goto :build_web
if /i "%TARGET%"=="all"    goto :build_all
if /i "%TARGET%"=="clean"  goto :clean

echo [ERROR] Unknown option "%TARGET%".
echo Usage: build.bat [native ^| web ^| all ^| clean]
exit /b 1

:build_all
call :build_native
if errorlevel 1 exit /b 1
call :build_web
if errorlevel 1 exit /b 1
echo.
echo ===================================================
echo [ALL COMPLETE] Native binary and Web build created!
echo ===================================================
exit /b 0

:build_native
echo.
echo [1/2] Compiling native executable using Clang toolchain...
cmake -S . -B build\native -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
if errorlevel 1 (
    echo [ERROR] Native configuration failed.
    exit /b 1
)
cmake --build build\native --target HudRiverTideSim
if errorlevel 1 (
    echo [ERROR] Native build failed.
    exit /b 1
)
echo [SUCCESS] Native binary: build\native\HudRiverTideSim.exe
exit /b 0

:build_web
echo.
echo [2/2] Compiling WebAssembly using Emscripten...

:: Verify emcc is in PATH
where emcc >nul 2>nul
if errorlevel 1 (
    echo [ERROR] emcc was not found in PATH.
    echo Please run 'emsdk_env.bat' from your Emscripten SDK directory first.
    exit /b 1
)

call emcmake cmake -S . -B build\web -G Ninja -DCMAKE_BUILD_TYPE=Debug
if errorlevel 1 (
    echo [ERROR] Web configuration failed.
    exit /b 1
)
cmake --build build\web --target HudRiverTideSim
if errorlevel 1 (
    echo [ERROR] emcc compilation failed.
    exit /b 1
)

echo [SUCCESS] Web build complete: build\web\index.html
exit /b 0




:clean
echo Cleaning build directories...
if exist "build" rmdir /s /q "build"
echo [CLEAN] Removed 'build' directory.
exit /b 0
