
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#DanfossECSTypes
set(DANFOSS_ECS_TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/DanfossECSTypes/Source/Generated/Types.cpp
)
add_library(DanfossECSTypes STATIC
     ${AVX3_ROOT}/Platform/DanfossECSTypes/Source/Convert.cpp
     ${AVX3_ROOT}/Platform/DanfossECSTypes/Source/Generated/Types.cpp
)
target_link_libraries(DanfossECSTypes PRIVATE
    HJTypes
)
avx3_codegen(DanfossECSTypes 
    MAKEFILE DanfossECSTypes-CodeGen.mk
    OUTPUTS ${DANFOSS_ECS_TYPES_GENERATED_SOURCES}
)
