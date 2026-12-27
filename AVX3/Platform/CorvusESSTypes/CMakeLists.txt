
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#CorvusESSTypes
set(CORVUSESSTYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/CorvusESSTypes/Source/Generated/Types.cpp
)
add_library(CorvusESSTypes STATIC
     ${AVX3_ROOT}/Platform/CorvusESSTypes/Source/Convert.cpp
     ${AVX3_ROOT}/Platform/CorvusESSTypes/Source/Generated/Types.cpp
)
avx3_codegen(CorvusESSTypes 
    MAKEFILE CorvusESSTypes-CodeGen.mk
    OUTPUTS ${CORVUSESSTYPES_GENERATED_SOURCES}
)
