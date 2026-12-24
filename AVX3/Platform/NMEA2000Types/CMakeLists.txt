
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#NMEA2000Types
set(NMEA2000TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA2000Types/Source/Generated/Types.cpp
)
add_library(NMEA2000Types STATIC
    ${AVX3_ROOT}/Platform/NMEA2000Types/Source/Generated/Types.cpp
)
avx3_codegen(NMEA2000Types 
    MAKEFILE NMEA2000Types-CodeGen.mk
    OUTPUTS ${NMEA2000TYPES_GENERATED_SOURCES}
)
