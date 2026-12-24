
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#HJProtocol
set(HJPROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/HJProtocol/Source/Generated/Protocol.cpp
)
add_library(HJProtocol STATIC
    ${AVX3_ROOT}/Platform/HJProtocol/Source/Generated/Protocol.cpp
)
target_link_libraries(HJProtocol PRIVATE
    HJTypes
)
avx3_codegen(HJProtocol 
    MAKEFILE HJProtocol-CodeGen.mk
    OUTPUTS ${HJPROTOCOL_GENERATED_SOURCES}
)
