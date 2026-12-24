# Libraries shared by the AVX3 Linux simulators. Added through cmake/AVX3Common.cmake.

# file generation
find_program(MAKE_EXE NAMES gmake make)

add_custom_target(HJTypes_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/HJTypes/HJTypes-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for HJTypes"
)

add_custom_target(AVX3Types_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/AVX3Types/AVX3Types-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for AVX3Types"
)

add_custom_target(NMEA0183Types_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/NMEA0183Types/NMEA0183Types-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for NMEA0183Types"
)

add_custom_target(XCTypes_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/XCTypes/XCTypes-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for XCTypes"
)

add_custom_target(AVX3Protocol_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/AVX3Protocol/AVX3Protocol-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for AVX3Protocol"
)

add_custom_target(IPCProtocol_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/IPCProtocol/IPCProtocol-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for IPCProtocol"
)

add_custom_target(HJProtocol_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/HJProtocol/HJProtocol-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for HJProtocol"
)

add_custom_target(ISO11783Types_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/ISO11783Types/ISO11783Types-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for ISO11783Types"
)

add_custom_target(ISO11783Protocol_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/ISO11783Protocol/ISO11783Protocol-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for ISO11783Protocol"
)

add_custom_target(NMEA0183Protocol_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/NMEA0183Protocol/NMEA0183Protocol-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for NMEA0183Protocol"
)

add_custom_target(NMEA2000Types_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/NMEA2000Types/NMEA2000Types-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for NMEA2000Types"
)

add_custom_target(NMEA2000Protocol_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/NMEA2000Protocol/NMEA2000Protocol-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for NMEA2000Protocol"
)

add_custom_target(AVX3MemoryStructures_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/AVX3MemoryStructures/AVX3MemoryStructures-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for AVX3MemoryStructures"
)

add_custom_target(AVX3NodeDataStore_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/AVX3NodeDataStore/AVX3NodeDataStore-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for AVX3NodeDataStore"
)

add_custom_target(CorvusESSTypes_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/CorvusESSTypes/CorvusESSTypes-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for CorvusESSTypes"
)

add_custom_target(DanfossECSTypes_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/DanfossECSTypes/DanfossECSTypes-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for DanfossECSTypes"
)

add_custom_target(AVX3NodeRecords_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for AVX3NodeRecords"
)

add_custom_target(ISO11783Comms_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Platform/ISO11783Comms/ISO11783Comms-CodeGen.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for ISO11783Comms"
)



#Libraries

#HamRTime
add_library(HamRTime STATIC
     ${AVX3_ROOT}/Platform/HamRTime/Source/ErrorNo.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/PCH.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Blocking/EventGroup.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/BitArray.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/Blob.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/Buffer.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/LinkedList.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/List.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/Queue.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/SinglyLinkedList.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Collections/TwoDimensionalBitset.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Diagnostics/Debug.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Diagnostics/IntervalDiagnostic.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Diagnostics/LevelDiagnostic.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Diagnostics/StackChecker.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Diagnostics/Trace.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Extensions/Blocking/LinuxReactor.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Extensions/Comms/LinuxClientPipe.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Extensions/Comms/LinuxPipe.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Extensions/Comms/LinuxServerPipe.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Extensions/Comms/LinuxUDPEndPoint.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/LinuxOSAL.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/LinuxProcessRunner.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Blocking/LinuxEventGroup.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Diagnostics/LinuxTrace.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Diagnostics/LinuxDebugger.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Memory/LinuxSystemHeap.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Threading/LinuxIdleThread.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Threading/LinuxThread.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Threading/LinuxMutex.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Timing/LinuxSystemTick.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Implementations/Utilities/LinuxStringHelper.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Math/Arithmetic.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Math/Geometry.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Math/Integrator.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Math/Quaternion.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Math/Random.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Memory/SystemHeap.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Memory/Heap.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Monitor/ConcurrentTrap.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Physics/Physics.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/DateTime.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/DeferredActionTimer.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/ExpiryTimer.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/Hibernator.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/SoftwareTick.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/Stopwatch.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/SynchronisingTimer.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/TimeConverters.cpp 
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/Timer.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Timing/TimerManager.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/BitConverter.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/BootInstructionHelper.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/CRC32.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/CRC32STM.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/FirstOrderFilter.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/IntelHexDecoder.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/Jenkins96.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/LeakyBucket.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/MeanFilter.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/MovingAverageFilter.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/MovingMedianFilter.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/PID.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/StringHelper.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/WPA2Passkey.cpp
     ${AVX3_ROOT}/Platform/HamRTime/Source/Utilities/WrapFilter.cpp 
)
target_precompile_headers(HamRTime PRIVATE 
     ${AVX3_ROOT}/Platform/HamRTime/Source/PCH.h
)
#HJTYpes
set(HJTYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/HJTypes/Source/Generated/Types.cpp
)
set_source_files_properties(${HJTYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(HJTypes STATIC
    ${AVX3_ROOT}/Platform/HJTypes/Source/Convert.cpp
    ${AVX3_ROOT}/Platform/HJTypes/Source/Utilities.cpp
    ${AVX3_ROOT}/Platform/HJTypes/Source/Generated/Types.cpp
)
add_dependencies(HJTypes HJTypes_run_external_make)
#HJDataUtilities
add_library(HJDataUtilities STATIC
     ${AVX3_ROOT}/Platform/HJDataUtilities/Source/Packer.cpp
     ${AVX3_ROOT}/Platform/HJDataUtilities/Source/Unpacker.cpp
)
#HJThrustModels
add_library(HJThrustModels STATIC
    ${AVX3_ROOT}/Platform/HJThrustModels/Source/JetModel.cpp
    ${AVX3_ROOT}/Platform/HJThrustModels/Source/Matrices.cpp
    ${AVX3_ROOT}/Platform/HJThrustModels/Source/VesselModel.cpp
)
target_link_libraries(HJThrustModels PRIVATE
    HJTypes
)
#AVX3Types
set(AVX3TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Generated/Types.cpp
)
set_source_files_properties(${AVX3TYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(AVX3Types STATIC
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Convert.cpp
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Utilities.cpp
    ${AVX3_ROOT}/Platform/AVX3Types/Source/Generated/Types.cpp
)
target_link_libraries(AVX3Types PRIVATE
    HJTypes
)
add_dependencies(AVX3Types AVX3Types_run_external_make)
#NMEA0183Types
set(NMEA0183TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA0183Types/Source/Generated/Types.cpp
)
set_source_files_properties(${NMEA0183TYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
set(NMEA0183TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA0183Types/Source/Generated/Types.cpp
)
add_library(NMEA0183Types STATIC
    ${AVX3_ROOT}/Platform/NMEA0183Types/Source/Generated/Types.cpp
)
add_dependencies(NMEA0183Types NMEA0183Types_run_external_make)
#XCTypes
set(XCTYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/XCTypes/Source/Generated/Types.cpp
)
set_source_files_properties(${XCTYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(XCTypes STATIC
    ${AVX3_ROOT}/Platform/XCTypes/Source/Utilities.cpp
    ${AVX3_ROOT}/Platform/XCTypes/Source/Generated/Types.cpp
)
add_dependencies(XCTypes XCTypes_run_external_make)
#BaseProtocol
add_library(BaseProtocol STATIC
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/EncodedFields.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/HemisphereGNSSCodec.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/HemisphereGNSSFrame.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/NIL.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/NILChecksum.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/NILEncoderDecoder.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/NMEA0183Codec.cpp
    ${AVX3_ROOT}/Platform/BaseProtocol/Source/NMEA0183Frame.cpp
)
#AVX3Protocol
set(AVX3PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3Protocol/Source/Generated/Protocol.cpp
)
set_source_files_properties(${AVX3PROTOCOL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(AVX3Protocol STATIC
    ${AVX3_ROOT}/Platform/AVX3Protocol/Source/Generated/Protocol.cpp
)
add_dependencies(AVX3Protocol AVX3Protocol_run_external_make)
target_link_libraries(AVX3Protocol PRIVATE
    HJTypes
    AVX3Types
    NMEA0183Types
    XCTypes
)
#IPCProtocol
set(IPC_PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/IPCProtocol/Source/Generated/Protocol.cpp
)
set_source_files_properties(${IPC_PROTOCOL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE )
add_library(IPCProtocol STATIC
    ${AVX3_ROOT}/Platform/IPCProtocol/Source/Generated/Protocol.cpp
)
target_link_libraries(IPCProtocol PRIVATE
    HJTypes
    BaseProtocol
)
add_dependencies(IPCProtocol IPCProtocol_run_external_make)
#HJProtocol
set(HJPROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/HJProtocol/Source/Generated/Protocol.cpp
)
set_source_files_properties(${HJPROTOCOL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(HJProtocol STATIC
    ${AVX3_ROOT}/Platform/HJProtocol/Source/Generated/Protocol.cpp
)
target_link_libraries(HJProtocol PRIVATE
    HJTypes
)
add_dependencies(HJProtocol HJProtocol_run_external_make)
#ISO11783Types
set(ISO11783TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/ISO11783Types/Source/Generated/Types.cpp
)
set_source_files_properties(${ISO11783TYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(ISO11783Types STATIC
    ${ISO11783TYPES_GENERATED_SOURCES}
)
add_dependencies(ISO11783Types ISO11783Types_run_external_make)
#ISO11783Protocol
set(ISO11783PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/ISO11783Protocol/Source/Generated/Protocol.cpp
)
set_source_files_properties(${ISO11783PROTOCOL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(ISO11783Protocol STATIC
    ${ISO11783PROTOCOL_GENERATED_SOURCES}
)
target_link_libraries(ISO11783Protocol PRIVATE
    ISO11783Types
)
add_dependencies(ISO11783Protocol ISO11783Protocol_run_external_make)
#NMEA0183Protocol
set(NMEA0183PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA0183Protocol/Source/Generated/Protocol.cpp
)
set_source_files_properties(${NMEA0183PROTOCOL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(NMEA0183Protocol STATIC
    ${NMEA0183PROTOCOL_GENERATED_SOURCES}
)
target_link_libraries(NMEA0183Protocol PRIVATE
    HJTypes
    NMEA0183Types
)
add_dependencies(NMEA0183Protocol NMEA0183Protocol_run_external_make)
#NMEA2000Types
set(NMEA2000TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA2000Types/Source/Generated/Types.cpp
)
set_source_files_properties(${NMEA2000TYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(NMEA2000Types STATIC
    ${NMEA2000TYPES_GENERATED_SOURCES}
)
add_dependencies(NMEA2000Types NMEA2000Types_run_external_make)
#NMEA2000Protocol
set(NMEA2000PROTOCOL_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/NMEA2000Protocol/Source/Generated/Protocol.cpp
)
set_source_files_properties(${NMEA2000PROTOCOL_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(NMEA2000Protocol STATIC
    ${NMEA2000PROTOCOL_GENERATED_SOURCES}
)
target_link_libraries(NMEA2000Protocol PRIVATE
    NMEA2000Types
    HJDataUtilities
)
add_dependencies(NMEA2000Protocol NMEA2000Protocol_run_external_make)
#NMEA2000Comms
add_library(NMEA2000Comms STATIC
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/Commander.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/FastPacket.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/FrameMaker.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/GroupFunction.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/GroupFunctionManager.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/PDUForge.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/PDUMaker.cpp
     ${AVX3_ROOT}/Platform/NMEA2000Comms/Source/Requestor.cpp
)
target_link_libraries(NMEA2000Comms PRIVATE
    ISO11783Protocol
    ISO11783Types
    NMEA2000Protocol
    NMEA2000Types
)
#AVX3SystemModel
add_library(AVX3SystemModel STATIC
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/ElectricalSystemLookup.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/PCH.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/SystemModel.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/AdvancedController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/AssociatedAlarmAckOrSilenceHMI.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Autopilot.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/AutopilotController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/DisplayController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/ElectricalSystemController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/ElectricalSystemErrorController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/NotificationIndicator.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/RemoteController.cpp #this causes multiple definitions
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/RemoteDemandController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/RemoteErrorController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/RemoteNetworkExtender.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/RemoteNotificationController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/VesselIOExpander.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/Area.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/BackupControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/ControlStation.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/DualInput.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/EngineerHMI.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/EngineeringStation.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/FireFightingControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/NavigationControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/OperatingPosition.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/OperatorHMI.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/RemoteControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/SharedGearboxInput.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/StandardControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/TargetedControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/ThreeAxisControlSet.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Area/UserHMI.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Checks/FireFightingControlSetCheck.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Checks/OperatorHMICheck.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Checks/PropulsionLineCheck.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Checks/RemoteControlSetCheck.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/ElectricalSystem.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/ElectricalSystemInterface.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/EnergyStorageSystem.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/SupportInterface.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/BackupDemandController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/DirectPropulsionController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/ElectricMachineInterface/ElectricMachineInterface.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/Engine.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/ExternalHybridControlInterface.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/FFSController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/Gearbox.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/IOExpander.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/JetReverse.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/JetSteering.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/LocalDemandController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/PropulsionErrorController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/PropulsionLine.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/PropulsionOutputController.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Source/AutoSource.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Source/ListSourceItems.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Layout/Source/UpdatableSource.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Nodes/Node.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/AdvancedControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/BackupInputUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/CombinedControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/DirectPropulsionInterfaceUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/DualLeverUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/ElectricalSystemInterfaceUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/ExternalControlInterfaceUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/ExternalInterfaceUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/FireFightingControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/HelmJoystickUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/HelmTillerUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/HelmWheelUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/JetControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/LocalControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/ManoeuvringJoystickUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/MouseBoatUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/NetworkTeeUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/PropulsionControlExpansionUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/PropulsionControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/StationDisplayUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/SteeringJoystickUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/SupportToolUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/VesselControlUnit.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/Physical/Units/VoyageDataRecorderInterfaceUnit.cpp
)
target_precompile_headers(AVX3SystemModel PRIVATE 
     ${AVX3_ROOT}/Platform/AVX3SystemModel/Source/PCH.h
)
target_link_libraries(AVX3SystemModel PRIVATE
    AVX3Protocol
    AVX3Types
    HamRTime
    HJProtocol
    HJTypes
    ISO11783Protocol
    ISO11783Types
    SystemModelBase
)
#AVX3SystemTracking
add_library(AVX3SystemTracking STATIC
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/AddressBook.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/BackupFaultCache.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/CombinedPropulsionLineFaultCache.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/GroupMemberNodeTracker.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/NodeTracker.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/PropulsionLineFaultCache.cpp
     ${AVX3_ROOT}/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/RemoteFaultCache.cpp
)
target_link_libraries(AVX3SystemTracking PRIVATE
    AVX3Protocol
    AVX3SystemModel
    AVX3Types
    HamRTime
    ISO11783Protocol
    SystemModelBase
)
#HJIdentity
add_library(HJIdentity STATIC
     ${AVX3_ROOT}/Platform/HJIdentity/Source/NodeIdentity.cpp
     ${AVX3_ROOT}/Platform/HJIdentity/Source/Revision.cpp
     ${AVX3_ROOT}/Platform/HJIdentity/Source/Version.cpp
     ${AVX3_ROOT}/Platform/HJIdentity/Source/Implementations/LinuxSimNodeIdentity.cpp
)
target_link_libraries(HJIdentity PRIVATE
    HJTypes
)
#HJMemoryStructures
add_library(HJMemoryStructures STATIC
    ${AVX3_ROOT}/Platform/HJMemoryStructures/Source/EnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/HJMemoryStructures/Source/Implementations/Win32EnvironmentHardwareTable.cpp
)
target_link_libraries(HJMemoryStructures PRIVATE
    HJDataUtilities
    HJTypes
)
#AVX3MemoryStructures
set(AVX3MEMORYSTRUCTURES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32ACUacEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32ACUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32BIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32CCUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32CIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32EIUethEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32EIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32GPIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32HRIUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32JCUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32LCUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32MBUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32NTUmainEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUbackupEnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUbackupV2EnvironmentHardwareTable.cpp
    ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUmainV2EnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32SDUapiEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32SDUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32VCUgateEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32VCUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32XIUmainEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32XIUxiEnvironmentHardwareTable.cpp
     ${AVX3_ROOT}/Platform/AVX3MemoryStructures/Source/Generated/Win32xJUmainEnvironmentHardwareTable.cpp
)
set_source_files_properties(${AVX3MEMORYSTRUCTURES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(AVX3MemoryStructures STATIC
     ${AVX3MEMORYSTRUCTURES_GENERATED_SOURCES}
)
target_link_libraries(AVX3MemoryStructures PRIVATE
    HJDataUtilities
    HJMemoryStructures
    HJTypes
)
add_dependencies(AVX3MemoryStructures AVX3MemoryStructures_run_external_make)
#AVX3Calibration
add_library(AVX3Calibration STATIC
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/ACUacCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/ACUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/BIUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/CCUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/CIUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/EIUethCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/GPIUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/HRIUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/JCUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/LCUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/MBUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/NTUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/PCUbackupCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/PCUbackupV2Calibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/PCUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/PCUmainV2Calibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/SDUapiCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/SDUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/VCUgateCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/VCUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/XIUmainCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/XIUxiCalibration.cpp
     ${AVX3_ROOT}/Platform/AVX3Calibration/Source/xJUmainCalibration.cpp
)
target_link_libraries(AVX3Calibration PRIVATE
    AVX3MemoryStructures
    HJTypes
)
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
add_dependencies(AVX3NodeDataStore AVX3NodeDataStore_run_external_make)
#CorvusESSTypes
set(CORVUSESSTYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/CorvusESSTypes/Source/Generated/Types.cpp
)
set_source_files_properties(${CORVUSESSTYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(CorvusESSTypes STATIC
     ${AVX3_ROOT}/Platform/CorvusESSTypes/Source/Convert.cpp
     ${AVX3_ROOT}/Platform/CorvusESSTypes/Source/Generated/Types.cpp
)
add_dependencies(CorvusESSTypes CorvusESSTypes_run_external_make)
#DanfossECSTypes
set(DANFOSS_ECS_TYPES_GENERATED_SOURCES
    ${AVX3_ROOT}/Platform/DanfossECSTypes/Source/Generated/Types.cpp
)
set_source_files_properties(${DANFOSS_ECS_TYPES_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(DanfossECSTypes STATIC
     ${AVX3_ROOT}/Platform/DanfossECSTypes/Source/Convert.cpp
     ${AVX3_ROOT}/Platform/DanfossECSTypes/Source/Generated/Types.cpp
)
target_link_libraries(DanfossECSTypes PRIVATE
    HJTypes
)
add_dependencies(DanfossECSTypes DanfossECSTypes_run_external_make)
#AVX3NodeRecords
set(AVX3NODERECORDS_GENERATED_SOURCES
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ACUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ACUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/BIUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/CCUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/CIUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/DPIUExternalInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ESIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ESIUControlInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/FFCUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/HRIURemoteInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/JCUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/LCULocalControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/MBUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/NTUMonitorNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCUBackupControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCUPropulsionLineNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCXUInputOutputNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUAPINodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUDisplayNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VCUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VCUGateKeeperNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VDRIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VDRIUExternalInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XCIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XCIUControlInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XIUExternalInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/xJUConsoleNodeRecord.cpp
)
set_source_files_properties(${AVX3NODERECORDS_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(AVX3NodeRecords STATIC
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ACUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ACUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/BIUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/CCUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/CIUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/DPIUExternalInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ESIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ESIUControlInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/FFCUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/HRIURemoteInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/JCUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/LCULocalControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/MBUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/NTUMonitorNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCUBackupControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCUPropulsionLineNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCXUInputOutputNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUAPINodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUConsoleNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUDisplayNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VCUControlNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VCUGateKeeperNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VDRIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VDRIUExternalInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XCIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XCIUControlInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XIUBusGuardianNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XIUExternalInterfaceNodeRecord.cpp
     ${AVX3_ROOT}/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/xJUConsoleNodeRecord.cpp
)
target_link_libraries(AVX3NodeRecords PRIVATE
    AVX3Types
    CorvusESSTypes
    DanfossECSTypes
    HJTypes
    NMEA0183Types
    XCTypes
)
add_dependencies(AVX3NodeRecords AVX3NodeRecords_run_external_make)
#AVX3Population
add_library(AVX3Population STATIC
     ${AVX3_ROOT}/Platform/AVX3Population/Source/ACUacPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/ACUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/BIUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/CCUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/CIUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/EIUethPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/EIUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/GPIUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/HRIUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/JCUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/LCUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/MBUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/NTUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/PCUbackupPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/PCUbackupV2Population.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/PCUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/PCUmainV2Population.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/SDUapiPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/SDUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/VCUgatePopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/VCUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/XIUmainPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/XIUxiPopulation.cpp
     ${AVX3_ROOT}/Platform/AVX3Population/Source/xJUmainPopulation.cpp
)
target_link_libraries(AVX3Population PRIVATE
    AVX3MemoryStructures
    HJTypes
)
#HJDatalinkComms
add_library(HJDatalinkComms STATIC
     ${AVX3_ROOT}/Platform/HJDataLinkComms/Source/AddressRecorder.cpp
     ${AVX3_ROOT}/Platform/HJDataLinkComms/Source/BusBridge.cpp
     ${AVX3_ROOT}/Platform/HJDataLinkComms/Source/BusPort.cpp
     ${AVX3_ROOT}/Platform/HJDataLinkComms/Source/GuardedBusPort.cpp
     ${AVX3_ROOT}/Platform/HJDataLinkComms/Source/MonitoringBusBridge.cpp
     ${AVX3_ROOT}/Platform/HJDataLinkComms/Source/NodeMonitor.cpp
)
target_link_libraries(HJDatalinkComms PRIVATE
    HJProtocol
    ISO11783Protocol
)
#HJFileSystem
add_library(HJFileSystem STATIC
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/Bitset.cpp
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/Block.cpp
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/BlockHeader.cpp
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/File.cpp
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/FileSystemManager.cpp
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/Extensions/NVFileSystem.cpp
     ${AVX3_ROOT}/Platform/HJFileSystem/Source/Extensions/NVStorage.cpp
)
target_link_libraries(HJFileSystem PRIVATE
    HJProtocol
    HJTypes
    NMEA2000Protocol
)
#IPCTypes
    #TODO if needed
#IPCPprotocol
    #TODO if needed
#HJHAL
add_library(HJHAL STATIC
     ${AVX3_ROOT}/Platform/HJHAL/Source/AD575xAACDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/AD7327ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/ADS1015ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/CANBridgedRingOverSocketDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/CANOverNILDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/CANOverSocketDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/CHIMUMicroVRUDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/FT810GraphicsDriver.cpp
#     ${AVX3_ROOT}/Platform/HJHAL/Source/GPSDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/HAL.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/ISL28023ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/NILOverUSARTDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/PCA9532PWMGPIODriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/PGA116ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/RingDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/TLC5971PWMDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/TLE7242ConstantCurrentDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/uPInternalFlashLayout.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/USARTOverSocketDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/XsensMTi2VRUDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxAACDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxAACDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxAD7327ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxADCDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxCANOverPipeDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxCANRingOverPipeDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxCaptureDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxCaptureDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxConstantCurrentDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxConstantCurrentDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxDACDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxDACDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxExternalInterruptDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxExternalInterruptDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxFormattedPipeDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxGPIODataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxGPIODriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxIOHWDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxISL28023ADCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxMulticastSocketDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxNVDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPotentiometerDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPotentiometerDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPulseInDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPulseInDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPulseOutDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPulseOutDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPWMDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxPWMDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxRTCDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxSPIDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxSPIMasterDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxuPDriver.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxUSARTDataHandler.cpp
     ${AVX3_ROOT}/Platform/HJHAL/Source/Extensions/LinuxUSARTDriver.cpp

)
target_precompile_headers(HJHAL PRIVATE 
     ${AVX3_ROOT}/Platform/HJHAL/Source/PCH.h
)
target_link_libraries(HJHAL PRIVATE
    Threads::Threads
    HJTypes
    #IPCProtocol
    ISO11783Protocol
    ISO11783Types
    NMEA2000Protocol
)
#HJNetworkComms
add_library(HJNetworkComms STATIC
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/AddressProxy.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/FrameTunnel.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/LoopbackPort.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/NetworkOverCANPort.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/NetworkOverSocketPort.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/NetworkPort.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/NetworkStack.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/NetworkService.cpp
     ${AVX3_ROOT}/Platform/HJNetworkComms/Source/TunnelledNetworkPort.cpp
)
target_link_libraries(HJNetworkComms PRIVATE
    HJProtocol
    #IPCProtocol
    NMEA2000Protocol
)
#ISO11783Comms
set(ISO11783COMMS_GENERATED_SOURCES
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseAddressClaimSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeOriginatorSTM.cpp
     ${AVX3_ROOT}/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeReceiverSTM.cpp
)
set_source_files_properties(${ISO11783COMMS_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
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
add_dependencies(ISO11783Comms AVX3NodeRecords_run_external_make)
#SystemModelBase
add_library(SystemModelBase STATIC
     ${AVX3_ROOT}/Platform/SystemModelBase/Source/ElectricalSystemScopeSpecific.cpp
     ${AVX3_ROOT}/Platform/SystemModelBase/Source/PropulsionLineMap.cpp
     ${AVX3_ROOT}/Platform/SystemModelBase/Source/SourceStatus.cpp
#     ${AVX3_ROOT}/Platform/SystemModelBase/Source/SystemModel.cpp
)
target_link_libraries(SystemModelBase PRIVATE
    HJTypes
)
