@echo off
setlocal enabledelayedexpansion

:: 1. Check and default arguments
set "TARGET=%~1"
set "BUILD=%~2"
if "%TARGET%"=="" set "TARGET=all"
if "%BUILD%"=="" set "BUILD=release"

:: 2. Validate BUILD argument
if /i not "%BUILD%"=="debug" if /i not "%BUILD%"=="release" (
    echo [ERROR] Unknown build mode "%BUILD%".
    echo Usage: build.bat [native ^| web ^| all ^| clean] [debug ^| release]
    exit /b 1
)

:: 3. Set compiler flags BEFORE jumping to build targets
set "BASE_FLAGS=-std=c++20 -Iinclude -Iinclude/curl/include -Llib -llibcurl -lopengl32 -lfreetype -llibpng16 -lzlib -lbrotlidec -lbrotlicommon -lbz2"

if /i "%BUILD%"=="debug" (
    set "CXXFLAGS=%BASE_FLAGS% -DDEBUG -Wall -Wextra -g"
) else (
    set "CXXFLAGS=%BASE_FLAGS% -DNDEBUG -O2"
)

:: 4. Source files
set "PLATFORM_WIN32_SRC=src\platform\platform.cpp src\platform\platform_win32.cpp"
set "PLATFORM_WEB_SRC=src\platform\platform.cpp src\platform\platform_web.cpp"

:: 5. Route to target
if /i "%TARGET%"=="native" goto :build_native
if /i "%TARGET%"=="web"    goto :build_web
if /i "%TARGET%"=="all"    goto :build_all
if /i "%TARGET%"=="clean"  goto :clean

echo [ERROR] Unknown target "%TARGET%".
echo Usage: build.bat [native ^| web ^| all ^| clean] [debug ^| release]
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
echo [1/2] Compiling native executable (%BUILD% mode) using Clang toolchain...
if not exist "build\native" mkdir "build\native"

:: Use a fresh path so Windows can keep a previous executable open.
set "TIDE_NATIVE_EXE=HudRiverTideSim-build-%RANDOM%-%RANDOM%.exe"
clang++ %CXXFLAGS% src\*.cpp src\graphics\*.cpp %PLATFORM_WIN32_SRC% -o "build\native\%TIDE_NATIVE_EXE%"
if errorlevel 1 (
    echo [ERROR] Native build failed.
    exit /b 1
)

echo %TIDE_NATIVE_EXE%> "build\native\latest-native.txt"
if errorlevel 1 (
    echo [ERROR] Could not record the new native executable.
    exit /b 1
)
echo [SUCCESS] Native binary: build\native\%TIDE_NATIVE_EXE%
exit /b 0

:build_web
echo.
echo [2/2] Compiling WebAssembly using Emscripten...

where emcc >nul 2>nul
if errorlevel 1 (
    echo [ERROR] emcc was not found in PATH.
    echo Please run 'emsdk_env.bat' from your Emscripten SDK directory first.
    exit /b 1
)

if not exist "build\web" mkdir "build\web"
em++ -std=c++20 -Iinclude src\language_table.cpp src\glad.cpp src\simdjson.cpp src\graphics\graphics.cpp src\graphics\Ui.cpp src\graphics\screen.cpp src\graphics\Object.cpp src\main.cpp %PLATFORM_WEB_SRC% --shell-file shell_full_screen.html -o build\web\index.html --preload-file build\web\assets@\assets -s USE_SDL=2 -s USE_WEBGL2=1 -s MIN_WEBGL_VERSION=2 -s MAX_WEBGL_VERSION=2 -s FULL_ES3=1 -s GL_ASSERTIONS=1 -s ALLOW_MEMORY_GROWTH=1 -gsource-map -s SAFE_HEAP=1 -s ASSERTIONS=2 -s GROWABLE_ARRAYBUFFERS=0 -s USE_ZLIB=1 -s USE_FREETYPE=1 -s FETCH -s STACK_SIZE=256MB -s INITIAL_MEMORY=512MB -fexceptions -s ASYNCIFY -s MAXIMUM_MEMORY=2GB

if errorlevel 1 (
    echo [ERROR] emcc compilation failed.
    exit /b 1
)

powershell -NoProfile -File packaging/add-web-download.ps1 -IndexPath build/web/index.html
if errorlevel 1 exit /b 1
echo [SUCCESS] Web build complete: build\web\index.html
exit /b 0

:clean
echo Cleaning build directories...
if exist "build" rmdir /s /q "build"
echo [CLEAN] Removed 'build' directory.
exit /b 0

