cmake_minimum_required(VERSION 3.16)
project(PCUPropulsionLine VERSION 1.0 LANGUAGES CXX)


include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/PropulsionControlCommon/Interface
    ${AVX3_ROOT}/Content/PCUPropulsionLine/Source
    ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2
)

#PCUPropulsionLine
set(PCUPROPULSIONLINE_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PCUPropulsionLineDiagnostics.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2/Generated/HAL-LinuxSim.cpp
)
add_executable(PCUPropulsionLine 
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Context.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/ControlSyncManager.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCULocalUnitIdentityReporter.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCUPropulsionLineAdjustmentsOwner.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCUPropulsionLineMeasurements.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCUPropulsionLineParameters.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCUPropulsionLineSynchronisation.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCUPropulsionLineUnitMonitor.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PCUThrottleBiasActuator.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PropulsionLineElectricalSystemController.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PropulsionLineErrorControllerData.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PropulsionLineFrameFilters.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PropulsionLineModelManager.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/PropulsionLineSourceManager.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2BatteryInputManager.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2PCUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2PCUPropulsionLine.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2PCUPropulsionLineFaultMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
#     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${PCUPROPULSIONLINE_GENERATED_SOURCES}
)
target_precompile_headers(PCUPropulsionLine PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(PCUPropulsionLine PRIVATE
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
    PropulsionControlCommon
    SystemModelBase
    XCTypes
)
avx3_codegen(PCUPropulsionLine
     OUTPUTS ${PCUPROPULSIONLINE_GENERATED_SOURCES}
     MAKEFILE GenerateCode-v2.mk
     )