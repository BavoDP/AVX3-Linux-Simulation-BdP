cmake_minimum_required(VERSION 3.16)
project(SDUConsole VERSION 1.0 LANGUAGES CXX)

add_custom_target(SDUConsole_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/SDUConsole/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/SDUConsole/Source
)

#SDUConsole
set(SDUCONSOLE_GENERATED_SOURCES
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/FunctionTriggers.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/NetworkPools-Win32.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/NetworkStack.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PeriodicTriggers.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGCommandTriggers.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGComplexRequestTriggers.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGRequestTriggers.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGTriggers.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/SDUConsoleDiagnostics.cpp
    ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/HAL-LinuxSim.cpp
)
set_source_files_properties(${SDUCONSOLE_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(SDUConsole 
     ${AVX3_ROOT}/Content/SDUConsole/Source/AlarmLamp.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/ConsoleModelManager.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/ConsoleNotificationManager.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/ConsoleSourceManager.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Context.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/IlluminationInputMonitor.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/InputAvailabilityLamp.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/InputAvailabilityManager.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsole.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsoleButtonMonitor.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsoleFaultMonitor.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsoleFrameFilters.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsoleIndicatorMap.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsoleInputMap.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUConsoleParameters.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/SDUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/SDUConsoleDiagnostics.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/SDUConsole/Source/Generated/HAL-LinuxSim.cpp
)
target_precompile_headers(SDUConsole PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(SDUConsole PRIVATE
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
    JetControlCommon
    NMEA0183Types
    NMEA2000Comms
    NMEA2000Protocol
    NMEA2000Types
    SystemModelBase
    XCTypes
)
add_dependencies(SDUConsole SDUConsole_run_external_make)
