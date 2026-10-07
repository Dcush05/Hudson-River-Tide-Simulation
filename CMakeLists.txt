cmake_minimum_required(VERSION 3.20)

project(HudsonRiverTideSimulation LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build only the library portions of the vendored dependencies. Keeping these
# options here makes native and Emscripten builds use the same dependency set.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_STATIC_LIBS ON CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(BUILD_CURL_EXE OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CURL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
set(CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)
set(CURL_USE_LIBSSH2 OFF CACHE BOOL "" FORCE)
set(USE_NGHTTP2 OFF CACHE BOOL "" FORCE)
set(CURL_ZLIB OFF CACHE STRING "" FORCE)
set(CURL_BROTLI OFF CACHE STRING "" FORCE)
set(CURL_ZSTD OFF CACHE STRING "" FORCE)
set(SIMDJSON_DEVELOPER_MODE OFF CACHE BOOL "" FORCE)
set(SIMDJSON_INSTALL OFF CACHE BOOL "" FORCE)

if(EMSCRIPTEN)
    # Browser networking is supplied by Emscripten; TLS is handled by the
    # browser rather than a native curl TLS backend.
    set(CURL_ENABLE_SSL OFF CACHE BOOL "" FORCE)
elseif(WIN32)
    set(CURL_USE_SCHANNEL ON CACHE BOOL "" FORCE)
endif()

add_subdirectory(include/simdjson EXCLUDE_FROM_ALL)
add_subdirectory(include/curl EXCLUDE_FROM_ALL)

add_library(noaa_api INTERFACE)
target_include_directories(noaa_api INTERFACE src)
target_link_libraries(noaa_api INTERFACE simdjson::simdjson CURL::libcurl)
if(NOT EMSCRIPTEN)
    add_executable(noaa_test tests/noaa_test.cpp)
    target_link_libraries(noaa_test PRIVATE noaa_api)
    enable_testing()
    add_test(NAME noaa_parser COMMAND noaa_test)
endif()

set(APP_SOURCES
    src/glad.cpp
    src/graphics/graphics.cpp
    src/graphics/Object.cpp
    src/main.cpp
    src/platform/platform.cpp
)

if(EMSCRIPTEN)
    list(APPEND APP_SOURCES src/platform/platform_web.cpp)
else()
    list(APPEND APP_SOURCES src/glad_wgl.cpp src/platform/platform_win32.cpp)
endif()

if(WIN32 AND NOT EMSCRIPTEN)
    add_executable(HudRiverTideSim WIN32 ${APP_SOURCES})
else()
    add_executable(HudRiverTideSim ${APP_SOURCES})
endif()
target_include_directories(HudRiverTideSim PRIVATE include)
target_link_libraries(HudRiverTideSim PRIVATE noaa_api)

if(MSVC)
    target_compile_options(HudRiverTideSim PRIVATE /W4)
else()
    target_compile_options(HudRiverTideSim PRIVATE -Wall -Wextra)
endif()

if(EMSCRIPTEN)
    set_target_properties(HudRiverTideSim PROPERTIES
        OUTPUT_NAME index
        SUFFIX .html
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    )
    target_compile_options(HudRiverTideSim PRIVATE "SHELL:-s USE_SDL=2")
    target_link_options(HudRiverTideSim PRIVATE
        "SHELL:-s USE_SDL=2"
        "SHELL:-s USE_WEBGL2=1"
        "SHELL:-s MIN_WEBGL_VERSION=2"
        "SHELL:-s MAX_WEBGL_VERSION=2"
        "SHELL:-s FULL_ES3=1"
        "SHELL:-s GL_ASSERTIONS=1"
        "SHELL:-s ALLOW_MEMORY_GROWTH=1"
        -gsource-map
        "SHELL:-s SAFE_HEAP=1"
        "SHELL:-s ASSERTIONS=2"
        "SHELL:-s GROWABLE_ARRAYBUFFERS=0"
        "SHELL:--preload-file ${CMAKE_SOURCE_DIR}/build/web/assets@assets"
    )
else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(HudRiverTideSim PRIVATE OpenGL::GL)
    set_target_properties(HudRiverTideSim PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    )
endif()
