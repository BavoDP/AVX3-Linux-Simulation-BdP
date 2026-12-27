
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#AVX3MemoryStructures   
set(AVX3MEMORYSTRUCTURES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32ACUacEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32ACUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32BIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32CCUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32CIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32EIUethEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32EIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32GPIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32HRIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32JCUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32LCUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32MBUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32NTUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUbackupEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUbackupV2EnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUmainV2EnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32SDUapiEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32SDUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32VCUgateEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32VCUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32XIUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32XIUxiEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32xJUmainEnvironmentHardwareTable.cpp
)
add_library(AVX3MemoryStructures STATIC
     ${AVX3MEMORYSTRUCTURES_GENERATED_SOURCES}
)
target_link_libraries(AVX3MemoryStructures PRIVATE
    HJDataUtilities
    HJMemoryStructures
    HJTypes
)
avx3_codegen(AVX3MemoryStructures 
    MAKEFILE GenerateCode.mk
    OUTPUTS ${AVX3MEMORYSTRUCTURES_GENERATED_SOURCES}
)

