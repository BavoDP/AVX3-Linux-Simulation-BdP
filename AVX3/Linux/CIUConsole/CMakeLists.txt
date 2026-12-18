cmake_minimum_required(VERSION 3.16)
project(CIUConsole VERSION 1.0 LANGUAGES CXX)

include(${CMAKE_CURRENT_LIST_DIR}/../cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/CIUConsole/Source
)

#CIUConsole
add_executable(CIUConsole 
     ${AVX3_ROOT}/Content/CIUConsole/Source/BackupAvailabilityLamp.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/BackupGearboxLamp.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/BackupJetAxesLamp.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUConsole.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUConsoleFaultMonitor.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUConsoleButtonMonitor.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUConsoleIndicatorMap.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUConsoleInputMap.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUConsoleParameters.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUModelManager.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/CIUSourceManager.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Context.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/CIUConsoleDiagnostics.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Linux/Main/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/CIUConsole/Source/Generated/HAL-Linux.cpp #edited - not generated
)
target_precompile_headers(CIUConsole PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(CIUConsole PRIVATE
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
#target_link_options(CIUConsole PRIVATE "-Wl,--unresolved-symbols=ignore-all")
