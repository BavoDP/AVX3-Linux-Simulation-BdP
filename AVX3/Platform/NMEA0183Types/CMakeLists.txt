
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#NMEA0183Types
set(NMEA0183TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA0183Types/Source/Generated/Types.cpp
)
add_library(NMEA0183Types STATIC
    ${AVX3_ROOT}/Platform/NMEA0183Types/Source/Generated/Types.cpp
)
avx3_codegen(NMEA0183Types 
    MAKEFILE NMEA0183Types-CodeGen.mk
    OUTPUTS ${NMEA0183TYPES_GENERATED_SOURCES}
)
