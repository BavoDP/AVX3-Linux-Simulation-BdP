
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#NMEA2000Protocol
set(NMEA2000PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA2000Protocol/Source/Generated/Protocol.cpp
)
add_library(NMEA2000Protocol STATIC
    ${AVX3_ROOT}/Platform/NMEA2000Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(NMEA2000Protocol PRIVATE
    NMEA2000Types
    HJDataUtilities
)
avx3_codegen(NMEA2000Protocol 
    MAKEFILE NMEA2000Protocol-CodeGen.mk
    OUTPUTS ${NMEA2000PROTOCOL_GENERATED_SOURCES}
)

