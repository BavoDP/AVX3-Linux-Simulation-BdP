cmake_minimum_required(VERSION 3.16)
project(SDUAPI VERSION 1.0 LANGUAGES CXX)

include(${CMAKE_CURRENT_LIST_DIR}/../cmake/AVX3Common.cmake)

#app specific include directories
include_directories(
    ${AVX3_ROOT}/Content/SDUAPI/Source
)

#SDUAPI
add_executable(SDUAPI 
     ${AVX3_ROOT}/Content/SDUAPI/Source/APIModelManager.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/APISourceManager.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Context.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/IlluminationInputMonitor.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotFeedbackActuatorCurrent.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotFeedbackActuatorFrequency.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotFeedbackActuatorPWM.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotFeedbackActuatorVoltage.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotInputSensorAnalog.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotInputSensorBangBang.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotManager.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/AutopilotTransducerBuilder.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/InputOutputManager.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/SDUAPI.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/SDUAPIFaultMonitor.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/SDUAPIParameters.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/SDUapiPowerMonitor.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/FunctionTriggers.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/NetworkPools-Win32.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/NetworkStack.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/PeriodicTriggers.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/PGCommandTriggers.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/PGComplexRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/PGRequestTriggers.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/PGTriggers.cpp
     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/SDUAPIDiagnostics.cpp
     ${AVX3_ROOT}/Content/Common/Source/AppHeader.cpp
     ${AVX3_ROOT}/Content/Common/Source/ParameterManagerTemp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SoftwareVersionReporter.cpp

     ${AVX3_ROOT}/Linux/Main/main.cpp

     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ${AVX3_ROOT}/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ${AVX3_ROOT}/Content/SDUAPI/Source/Generated/HAL-Linux.cpp #edited - not generated
)
target_precompile_headers(SDUAPI PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
)
target_link_libraries(SDUAPI PRIVATE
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
#target_link_options(SDUAPI PRIVATE "-Wl,--unresolved-symbols=ignore-all")
