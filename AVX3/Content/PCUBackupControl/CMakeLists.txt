cmake_minimum_required(VERSION 3.16)
project(PCUBackupControl VERSION 1.0 LANGUAGES CXX)

add_custom_target(PCUBackupControl_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/PCUBackupControl/GenerateCode-v2.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/PCUBackupControl/Source
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Implementations/V2
)

#PCUBackupControl
set(PCUBACKUPCONTROL_GENERATED_SOURCES
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/BaseBackupAvailabilitySTM.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/FunctionTriggers.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/NetworkPools-Win32.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/NetworkStack.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PCUBackupControlDiagnostics.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PeriodicTriggers.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGCommandTriggers.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGComplexRequestTriggers.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGRequestTriggers.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGTriggers.cpp
    ${AVX3_ROOT}/Content/PCUBackupControl/Source/Implementations/V2/Generated/HAL-LinuxSim.cpp
)
set_source_files_properties(${PCUBACKUPCONTROL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(PCUBackupControl 
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupAvailabilityManager.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupAvailabilitySTM.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupDemandController.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupErrorControllerData.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupIndex.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupIndicationController.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupModelManager.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupNotificationController.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupNotificationControllerData.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/BackupSourceManager.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Context.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/FrameTunnelManager.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/PCUBackupControlParameters.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/PCUBackupControlUnitMonitor.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Implementations/V2PCUbackupPowerMonitor.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Implementations/V2PCUBackupControl.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Implementations/V2PCUBackupControlFaultMonitor.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/BaseBackupAvailabilitySTM.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PCUBackupControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ButtonReceiver.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/PCUBackupControl/Source/Implementations/V2/Generated/HAL-LinuxSim.cpp
)
target_precompile_headers(PCUBackupControl PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(PCUBackupControl PRIVATE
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
add_dependencies(PCUBackupControl PCRUBackupControl_run_external_make)