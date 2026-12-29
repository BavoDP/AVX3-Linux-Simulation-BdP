cmake_minimum_required(VERSION 3.16)
project(CCUControl VERSION 1.0 LANGUAGES CXX)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/CCUControl/Source
)

#CCUControl
set(CCUCONTROL_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/CCUControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Generated/HAL-LinuxSim.cpp
)
add_executable(CCUControl 
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUBatteryInputManager.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControl.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControlAdjustmentsOwner.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControlFaultMonitor.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControlMeasurements.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControlParameters.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControlSynchronisation.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUControlUnitMonitor.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUJetOilMonitor.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CCUThrottleBiasActuator.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CombinedControlModelManager.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CombinedControlSourceManager.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/CombinedPropulsionLineErrorControllerData.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/Context.cpp
     ${AVX3_ROOT}/Content/CCUControl/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${CCUCONTROL_GENERATED_SOURCES}
)
target_precompile_headers(CCUControl PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(CCUControl PRIVATE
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
    JetControlCommon
    NMEA0183Types
    NMEA0183Protocol
    NMEA2000Comms
    NMEA2000Protocol
    NMEA2000Types
    SystemModelBase
    XCTypes
    JetControlCommon
    PropulsionControlCommon
    VesselControlCommon
)
avx3_codegen(CCUControl 
    OUTPUTS ${CCUCONTROL_GENERATED_SOURCES}
)
