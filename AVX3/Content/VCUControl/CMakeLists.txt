cmake_minimum_required(VERSION 3.16)
project(VCUControl VERSION 1.0 LANGUAGES CXX)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface/Generated
    ${AVX3_ROOT}/Content/VCUControl/Source
)

#VesselControlCommon
add_library(VesselControlCommon STATIC
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/AdvancedControlProcessor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/AutopilotController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ControlModeManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ControlModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ControlSetProcessorData.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ControlSyncManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ElectricalSystemNotificationGenerator.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ElectricalSystemOperationController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/FiFiDemandController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/FireFightingIndex.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/GearboxSTMManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/IlluminationController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ParallelHybridVesselPowerManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ParallelHybridVesselPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteActionMonitor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteAvailabilityManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteBackupController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteDemandController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteElectricalSystemController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteErrorControllerData.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteFeedbackManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteNotificationController.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteNotificationControllerData.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteNotificationDelayTimers.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/RemoteSourceTracker.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/SeriesHybridVesselPowerManager.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/SeriesHybridVesselPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/StandardControlSetProcessor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/SystemUnitMonitor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/TargetedControlSetProcessor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/ThreeAxisControlSetProcessor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Transfer.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/UnitReplacementMonitor.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/VesselPowerDirector.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/VesselStatusReporter.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/BaseControlModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/BaseParallelHybridVesselPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/ElectricalSystemErrorDecoder.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/ElectricalSystemNotificationDatabase.cpp
)
target_link_libraries(VesselControlCommon PRIVATE
    AVX3Protocol
    AVX3Types
    Common
    HJProtocol
    HJTypes
    ISO11783Protocol
    ISO11783Types
    NMEA2000Protocol
    NMEA2000Types
)
#VCUControl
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
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/VCUControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
#     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/VCUControl/Source/Generated/HAL-Linux.cpp #edited - not generated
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
#target_link_options(VCUControl PRIVATE "-Wl,--unresolved-symbols=ignore-all")
