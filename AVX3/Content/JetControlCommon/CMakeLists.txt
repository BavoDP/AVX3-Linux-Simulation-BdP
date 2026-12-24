cmake_minimum_required(VERSION 3.16)
project(JCUControl VERSION 1.0 LANGUAGES CXX)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/JetControlCommon/Interface
    ${AVX3_ROOT}/Content/JetControlCommon/Interface/Generated
    ${AVX3_ROOT}/Content/JCUControl/Source
)

#JetControlCommon
set(JETCONTROLCOMMON_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseCaptureEndStopSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseFindEndStopSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseFindMovementSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseGoToPositionSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseJetAxisSupervisorSTM.cpp
)
add_library(JetControlCommon STATIC
     ${AVX3_ROOT}/Content/JetControlCommon/Source/CaptureEndStopSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/FindEndStopSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/FindMovementSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/GoToPositionSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Interpolator.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetAxesManager.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetAxisController.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetAxisSupervisorSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetControlParameters.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetLocationLamp.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetOilMonitor.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetSetupSlave.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/JetShaftSpeedMonitor.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseCaptureEndStopSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseFindEndStopSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseFindMovementSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseGoToPositionSTM.cpp
     ${AVX3_ROOT}/Content/JetControlCommon/Source/Generated/BaseJetAxisSupervisorSTM.cpp
)
target_link_libraries(JetControlCommon PRIVATE
    AVX3Protocol
    AVX3Types
    HJTypes
    NMEA2000Protocol
    Common
)
avx3_codegen(JetControlCommon
    OUTPUTS ${JETCONTROLCOMMON_GENERATED_SOURCES}
)
