
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#ISO11783Protocol
set(ISO11783PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/ISO11783Protocol/Source/Generated/Protocol.cpp
)
add_library(ISO11783Protocol STATIC
    ${AVX3_ROOT}/Platform/ISO11783Protocol/Source/Generated/Protocol.cpp
)
avx3_codegen(ISO11783Protocol 
    MAKEFILE ISO11783Protocol-CodeGen.mk
    OUTPUTS ${ISO11783PROTOCOL_GENERATED_SOURCES}
)

