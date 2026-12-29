# Builds every simulator. Each app subdirectory is also a standalone CMake project:
#   cmake -S JCUControl -B build/jcu
# or build a single target from here with: cmake --build <dir> --target JCUControl
cmake_minimum_required(VERSION 3.16)
project(AVX3LinuxSimulators LANGUAGES CXX)

get_filename_component(AVX3_ROOT "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)
find_program(MAKE_EXE NAMES gmake make)


add_subdirectory(Content/ACUBusGuardian)
add_subdirectory(Content/ACUControl)
add_subdirectory(Content/BIUConsole)
add_subdirectory(Content/CCUControl)
add_subdirectory(Content/CIUConsole)
add_subdirectory(Content/JetControlCommon)
add_subdirectory(Content/JCUControl)
add_subdirectory(Content/LCULocalControl)
add_subdirectory(Content/PropulsionControlCommon)
add_subdirectory(Content/PCUBackupControl)
add_subdirectory(Content/PCUPropulsionLine)
add_subdirectory(Content/SDUAPI)
add_subdirectory(Content/SDUConsole)
add_subdirectory(Content/SDUDisplay)
add_subdirectory(Content/VesselControlCommon)
add_subdirectory(Content/VCUControl)
add_subdirectory(Content/VCUGateKeeper)
