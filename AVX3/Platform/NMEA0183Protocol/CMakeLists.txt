
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#NMEA0183Protocol
set(NMEA0183PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA0183Protocol/Source/Generated/Protocol.cpp
)
add_library(NMEA0183Protocol STATIC
    ${AVX3_ROOT}/Platform/NMEA0183Protocol/Source/Convert.cpp
    ${AVX3_ROOT}/Platform/NMEA0183Protocol/Source/Sentence.cpp
    ${AVX3_ROOT}/Platform/NMEA0183Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(NMEA0183Protocol PRIVATE
    BaseProtocol
    HJTypes
    NMEA0183Types
)
avx3_codegen(NMEA0183Protocol 
    MAKEFILE NMEA0183Protocol-CodeGen.mk
    OUTPUTS ${NMEA0183PROTOCOL_GENERATED_SOURCES}
)

