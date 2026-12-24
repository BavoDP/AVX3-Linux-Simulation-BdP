
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#HJTYpes
set(HJTYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/HJTypes/Source/Generated/Types.cpp
)
add_library(HJTypes STATIC
    ${AVX3_ROOT}/Platform/HJTypes/Source/Convert.cpp
    ${AVX3_ROOT}/Platform/HJTypes/Source/Utilities.cpp
    ${AVX3_ROOT}/Platform/HJTypes/Source/Generated/Types.cpp
)

avx3_codegen(HJTypes 
    MAKEFILE HJTypes-CodeGen.mk
    OUTPUTS ${HJTYPES_GENERATED_SOURCES}
)
