
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#ISO11783Types
set(ISO11783TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/ISO11783Types/Source/Generated/Types.cpp
)
add_library(ISO11783Types STATIC
    ${AVX3_ROOT}/Platform/ISO11783Types/Source/Generated/Types.cpp
)
avx3_codegen(ISO11783Types 
    MAKEFILE ISO11783Types-CodeGen.mk
    OUTPUTS ${ISO11783TYPES_GENERATED_SOURCES}
)
)
