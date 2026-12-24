cmake_minimum_required(VERSION 3.16)
project(SDUDisplay VERSION 1.0 LANGUAGES CXX)

add_custom_target(SDUDisplay_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/SDUDisplay/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile"
)

include(${AVX3_ROOT}/BuildTools/cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/SDUDisplay/Source
)

#SDUDisplay
set(SDUDISPLAY_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/BaseMainAreaSTM.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/BaseSoftwareUpdateSTM.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/DisplayNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/LinuxFunctionTriggers.cpp #not generated -> needs to be
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/LinuxPeriodicTriggers.cpp #not generated -> needs to be
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/LinuxPGTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/SDUDisplayDiagnostics.cpp
    ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/HAL-LinuxSim.cpp
)
set_source_files_properties(${SDUDISPLAY_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_executable(SDUDisplay 
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Context.cpp
    # ${AVX3_ROOT}/Content/SDUDisplay/Source/DisplayButtonManager.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/DisplayExpiryWatcher.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/DisplayModelManager.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/DisplayNotificationData.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/DisplayNotificationManager.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/DisplaySourceManager.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/ElectricAndHybridButtonMonitor.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/HybridSettingsModel.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Logger.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/MainTask-Linux.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/NTUCANTerminationController.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/RemoteBackupButtonMonitor.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/RemoteElectionMonitor.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SDUcomPowerMonitor.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/LinuxSDUDisplay.cpp # Linux-(not really a stub)-stub
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SDUDisplayAdjustmentsBackup.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SDUDisplayFaultMonitor.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SDUDisplayInControlTracker.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SDUDisplayParameters.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/SDUDisplayStatusReporter.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SDUJetSetupController.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SoftwareCompatibilityChecker.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SoftwareUpdateProcedure.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SoftwareUpdateSTM.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/SplashScreenSelector.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/StopSystemProcedure.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SupportFunctionsLock.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SupportOperationsController.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SupportProcedure.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/SystemRecoveryProcedure.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/SystemUpgradeController.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/UnitReplacementDataBackupProcedure.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/UnitReplacementDescription.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/UnitReplacementProcedure.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/UnitReplacementStatusManager.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/WifiAccessPoint.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/Win32BacklightIndicator.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Win32SDUcomPowerMonitor.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/Win32SplashScreenSelector.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/Win32SystemUpgradeController.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Win32WifiAccessPoint.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/BaseMainAreaSTM.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/BaseSoftwareUpdateSTM.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/DisplayNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/LinuxFunctionTriggers.cpp #not generated -> needs to be
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/LinuxPeriodicTriggers.cpp #not generated -> needs to be
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/LinuxPGTriggers.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/SDUDisplayDiagnostics.cpp
     ${AVX3_ROOT}/Content/SDUDisplay/Source/GUI/DisplaySystemFaultTrackerConfiguration.cpp
     #${AVX3_ROOT}/Content/SDUDisplay/Source/GUI/SoftkeyArea/SoftkeyAreaManager.cpp
    #  ${AVX3_ROOT}/Content/SDUDisplay/Source/GUI/DiagnosticScreens/LocalDiagnosticsMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Content/Common/Source/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/SDUDisplay/Source/Generated/HAL-LinuxSim.cpp
)
target_precompile_headers(SDUDisplay PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(SDUDisplay PRIVATE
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
add_dependencies(SDUDisplay SDUDisplay_run_external_make)
