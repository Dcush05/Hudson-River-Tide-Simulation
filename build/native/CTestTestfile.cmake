# CMake generated Testfile for 
# Source directory: C:/Users/scors/OneDrive/Desktop/SchoolStuff/SWE/Hudson-River-Tide-Simulation
# Build directory: C:/Users/scors/OneDrive/Desktop/SchoolStuff/SWE/Hudson-River-Tide-Simulation/build/native
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[noaa_parser]=] "C:/Users/scors/OneDrive/Desktop/SchoolStuff/SWE/Hudson-River-Tide-Simulation/build/native/noaa_test.exe")
set_tests_properties([=[noaa_parser]=] PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/scors/OneDrive/Desktop/SchoolStuff/SWE/Hudson-River-Tide-Simulation/CMakeLists.txt;44;add_test;C:/Users/scors/OneDrive/Desktop/SchoolStuff/SWE/Hudson-River-Tide-Simulation/CMakeLists.txt;0;")
subdirs("include/simdjson")
subdirs("include/curl")
