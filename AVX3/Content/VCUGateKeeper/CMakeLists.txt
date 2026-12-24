cmake_minimum_required(VERSION 3.16)
project(VCUGateKeeper VERSION 1.0 LANGUAGES CXX)

add_custom_target(VCUGateKeeper_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/VCUGateKeeper/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface/Generated
    ${AVX3_ROOT}/Content/VCUGateKeeper/Source
)

#VCUGateKeeper
set(VCUGATEKEEPER_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/VCUGateKeeperDiagnostics.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/HAL-LinuxSim.cpp
)
set_source_files_properties(${VCUGATEKEEPER_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(VCUGateKeeper 
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/GateKeeperFrameFilters.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/VCUGateKeeper.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/VCUGateKeeperFaultMonitor.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/VCUgatePowerMonitor.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/VCUGateKeeperDiagnostics.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
#     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/VCUGateKeeper/Source/Generated/HAL-LinuxSim.cpp
)
target_precompile_headers(VCUGateKeeper PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(VCUGateKeeper PRIVATE
    AVX3Calibration
    AVX3MemoryStructures
    AVX3NodeDataStore
    AVX3NodeRecords
    AVX3Population
    AVX3Protocol
    AVX3SystemModel
    AVX3SystemTracking
    AVX3Types
    BaseProtocol
    Common
    HamRTime
    HJDatalinkComms
    HJDataUtilities
    HJFileSystem
    HJHAL
    HJIdentity
    HJNetworkComms
    HJProtocol
    HJTypes
    IPCProtocol
    ISO11783Comms
    ISO11783Protocol
    NMEA0183Types
    NMEA2000Comms
    NMEA2000Protocol
    NMEA2000Types
    SystemModelBase
    XCTypes
)
add_dependencies(VCUGateKeeper VCUGateKeeper_run_external_make)
