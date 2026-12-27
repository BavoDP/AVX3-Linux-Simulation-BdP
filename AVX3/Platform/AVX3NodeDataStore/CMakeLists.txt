
include(${AVX3_ROOT}/BuildTools/cmake/AVX3CodeGen.cmake)

#AVX3NodeDataStore   
set(AVX3NODEDATASTORE_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/Generated/BaseNodeDataRetrievalSTM.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/Generated/BaseIndividualNodeDataRetrievalSTM.cpp
)
set_source_files_properties(${AVX3NODEDATASTORE_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(AVX3NodeDataStore STATIC
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/CumulativeRegistrationUpdateData.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/IndividualNodeDataRetrievalSTM.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/MemberMap.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/NodeDataManager.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/NodeDataRetrievalSTM.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/NodeDataStorage.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/NodeRecord.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/RegistrationData.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/Generated/BaseNodeDataRetrievalSTM.cpp
    ${AVX3_ROOT}/Platform/AVX3NodeDataStore/Source/Generated/BaseIndividualNodeDataRetrievalSTM.cpp
)
target_link_libraries(AVX3NodeDataStore PRIVATE
    AVX3Protocol
    AVX3Types
    HJTypes
    NMEA2000Protocol
)
avx3_codegen(AVX3NodeDataStore 
    MAKEFILE AVX3NodeDataStore-CodeGen.mk
    OUTPUTS ${AVX3NODEDATASTORE_GENERATED_SOURCES}
)

