cmake_minimum_required(VERSION 3.16)
project(PCUPropulsionLine VERSION 1.0 LANGUAGES CXX)

add_custom_target(PropulsionControlCommon_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/PropulsionControlCommon/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

add_custom_target(PCUPropulsionLine_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/PCUPropulsionLine/GenerateCode-v2.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/PropulsionControlCommon/Interface
    ${AVX3_ROOT}/Content/PropulsionControlCommon/Interface/Generated
    ${AVX3_ROOT}/Content/PCUPropulsionLine/Source
    ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2
)

#PropulsionControlCommon
set(PROPULSIONCONTROLCOMMON_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseExternalHybridPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseFFSInterfaceSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseGearboxSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseMeasureEndStopsSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseMeasureIDeadbandSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseParallelHybridPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BasePropulsionLineModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseShaftBrakeSTM.cpp
)
set_source_files_properties(${PROPULSIONCONTROLCOMMON_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(PropulsionControlCommon STATIC
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/AuxiliaryElectricTransmission.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/AuxiliaryRelayManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/BatteryInputManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Clutch.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/DieselOnlyOutputController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/DPInterface.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ElectricOnlyOutputController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ElectricOnlyPowertrain.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ElectricOnlyTransmission.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/EmergencyDisengageMonitor.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/EmulatedGearbox.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/EngineStateManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ExternalHybridOutputController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ExternalHybridPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/FeedbackManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/FFSController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/FFSInterfaceSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/GearboxManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/GearboxMechanics.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/GearboxSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/HybridModeTransitions.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/HydraulicPowerManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/InterlockOverrideMonitor.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/InternalCombustionPowertrain.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/JetMechanics.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/JetModelManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/JetSetupMaster.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/JetSetupShaftEngagementManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/MeasureEndStopsSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/MeasureIDeadbandSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/MutuallyExclusiveGearboxOutputHardware.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/OutputController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/OutputMonitor.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/OutputMonitorManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ParallelHybridOutputController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ParallelHybridPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ParallelHybridPowertrain.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PowertrainOutput.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PropulsionControlParameters.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PropulsionLineCounters.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PropulsionLineIOExpander.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PropulsionLineSourceTracker.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PropulsionLineModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/PropulsionOutputController.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ShaftBrakeManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ShaftBrakeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/SystemPowerManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleActuator.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleActuatorAmplitude.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleActuatorBuilder.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleActuatorCurrent.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleActuatorPulse.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleActuatorVoltage.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleBiasActuator.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleBiasManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ThrottleManager.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/ZeroThrustElectricStop.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseExternalHybridPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseFFSInterfaceSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseGearboxSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseMeasureEndStopsSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseMeasureIDeadbandSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseParallelHybridPowerModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BasePropulsionLineModeSTM.cpp
     ${AVX3_ROOT}/Content/PropulsionControlCommon/Source/Generated/BaseShaftBrakeSTM.cpp
)
target_link_libraries(PropulsionControlCommon PRIVATE
    AVX3Protocol
    AVX3Types
    HJThrustModels
    HJTypes
    NMEA2000Protocol
    Common
)
add_dependencies(PropulsionControlCommon PropulsionControlCommon_run_external_make)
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
set_source_files_properties(${PCUPROPULSIONLINE_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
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
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PCUPropulsionLineDiagnostics.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
#     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/PCUPropulsionLine/Source/Implementations/V2/Generated/HAL-LinuxSim.cpp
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
add_dependencies(PCUPropulsionLine PCUPropulsionLine_run_external_make)