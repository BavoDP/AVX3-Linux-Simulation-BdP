cmake_minimum_required(VERSION 3.16)
project(ACUBusGuardian VERSION 1.0 LANGUAGES CXX)

add_custom_target(run_external_make ALL
    COMMAND make -C GenerateCode.mk all
    COMMENT "Running code generation Makefile"
)


include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)


#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/ACUBusGuardian/Source
)

#ACUBusGuardian
add_executable(ACUBusGuardian 
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/BackupAvailabilityLamp.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/BackupGearboxLamp.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/BackupJetAxesLamp.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/ACUBusGuardian.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/ACUBusGuardianFaultMonitor.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/ACUBusGuardianButtonMonitor.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/ACUBusGuardianIndicatorMap.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/ACUBusGuardianInputMap.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/ACUBusGuardianParameters.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/BIUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/BIUModelManager.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/PropulsionLineLamp.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/TerminatorSetupManager.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/TerminatorSetupSTM.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/BaseTerminatorSetupSTM.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/ACUBusGuardianDiagnostics.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/ACUBusGuardian/Source/Generated/HAL-Linux.cpp #edited - not generated
)
target_precompile_headers(ACUBusGuardian PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(ACUBusGuardian     PRIVATE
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
#target_link_options(ACUBusGuardian PRIVATE "-Wl,--unresolved-symbols=ignore-all")
