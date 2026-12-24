cmake_minimum_required(VERSION 3.16)
project(JCUControl VERSION 1.0 LANGUAGES CXX)

add_custom_target(JetControlCommon_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/JetControlCommon/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../JetControlCommon/
    COMMENT "Running code generation Makefile"
)

add_custom_target(JCUControl_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/JCUControl/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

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
set_source_files_properties(${JETCONTROLCOMMON_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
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
add_dependencies(JetControlCommon JetControlCommon_run_external_make)
#JCUControl
set(JCUCONTROL_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/JCUControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/HAL-LinuxSim.cpp
)
set_source_files_properties(${JCUCONTROL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(JCUControl 
     ${AVX3_ROOT}/Content/JCUControl/Source/Context.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUControl.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUControlAdjustmentsCache.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUControlFaultMonitor.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUControlMeasurements.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUControlParameters.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUJetOilMonitor.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JetControlModelManager.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JetControlSourceManager.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/JCUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/JCUControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/JCUControl/Source/Generated/HAL-LinuxSim.cpp
)
target_precompile_headers(JCUControl PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(JCUControl PRIVATE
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
add_dependencies(JCUControl JCUControl_run_external_make)
