# Common settings for the AVX3 Linux simulators. Include after project() in each app.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_BUILD_TYPE)
set(CMAKE_CXX_STANDARD_REQUIRED OFF)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

#global properties
add_compile_definitions(
    TOOLCHAIN_LINUX_GCC
    ARCHITECTURE_X86
    ARCHITECTURE_BYTE_ORDER=BYTE_ORDER_LITTLE_ENDIAN
)
add_compile_options(-w -g
    
)
add_compile_options(-m32) #building in 32bit vs 64 bit as apparently the identity table is 32 bit, this requires sudo apt install gcc-multilib g++-multilib, libunwind:i386
add_link_options(-m32)

#global include directories (shared libraries)
include_directories(
    ${AVX3_ROOT}/Content/Common/Interface
    ${AVX3_ROOT}/Content/Common/Source
    ${AVX3_ROOT}/Platform/AVX3Calibration/Interface
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Interface
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Interface
    ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Interface
    ${AVX3_ROOT}/Platform/AVX3Population/Interface
    ${AVX3_ROOT}/Platform/AVX3Protocol/Interface
    ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Interface
    ${AVX3_ROOT}/Platform/AVX3SystemModel/Interface
    ${AVX3_ROOT}/Platform/AVX3SystemTracking/Interface
    ${AVX3_ROOT}/Platform/AVX3Types/Interface
    ${AVX3_ROOT}/Platform/BaseProtocol/Interface
    ${AVX3_ROOT}/Platform/HamRTime/Interface
    ${AVX3_ROOT}/Platform/HemisphereGNSSProtocol/Interface
    ${AVX3_ROOT}/Platform/HJConsoleApp/Interface
    ${AVX3_ROOT}/Platform/HJDataLinkComms/Interface
    ${AVX3_ROOT}/Platform/HJDataUtilities/Interface
    ${AVX3_ROOT}/Platform/HJFileSystem/Source
    ${AVX3_ROOT}/Platform/HJFileSystem/Interface
    ${AVX3_ROOT}/Platform/HJIdentity/Interface
    ${AVX3_ROOT}/Platform/HJIPC/HamJet.IPC.Directory/Interface
    ${AVX3_ROOT}/Platform/HJHAL/Interface
    ${AVX3_ROOT}/Platform/HJMemoryStructures/Interface
    ${AVX3_ROOT}/Platform/HJNetworkComms/Interface
    ${AVX3_ROOT}/Platform/HJProtocol/Interface
    ${AVX3_ROOT}/Platform/HJThrustModels/Interface
    ${AVX3_ROOT}/Platform/HJTypes/Interface
    ${AVX3_ROOT}/Platform/IPCProtocol/Interface
    ${AVX3_ROOT}/Platform/IPCTypes/Interface
    ${AVX3_ROOT}/Platform/ISO11783Comms/Interface
    ${AVX3_ROOT}/Platform/ISO11783Protocol/Interface
    ${AVX3_ROOT}/Platform/ISO11783Types/Interface
    ${AVX3_ROOT}/Platform/NMEA0183Protocol/Interface
    ${AVX3_ROOT}/Platform/NMEA0183Types/Interface
    ${AVX3_ROOT}/Platform/NMEA2000Comms/Interface
    ${AVX3_ROOT}/Platform/NMEA2000Protocol/Interface
    ${AVX3_ROOT}/Platform/NMEA2000Types/Interface
    ${AVX3_ROOT}/Content/JetControlCommon/Interface
    ${AVX3_ROOT}/Content/PropulsionControlCommon/Interface
    ${AVX3_ROOT}/Content/VesselControlCommon/Interface
    ${AVX3_ROOT}/Platform/SystemModelBase/Interface
    ${AVX3_ROOT}/Platform/XCTypes/Interface
    ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Threading
    ${AVX3_ROOT}/Platform/CwMtxStaticallyDimensioned
    ${AVX3_ROOT}/Platform/CorvusESSTypes/Interface
    ${AVX3_ROOT}/Platform/DanfossECSTypes/Interface
)

# Shared libraries are defined once, even when several apps are built from one top-level project.
if(NOT TARGET HamRTime)
    add_subdirectory(${AVX3_ROOT}/Platform ${AVX3_ROOT}/Output/Linux/Platform)
endif()
if(NOT TARGET Common)
    add_subdirectory(${AVX3_ROOT}/Content/Common ${AVX3_ROOT}/Output/Linux/Common)
endif()
