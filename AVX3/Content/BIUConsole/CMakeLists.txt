cmake_minimum_required(VERSION 3.16)
project(BIUConsole VERSION 1.0 LANGUAGES CXX)

add_custom_target(BIUConsole_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/BIUConsole/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)


include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)



#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/BIUConsole/Source
)

#BIUConsole
set(BIUCONSOLE_GENERATED_SOURCES
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/BaseTerminatorSetupSTM.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/BIUConsoleDiagnostics.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/FunctionTriggers.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/NetworkPools-Win32.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/NetworkStack.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PeriodicTriggers.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGCommandTriggers.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGComplexRequestTriggers.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGRequestTriggers.cpp
    ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/HAL-Linux.cpp #edited - not generated
)
set_source_files_properties(${BIUCONSOLE_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(BIUConsole 
     ${AVX3_ROOT}/Content/BIUConsole/Source/BackupAvailabilityLamp.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BackupGearboxLamp.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BackupJetAxesLamp.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUConsole.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUConsoleFaultMonitor.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUConsoleButtonMonitor.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUConsoleIndicatorMap.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUConsoleInputMap.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUConsoleParameters.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/BIUModelManager.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/PropulsionLineLamp.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/TerminatorSetupManager.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/TerminatorSetupSTM.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/BaseTerminatorSetupSTM.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/BIUConsoleDiagnostics.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/BIUConsole/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

)
target_precompile_headers(BIUConsole PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(BIUConsole PRIVATE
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
add_dependencies(BIUConsole BIUConsole_run_external_make)
