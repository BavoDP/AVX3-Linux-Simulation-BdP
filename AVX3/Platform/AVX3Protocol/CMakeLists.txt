
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#AVX3Protocol
set(AVX3PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3Protocol/Source/Generated/Protocol.cpp
)
add_library(AVX3Protocol STATIC
    ${AVX3_ROOT}/Platform/AVX3Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(AVX3Protocol PRIVATE
    HJTypes
    AVX3Types
    NMEA0183Types
    XCTypes
)
avx3_codegen(AVX3Protocol 
    MAKEFILE AVX3Protocol-CodeGen.mk
    OUTPUTS ${AVX3PROTOCOL_GENERATED_SOURCES}
)
