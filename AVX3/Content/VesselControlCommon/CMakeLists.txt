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

#VesselControlCommon
set(VESSELCONTROLCOMMON_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/BaseControlModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/BaseParallelHybridVesselPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/ElectricalSystemErrorDecoder.cpp
     ${AVX3_ROOT}/Content/VesselControlCommon/Source/Generated/ElectricalSystemNotificationDatabase.cpp
)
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
     ${VESSELCONTROLCOMMON_GENERATED_SOURCES}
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
avx3_codegen(VesselControlCommon
    OUTPUTS ${VESSELCONTROLCOMMON_GENERATED_SOURCES}
)