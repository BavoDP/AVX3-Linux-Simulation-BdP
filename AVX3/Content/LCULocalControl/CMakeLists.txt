cmake_minimum_required(VERSION 3.16)
project(LCULocalControl VERSION 1.0 LANGUAGES CXX)

add_custom_target(LCULocalControl_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/LCULocalControl/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/LCULocalControl/Source
)

#LCULocalControl
set(LCULOCALCONTROL_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LinuxFunctionTriggers.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LCULocalControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LocalNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LocalNotificationIDTextMap.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LinuxPeriodicTriggers.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/HAL-LinuxSim.cpp 
)
set_source_files_properties(${LCULOCALCONTROL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(LCULocalControl 
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Context.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCUJetSetupController.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LinuxLCULocalControl.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlAdjustmentsBackup.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlButtonMonitor.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LinuxLCULocalControlFaultMonitor.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlIndicatorMap.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlInputMap.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlModelManager.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlParameters.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCULocalControlSourceManager.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LCUmainPowerMonitor.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LinuxLocalAvailabilityManager.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LocalDemandController.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LocalGearboxLamp.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LocalJetAxesLamp.cpp
     #${AVX3_ROOT}/Content/LCULocalControl/Source/LocalDisplayManager.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LocalNotificationController.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LocalNotificationControllerData.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LocalPropulsionLineLamp.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/LinuxLocalNotificationManager.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LinuxFunctionTriggers.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LCULocalControlDiagnostics.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LocalNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LocalNotificationIDTextMap.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/LinuxPeriodicTriggers.cpp #Linux version without GUI
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/GUI/LocalSystemFaultTrackerConfiguration.cpp
     ${AVX3_ROOT}/Content/LCULocalControl/Source/GUI/DiagnosticScreens/LocalDiagnosticsMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/LCULocalControl/Source/Generated/HAL-LinuxSim.cpp 
)
target_precompile_headers(LCULocalControl PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(LCULocalControl PRIVATE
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
    NMEA0183Protocol
    NMEA0183Types
    NMEA2000Comms
    NMEA2000Protocol
    NMEA2000Types
    SystemModelBase
    XCTypes
)
add_dependencies(LCULocalControl LCULocalControl_run_external_make)