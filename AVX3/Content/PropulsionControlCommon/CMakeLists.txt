cmake_minimum_required(VERSION 3.16)
project(PCUPropulsionLine VERSION 1.0 LANGUAGES CXX)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/PropulsionControlCommon/Interface
    ${AVX3_ROOT}/Content/PropulsionControlCommon/Interface/Generated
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
     ${PROPULSIONCONTROLCOMMON_GENERATED_SOURCES}
)
target_link_libraries(PropulsionControlCommon PRIVATE
    AVX3Protocol
    AVX3Types
    HJThrustModels
    HJTypes
    NMEA2000Protocol
    Common
)
avx3_codegen(PropulsionControlCommon 
    OUTPUTS ${PROPULSIONCONTROLCOMMON_GENERATED_SOURCES}
)