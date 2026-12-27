
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#IPCProtocol
set(IPCPROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/IPCProtocol/Source/Generated/Protocol.cpp
)
add_library(IPCProtocol STATIC
    ${AVX3_ROOT}/Platform/IPCProtocol/Source/Generated/Protocol.cpp
)
target_link_libraries(IPCProtocol PRIVATE
    HJTypes
    BaseProtocol
)
avx3_codegen(IPCProtocol 
    MAKEFILE IPCProtocol-CodeGen.mk
    OUTPUTS ${IPCPROTOCOL_GENERATED_SOURCES}
)

