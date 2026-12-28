cmake_minimum_required(VERSION 3.16)
project(VCUControl VERSION 1.0 LANGUAGES CXX)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface/Generated
    ${AVX3_ROOT}/Content/VCUControl/Source
)

#VCUControl
set(VCUCONTROL_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/VCUControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/HAL-LinuxSim.cpp
)
add_executable(VCUControl 
     ${AVX3_ROOT}/Content/VCUControl/Source/Context.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/ParametersBackupStore.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/RemoteModelManager.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/RemoteSourceManager.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControl.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControlAdjustmentsOwner.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControlFaultMonitor.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControlMeasurements.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControlParameters.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControlSynchronisation.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUControlUnitMonitor.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/VCUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
#     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${VCUCONTROL_GENERATED_SOURCES}
)
target_precompile_headers(VCUControl PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(VCUControl PRIVATE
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
    HJThrustModels
    HJTypes
    IPCProtocol
    ISO11783Comms
    ISO11783Protocol
    NMEA0183Types
    NMEA2000Comms
    NMEA2000Protocol
    NMEA2000Types
    VesselControlCommon
    SystemModelBase
    XCTypes
)
avx3_codegen(VCUControl
    OUTPUTS ${VCUCONTROL_GENERATED_SOURCES}
)
