
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#AVX3Types
set(AVX3TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Generated/Types.cpp
)
add_library(AVX3Types STATIC
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Convert.cpp
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Utilities.cpp
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Generated/Types.cpp
)
target_link_libraries(AVX3Types PRIVATE
    HJTypes
)
avx3_codegen(AVX3Types 
    MAKEFILE AVX3Types-CodeGen.mk
    OUTPUTS ${AVX3TYPES_GENERATED_SOURCES}
)
