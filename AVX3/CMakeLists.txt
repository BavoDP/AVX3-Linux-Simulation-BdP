# Builds every simulator. Each app subdirectory is also a standalone CMake project:
#   cmake -S JCUControl -B build/jcu
# or build a single target from here with: cmake --build <dir> --target JCUControl
cmake_minimum_required(VERSION 3.16)
project(AVX3LinuxSimulators LANGUAGES CXX)

get_filename_component(AVX3_ROOT "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)

add_subdirectory(Content/BIUConsole Output/Linux)
add_subdirectory(Content/CIUConsole Output/Linux)
add_subdirectory(Content/JCUControl Output/Linux)
add_subdirectory(Content/LCULocalControl Output/Linux)
add_subdirectory(Content/PCUBackupControl Output/Linux)
add_subdirectory(Content/PCUPropulsionLine Output/Linux)
add_subdirectory(Content/SDUAPI Output/Linux)
add_subdirectory(Content/SDUConsole Output/Linux)
add_subdirectory(Content/SDUDisplay Output/Linux)
add_subdirectory(Content/VCUControl Output/Linux)
add_subdirectory(Content/VCUGateKeeper Output/Linux)
