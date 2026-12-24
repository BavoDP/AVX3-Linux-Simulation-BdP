
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#XCTypes
set(XCTYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/XCTypes/Source/Generated/Types.cpp
)
add_library(XCTypes STATIC
    ${AVX3_ROOT}/Platform/XCTypes/Source/Utilities.cpp
    ${AVX3_ROOT}/Platform/XCTypes/Source/Generated/Types.cpp
)
avx3_codegen(XCTypes 
    MAKEFILE XCTypes-CodeGen.mk
    OUTPUTS ${XCTYPES_GENERATED_SOURCES}
)
