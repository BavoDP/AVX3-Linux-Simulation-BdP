# Builds every simulator. Each app subdirectory is also a standalone CMake project:
#   cmake -S JCUControl -B build/jcu
# or build a single target from here with: cmake --build <dir> --target JCUControl
cmake_minimum_required(VERSION 3.16)
project(AVX3LinuxSimulators LANGUAGES CXX)

add_subdirectory(BIUConsole)
add_subdirectory(CIUConsole)
add_subdirectory(JCUControl)
add_subdirectory(LCULocalControl)
add_subdirectory(PCUBackupControl)
add_subdirectory(PCUPropulsionLine)
add_subdirectory(SDUAPI)
add_subdirectory(SDUConsole)
add_subdirectory(SDUDisplay)
add_subdirectory(VCUControl)
add_subdirectory(VCUGateKeeper)
