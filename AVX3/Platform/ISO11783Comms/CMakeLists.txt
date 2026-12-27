
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#ISO11783Comms
set(ISO11783COMMS_GENERATED_SOURCES
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseAddressClaimSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeOriginatorSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeReceiverSTM.cpp
)
add_library(ISO11783Comms STATIC
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/AddressClaimSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/ConnectedModeOriginatorSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/ConnectedModeReceiverSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/FrameMaker.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/PDU.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/PDUBuffer.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/PDUForge.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/PDUMaker.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseAddressClaimSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeOriginatorSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeReceiverSTM.cpp
)
target_link_libraries(ISO11783Comms PRIVATE
    ISO11783Protocol
    ISO11783Types
)
avx3_codegen(ISO11783Comms 
    MAKEFILE StateMachine.mk #TODO verify this is the one
    OUTPUTS ${ISO11783COMMS_GENERATED_SOURCES}
)

