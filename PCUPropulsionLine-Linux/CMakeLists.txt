cmake_minimum_required(VERSION 3.16)
project(JCUControl-Linux VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_BUILD_TYPE)
set(CMAKE_CXX_STANDARD_REQUIRED OFF)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

#global properties
add_compile_definitions(
    TOOLCHAIN_LINUX_GCC
    ARCHITECTURE_X86
    ARCHITECTURE_BYTE_ORDER=BYTE_ORDER_LITTLE_ENDIAN
)
add_compile_options(-w -g
    
)
add_compile_options(-m32) #building in 32bit vs 64 bit as apparently the identity table is 32 bit, this requires sudo apt install gcc-multilib g++-multilib, libunwind:i386
add_link_options(-m32)

#global include directories
include_directories(
    ../AVX3/Content/Common/Interface
    ../AVX3/Content/Common/Source
    ../AVX3/Content/PropulsionControlCommon/Interface
    ../AVX3/Content/PropulsionControlCommon/Interface/Generated
    ../AVX3/Platform/AVX3Calibration/Interface
    ../AVX3/Platform/AVX3MemoryStructures/Interface
    ../AVX3/Platform/AVX3NodeDataStore/Interface
    ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Interface
    ../AVX3/Platform/AVX3Population/Interface
    ../AVX3/Platform/AVX3Protocol/Interface
    ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Interface
    ../AVX3/Platform/AVX3SystemModel/Interface
    ../AVX3/Platform/AVX3SystemTracking/Interface
    ../AVX3/Platform/AVX3Types/Interface
    ../AVX3/Platform/BaseProtocol/Interface
    ../AVX3/Platform/HamRTime/Interface
    ../AVX3/Platform/HJConsoleApp/Interface
    ../AVX3/Platform/HJDataLinkComms/Interface
    ../AVX3/Platform/HJDataUtilities/Interface
    ../AVX3/Platform/HJFileSystem/Source
    ../AVX3/Platform/HJFileSystem/Interface
    ../AVX3/Platform/HJIdentity/Interface
    ../AVX3/Platform/HJIPC/HamJet.IPC.Directory/Interface
    ../AVX3/Platform/HJHAL/Interface
    ../AVX3/Platform/HJMemoryStructures/Interface
    ../AVX3/Platform/HJNetworkComms/Interface
    ../AVX3/Platform/HJProtocol/Interface
    ../AVX3/Platform/HJThrustModels/Interface
    ../AVX3/Platform/HJTypes/Interface
    ../AVX3/Platform/IPCProtocol/Interface
    ../AVX3/Platform/IPCTypes/Interface
    ../AVX3/Platform/ISO11783Comms/Interface
    ../AVX3/Platform/ISO11783Protocol/Interface
    ../AVX3/Platform/ISO11783Types/Interface
    ../AVX3/Platform/NMEA0183Protocol/Interface
    ../AVX3/Platform/NMEA0183Types/Interface
    ../AVX3/Platform/NMEA2000Comms/Interface
    ../AVX3/Platform/NMEA2000Protocol/Interface
    ../AVX3/Platform/NMEA2000Types/Interface
    ../AVX3/Platform/SystemModelBase/Interface
    ../AVX3/Platform/XCTypes/Interface
    ../AVX3/Content/PCUPropulsionLine/Source
    ../AVX3/Content/PCUPropulsionLine/Source/Implementations/V2
    ../AVX3/Platform/HamRTime/Source/Implementations/Threading
    ../AVX3/Platform/CwMtxStaticallyDimensioned
    ../AVX3/Platform/CorvusESSTypes/Interface
    ../AVX3/Platform/DanfossECSTypes/Interface
)

#Libraries

#HamRTime
add_library(HamRTime STATIC
     ../AVX3/Platform/HamRTime/Source/ErrorNo.cpp
     ../AVX3/Platform/HamRTime/Source/PCH.cpp
     ../AVX3/Platform/HamRTime/Source/Blocking/EventGroup.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/BitArray.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/Blob.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/Buffer.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/LinkedList.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/List.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/Queue.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/SinglyLinkedList.cpp
     ../AVX3/Platform/HamRTime/Source/Collections/TwoDimensionalBitset.cpp
     ../AVX3/Platform/HamRTime/Source/Diagnostics/Debug.cpp
     ../AVX3/Platform/HamRTime/Source/Diagnostics/IntervalDiagnostic.cpp
     ../AVX3/Platform/HamRTime/Source/Diagnostics/LevelDiagnostic.cpp
     ../AVX3/Platform/HamRTime/Source/Diagnostics/StackChecker.cpp
     ../AVX3/Platform/HamRTime/Source/Diagnostics/Trace.cpp
     ../AVX3/Platform/HamRTime/Source/Extensions/Blocking/LinuxReactor.cpp
     ../AVX3/Platform/HamRTime/Source/Extensions/Comms/LinuxClientPipe.cpp
     ../AVX3/Platform/HamRTime/Source/Extensions/Comms/LinuxPipe.cpp
     ../AVX3/Platform/HamRTime/Source/Extensions/Comms/LinuxServerPipe.cpp
     ../AVX3/Platform/HamRTime/Source/Extensions/Comms/LinuxUDPEndPoint.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/LinuxOSAL.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/LinuxProcessRunner.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Blocking/LinuxEventGroup.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Diagnostics/LinuxTrace.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Diagnostics/LinuxDebugger.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Memory/LinuxSystemHeap.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Threading/LinuxIdleThread.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Threading/LinuxThread.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Threading/LinuxMutex.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Timing/LinuxSystemTick.cpp
     ../AVX3/Platform/HamRTime/Source/Implementations/Utilities/LinuxStringHelper.cpp
     ../AVX3/Platform/HamRTime/Source/Math/Arithmetic.cpp
     ../AVX3/Platform/HamRTime/Source/Math/Geometry.cpp
     ../AVX3/Platform/HamRTime/Source/Math/Integrator.cpp
     ../AVX3/Platform/HamRTime/Source/Math/Quaternion.cpp
     ../AVX3/Platform/HamRTime/Source/Math/Random.cpp
     ../AVX3/Platform/HamRTime/Source/Memory/SystemHeap.cpp
     ../AVX3/Platform/HamRTime/Source/Memory/Heap.cpp
     ../AVX3/Platform/HamRTime/Source/Monitor/ConcurrentTrap.cpp
     ../AVX3/Platform/HamRTime/Source/Physics/Physics.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/DateTime.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/DeferredActionTimer.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/ExpiryTimer.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/Hibernator.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/SoftwareTick.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/Stopwatch.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/SynchronisingTimer.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/TimeConverters.cpp 
     ../AVX3/Platform/HamRTime/Source/Timing/Timer.cpp
     ../AVX3/Platform/HamRTime/Source/Timing/TimerManager.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/BitConverter.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/BootInstructionHelper.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/CRC32.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/CRC32STM.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/FirstOrderFilter.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/IntelHexDecoder.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/Jenkins96.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/LeakyBucket.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/MeanFilter.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/MovingAverageFilter.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/MovingMedianFilter.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/PID.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/StringHelper.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/WPA2Passkey.cpp
     ../AVX3/Platform/HamRTime/Source/Utilities/WrapFilter.cpp 
)
target_precompile_headers(HamRTime PRIVATE 
     ../AVX3/Platform/HamRTime/Source/PCH.h
)
#HJTYpes
add_library(HJTypes STATIC
    ../AVX3/Platform/HJTypes/Source/Convert.cpp
    ../AVX3/Platform/HJTypes/Source/Utilities.cpp
    ../AVX3/Platform/HJTypes/Source/Generated/Types.cpp
)
#HJDataUtilities
add_library(HJDataUtilities STATIC
     ../AVX3/Platform/HJDataUtilities/Source/Packer.cpp
     ../AVX3/Platform/HJDataUtilities/Source/Unpacker.cpp
)
#HJThrustModels
add_library(HJThrustModels STATIC
    ../AVX3/Platform/HJThrustModels/Source/JetModel.cpp
    ../AVX3/Platform/HJThrustModels/Source/Matrices.cpp
    ../AVX3/Platform/HJThrustModels/Source/VesselModel.cpp
)
target_link_libraries(HJThrustModels PRIVATE
    HJTypes
)
#AVX3Types
add_library(AVX3Types STATIC
    ../AVX3/Platform/AVX3Types/Source/Convert.cpp
    ../AVX3/Platform/AVX3Types/Source/Utilities.cpp
    ../AVX3/Platform/AVX3Types/Source/Generated/Types.cpp
)
target_link_libraries(AVX3Types PRIVATE
    HJTypes
)
#NMEA0183Types
add_library(NMEA0183Types STATIC
    ../AVX3/Platform/NMEA0183Types/Source/Generated/Types.cpp
)
#XCTypes
add_library(XCTypes STATIC
    ../AVX3/Platform/XCTypes/Source/Utilities.cpp
    ../AVX3/Platform/XCTypes/Source/Generated/Types.cpp
)
#BaseProtocol
add_library(BaseProtocol STATIC
    ../AVX3/Platform/BaseProtocol/Source/EncodedFields.cpp
    ../AVX3/Platform/BaseProtocol/Source/HemisphereGNSSCodec.cpp
    ../AVX3/Platform/BaseProtocol/Source/HemisphereGNSSFrame.cpp
    ../AVX3/Platform/BaseProtocol/Source/NIL.cpp
    ../AVX3/Platform/BaseProtocol/Source/NILChecksum.cpp
    ../AVX3/Platform/BaseProtocol/Source/NILEncoderDecoder.cpp
    ../AVX3/Platform/BaseProtocol/Source/NMEA0183Codec.cpp
    ../AVX3/Platform/BaseProtocol/Source/NMEA0183Frame.cpp
)
#AVX3Protocol
add_library(AVX3Protocol STATIC
    ../AVX3/Platform/AVX3Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(AVX3Protocol PRIVATE
    HJTypes
    AVX3Types
    NMEA0183Types
    XCTypes
)
#IPCProtocol
add_library(IPCProtocol STATIC
    ../AVX3/Platform/IPCProtocol/Source/Generated/Protocol.cpp
)
target_link_libraries(IPCProtocol PRIVATE
    HJTypes
    BaseProtocol
)
#HJProtocol
add_library(HJProtocol STATIC
    ../AVX3/Platform/HJProtocol/Source/Generated/Protocol.cpp
)
target_link_libraries(HJProtocol PRIVATE
    HJTypes
)
#ISO11783Types
add_library(ISO11783Types STATIC
    ../AVX3/Platform/ISO11783Types/Source/Generated/Types.cpp
)
#ISO11783Protocol
add_library(ISO11783Protocol STATIC
    ../AVX3/Platform/ISO11783Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(ISO11783Protocol PRIVATE
    ISO11783Types
)
#NMEA0183Protocol
add_library(NMEA0183Protocol STATIC
    ../AVX3/Platform/NMEA0183Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(NMEA0183Protocol PRIVATE
    HJTypes
    NMEA0183Types
)
#NMEA2000Types
add_library(NMEA2000Types STATIC
    ../AVX3/Platform/NMEA2000Types/Source/Generated/Types.cpp
)
#NMEA2000Protocol
add_library(NMEA2000Protocol STATIC
    ../AVX3/Platform/NMEA2000Protocol/Source/Generated/Protocol.cpp
)
target_link_libraries(NMEA2000Protocol PRIVATE
    NMEA2000Types
    HJDataUtilities
)
#NMEA2000Comms
add_library(NMEA2000Comms STATIC
     ../AVX3/Platform/NMEA2000Comms/Source/Commander.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/FastPacket.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/FrameMaker.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/GroupFunction.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/GroupFunctionManager.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/PDUForge.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/PDUMaker.cpp
     ../AVX3/Platform/NMEA2000Comms/Source/Requestor.cpp
)
target_link_libraries(NMEA2000Comms PRIVATE
    ISO11783Protocol
    ISO11783Types
    NMEA2000Protocol
    NMEA2000Types
)
#AVX3SystemModel
add_library(AVX3SystemModel STATIC
   #  ../AVX3/Platform/AVX3SystemModel/Interface/AVX3SystemModel/Caster.cpp #split into the cpp for cmake to link correctly
     ../AVX3/Platform/AVX3SystemModel/Source/ElectricalSystemLookup.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/PCH.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/SystemModel.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/AdvancedController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/AssociatedAlarmAckOrSilenceHMI.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Autopilot.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/AutopilotController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/DisplayController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/ElectricalSystemController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/ElectricalSystemErrorController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/NotificationIndicator.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/RemoteController.cpp #this causes multiple definitions
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/RemoteDemandController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/RemoteNetworkExtender.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/RemoteNotificationController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/VesselIOExpander.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/Area.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/BackupControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/ControlStation.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/DualInput.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/EngineerHMI.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/EngineeringStation.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/FireFightingControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/NavigationControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/OperatingPosition.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/OperatorHMI.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/RemoteControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/SharedGearboxInput.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/StandardControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/TargetedControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/ThreeAxisControlSet.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Area/UserHMI.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Checks/FireFightingControlSetCheck.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Checks/OperatorHMICheck.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Checks/PropulsionLineCheck.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Checks/RemoteControlSetCheck.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/ElectricalSystem.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/ElectricalSystemInterface.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/EnergyStorageSystem.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/ExternalInterfaces/SupportInterface.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/BackupDemandController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/DirectPropulsionController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/ElectricMachineInterface/ElectricMachineInterface.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/Engine.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/ExternalHybridControlInterface.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/FFSController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/Gearbox.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/IOExpander.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/JetReverse.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/JetSteering.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/LocalDemandController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/PropulsionErrorController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/PropulsionLine.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/PropulsionOutputController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/PropulsionLine/RemoteErrorController.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Source/AutoSource.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Source/ListSourceItems.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Layout/Source/UpdatableSource.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Nodes/Node.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/AdvancedControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/BackupInputUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/CombinedControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/DirectPropulsionInterfaceUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/DualLeverUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/ElectricalSystemInterfaceUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/ExternalControlInterfaceUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/ExternalInterfaceUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/FireFightingControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/HelmJoystickUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/HelmTillerUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/HelmWheelUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/JetControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/LocalControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/ManoeuvringJoystickUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/MouseBoatUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/NetworkTeeUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/PropulsionControlExpansionUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/PropulsionControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/StationDisplayUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/SteeringJoystickUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/SupportToolUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/VesselControlUnit.cpp
     ../AVX3/Platform/AVX3SystemModel/Source/Physical/Units/VoyageDataRecorderInterfaceUnit.cpp
)
target_precompile_headers(AVX3SystemModel PRIVATE 
     ../AVX3/Platform/AVX3SystemModel/Source/PCH.h
)
target_link_libraries(AVX3SystemModel PRIVATE
    AVX3Protocol
    AVX3Types
    HamRTime
    HJProtocol
    HJTypes
    ISO11783Protocol
    ISO11783Types
)
#AVX3SystemTracking
add_library(AVX3SystemTracking STATIC
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/AddressBook.cpp
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/BackupFaultCache.cpp
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/CombinedPropulsionLineFaultCache.cpp
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/GroupMemberNodeTracker.cpp
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/NodeTracker.cpp
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/PropulsionLineFaultCache.cpp
     ../AVX3/Platform/AVX3SystemAccess/AVX3SystemTracking/Source/RemoteFaultCache.cpp
)
target_link_libraries(AVX3SystemTracking PRIVATE
    AVX3Protocol
    AVX3SystemModel
    AVX3Types
    HamRTime
    ISO11783Protocol
)
#HJIdentity
add_library(HJIdentity STATIC
     ../AVX3/Platform/HJIdentity/Source/NodeIdentity.cpp
     ../AVX3/Platform/HJIdentity/Source/Revision.cpp
     ../AVX3/Platform/HJIdentity/Source/Version.cpp
     ../AVX3/Platform/HJIdentity/Source/Implementations/LinuxSimNodeIdentity.cpp
)
target_link_libraries(HJIdentity PRIVATE
    HJTypes
)
#Common
add_library(Common STATIC
     ../AVX3/Content/Common/Source/AbsoluteSensor.cpp
     ../AVX3/Content/Common/Source/AbsoluteSensorBuilder.cpp
     ../AVX3/Content/Common/Source/ADCAxis.cpp
     ../AVX3/Content/Common/Source/ADCInput.cpp
     ../AVX3/Content/Common/Source/AdjustmentData.cpp
     ../AVX3/Content/Common/Source/Adjustments.cpp
     ../AVX3/Content/Common/Source/AdjustmentsBackup.cpp
     ../AVX3/Content/Common/Source/AdjustmentsCache.cpp
     ../AVX3/Content/Common/Source/AdjustmentsOwner.cpp
     ../AVX3/Content/Common/Source/AdvancedControlsLamp.cpp
     ../AVX3/Content/Common/Source/AIO.cpp
     ../AVX3/Content/Common/Source/AngularOrthogonalADCAxis.cpp
     ../AVX3/Content/Common/Source/Animator.cpp
     ../AVX3/Content/Common/Source/AutomaticGearboxDemandSTM.cpp
     ../AVX3/Content/Common/Source/Axis.cpp
     ../AVX3/Content/Common/Source/AxisMonitor.cpp
     ../AVX3/Content/Common/Source/BackupMembership.cpp
     ../AVX3/Content/Common/Source/BatteryStateOfCharge.cpp
     ../AVX3/Content/Common/Source/BurstOnChangeSender.cpp
     ../AVX3/Content/Common/Source/BusStatus.cpp
     ../AVX3/Content/Common/Source/Button.cpp
     ../AVX3/Content/Common/Source/ButtonReceiver.cpp
     ../AVX3/Content/Common/Source/CANTerminator.cpp
     ../AVX3/Content/Common/Source/CommandTask.cpp
     ../AVX3/Content/Common/Source/CommonCommandHandler.cpp
     ../AVX3/Content/Common/Source/ControlLamp.cpp
     ../AVX3/Content/Common/Source/ControlPanel.cpp
     ../AVX3/Content/Common/Source/ControlSyncClient.cpp
     ../AVX3/Content/Common/Source/Cyclers.cpp
     ../AVX3/Content/Common/Source/DefaultSynchronisation.cpp
     ../AVX3/Content/Common/Source/DiagnosticItem.cpp
     ../AVX3/Content/Common/Source/DiagnosticsMonitor.cpp
     ../AVX3/Content/Common/Source/DIO.cpp
     ../AVX3/Content/Common/Source/DiscreteDebouncer.cpp
     ../AVX3/Content/Common/Source/DualPortStatusLamp.cpp
     ../AVX3/Content/Common/Source/ElectricalSystemSubCode.cpp
     ../AVX3/Content/Common/Source/ElectionMonitor.cpp
     ../AVX3/Content/Common/Source/ErrorController.cpp
     ../AVX3/Content/Common/Source/ExtensionFrameFilters.cpp
     ../AVX3/Content/Common/Source/ExternalAxis.cpp
     ../AVX3/Content/Common/Source/ExternalButton.cpp
     ../AVX3/Content/Common/Source/FaultMonitor.cpp
     ../AVX3/Content/Common/Source/GearboxDemandSTM.cpp
     ../AVX3/Content/Common/Source/GearboxLamp.cpp
     ../AVX3/Content/Common/Source/GPIOIndicator.cpp
     ../AVX3/Content/Common/Source/GPIOInput.cpp
     ../AVX3/Content/Common/Source/IdleTask-LinuxSimulation.cpp
     ../AVX3/Content/Common/Source/IlluminationManager.cpp
     ../AVX3/Content/Common/Source/IncDecBuffer.cpp
     ../AVX3/Content/Common/Source/Indicator.cpp
     ../AVX3/Content/Common/Source/InputButton.cpp
     ../AVX3/Content/Common/Source/InputSwitch.cpp
     ../AVX3/Content/Common/Source/JetAxesLamp.cpp
     ../AVX3/Content/Common/Source/JetSetupController.cpp
     ../AVX3/Content/Common/Source/Job.cpp
     ../AVX3/Content/Common/Source/JobRunner.cpp
     ../AVX3/Content/Common/Source/LabelReporter.cpp
     ../AVX3/Content/Common/Source/LampTester.cpp
     ../AVX3/Content/Common/Source/Leadership.cpp
     ../AVX3/Content/Common/Source/LeadershipManager.cpp
     ../AVX3/Content/Common/Source/LeadershipSTM.cpp
     ../AVX3/Content/Common/Source/LinuxMuxManager.cpp
     ../AVX3/Content/Common/Source/MainTask.cpp
     ../AVX3/Content/Common/Source/ManualMembership.cpp
     ../AVX3/Content/Common/Source/MaskedErrors.cpp
     ../AVX3/Content/Common/Source/Measurements.cpp
     ../AVX3/Content/Common/Source/Membership.cpp
     ../AVX3/Content/Common/Source/MembershipManager.cpp
     ../AVX3/Content/Common/Source/MuxManager.cpp
     ../AVX3/Content/Common/Source/NegotiatedMultiplexer.cpp
     ../AVX3/Content/Common/Source/Node.cpp
     ../AVX3/Content/Common/Source/NodeIdentity.cpp
     ../AVX3/Content/Common/Source/NotificationController.cpp
     ../AVX3/Content/Common/Source/NotificationDataUtilities.cpp
     ../AVX3/Content/Common/Source/NotificationLamp.cpp
     ../AVX3/Content/Common/Source/NotificationScheduler.cpp
     ../AVX3/Content/Common/Source/OperatingConditionManager.cpp
     ../AVX3/Content/Common/Source/OperatingConditionSTM.cpp
     ../AVX3/Content/Common/Source/Pacemaker.cpp
     ../AVX3/Content/Common/Source/PCH.cpp
     ../AVX3/Content/Common/Source/PerformanceMonitor.cpp
     ../AVX3/Content/Common/Source/PowerMonitor.cpp
     ../AVX3/Content/Common/Source/PowerSupplyManager.cpp
     ../AVX3/Content/Common/Source/PrivateMembership.cpp
     ../AVX3/Content/Common/Source/PropulsionLineIndicationManager.cpp
     ../AVX3/Content/Common/Source/PropulsionLineMembership.cpp
     ../AVX3/Content/Common/Source/PWMFlusher.cpp
     ../AVX3/Content/Common/Source/PWMIndicator.cpp
     ../AVX3/Content/Common/Source/RateLimitedSender.cpp
     ../AVX3/Content/Common/Source/RateOfChangeAxis.cpp
     ../AVX3/Content/Common/Source/RatiometricADCAxis.cpp
     ../AVX3/Content/Common/Source/RatiometricSensor.cpp
     ../AVX3/Content/Common/Source/RecordedAddressesReporter.cpp
     ../AVX3/Content/Common/Source/RemoteIlluminationManager.cpp
     ../AVX3/Content/Common/Source/RemoteIndicationManager.cpp
     ../AVX3/Content/Common/Source/RemoteMembership.cpp
     ../AVX3/Content/Common/Source/RPMSensor.cpp
     ../AVX3/Content/Common/Source/ScheduledNotification.cpp
     ../AVX3/Content/Common/Source/SettingsModel.cpp
     ../AVX3/Content/Common/Source/Sounder.cpp
     ../AVX3/Content/Common/Source/StatusLamp.cpp
     ../AVX3/Content/Common/Source/SummaryNotificationData.cpp
     ../AVX3/Content/Common/Source/Switch.cpp
     ../AVX3/Content/Common/Source/SystemFaultTracker.cpp
     ../AVX3/Content/Common/Source/SystemMembership.cpp
     ../AVX3/Content/Common/Source/SystemModelManager.cpp
     ../AVX3/Content/Common/Source/TimeServer.cpp
     ../AVX3/Content/Common/Source/TrackbarIndicator.cpp
     ../AVX3/Content/Common/Source/TransferRules.cpp
     ../AVX3/Content/Common/Source/Utilities.cpp
     ../AVX3/Content/Common/Source/VesselIdentityManager.cpp
     ../AVX3/Content/Common/Source/VesselIdentityValidator.cpp
     ../AVX3/Content/Common/Source/VesselOrPropulsionLineMembership.cpp
     ../AVX3/Content/Common/Source/VirtualButton.cpp
     ../AVX3/Content/Common/Source/XCPTypeConvert.cpp
     ../AVX3/Content/Common/Source/Watchdog.cpp
     ../AVX3/Content/Common/Source/Generated/BaseAutomaticGearboxDemandSTM.cpp
     ../AVX3/Content/Common/Source/Generated/BaseGearboxDemandSTM.cpp
     ../AVX3/Content/Common/Source/Generated/BaseLeadershipSTM.cpp
     ../AVX3/Content/Common/Source/Generated/BaseOperatingConditionSTM.cpp
     ../AVX3/Content/Common/Source/Generated/NotificationDatabase.cpp
     ../AVX3/Content/Common/Source/Generated/SounderNotificationDatabase.cpp
     ../AVX3/Content/Common/Source/Generated/SummaryNotificationDatabase.cpp
     ../AVX3/Content/Common/Source/Implementations/Win32NodeIdentity.cpp #although this is Win32 I think it means 'Simulation'
)
target_precompile_headers(Common PRIVATE 
     ../AVX3/Content/Common/Interface/PCH.h
)
target_link_libraries(Common PRIVATE
    AVX3Protocol
    AVX3SystemModel
    AVX3SystemTracking
    AVX3Types
    HJIdentity
    HJProtocol
    HJTypes
    ISO11783Protocol
    ISO11783Types
    NMEA2000Protocol
    NMEA2000Types
    XCTypes
)
#target_link_options(Common PRIVATE "-Wl,--unresolved-symbols=ignore-all")
#HJMemoryStructures
add_library(HJMemoryStructures STATIC
    ../AVX3/Platform/HJMemoryStructures/Source/EnvironmentHardwareTable.cpp
    ../AVX3/Platform/HJMemoryStructures/Source/Implementations/Win32EnvironmentHardwareTable.cpp
)
target_link_libraries(HJMemoryStructures PRIVATE
    HJDataUtilities
    HJTypes
)
#AVX3MemoryStructures
add_library(AVX3MemoryStructures STATIC
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32ACUacEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32ACUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32BIUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32CCUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32CIUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32EIUethEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32EIUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32GPIUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32HRIUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32JCUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32LCUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32MBUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32NTUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUbackupEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUbackupV2EnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32PCUmainV2EnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32SDUapiEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32SDUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32VCUgateEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32VCUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32XIUmainEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32XIUxiEnvironmentHardwareTable.cpp
     ../AVX3/Platform/AVX3MemoryStructures/Source/Generated/Win32xJUmainEnvironmentHardwareTable.cpp
)
target_link_libraries(AVX3MemoryStructures PRIVATE
    HJDataUtilities
    HJMemoryStructures
    HJTypes
)
#AVX3Calibration
add_library(AVX3Calibration STATIC
     ../AVX3/Platform/AVX3Calibration/Source/ACUacCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/ACUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/BIUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/CCUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/CIUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/EIUethCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/GPIUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/HRIUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/JCUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/LCUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/MBUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/NTUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/PCUbackupCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/PCUbackupV2Calibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/PCUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/PCUmainV2Calibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/SDUapiCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/SDUapiCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/VCUgateCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/VCUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/XIUmainCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/XIUxiCalibration.cpp
     ../AVX3/Platform/AVX3Calibration/Source/xJUmainCalibration.cpp
)
target_link_libraries(AVX3Calibration PRIVATE
    AVX3MemoryStructures
    HJTypes
)
#AVX3NodeDataStore
add_library(AVX3NodeDataStore STATIC
    ../AVX3/Platform/AVX3NodeDataStore/Source/CumulativeRegistrationUpdateData.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/IndividualNodeDataRetrievalSTM.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/MemberMap.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/NodeDataManager.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/NodeDataRetrievalSTM.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/NodeDataStorage.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/NodeRecord.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/RegistrationData.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/Generated/BaseNodeDataRetrievalSTM.cpp
    ../AVX3/Platform/AVX3NodeDataStore/Source/Generated/BaseIndividualNodeDataRetrievalSTM.cpp
)
target_link_libraries(AVX3NodeDataStore PRIVATE
    AVX3Protocol
    AVX3Types
    HJTypes
    NMEA2000Protocol
)
#CorvusESSTypes
add_library(CorvusESSTypes STATIC
     ../AVX3/Platform/CorvusESSTypes/Source/Convert.cpp
     ../AVX3/Platform/CorvusESSTypes/Source/Generated/Types.cpp
)
#DanfossECSTypes
add_library(DanfossECSTypes STATIC
     ../AVX3/Platform/DanfossECSTypes/Source/Convert.cpp
     ../AVX3/Platform/DanfossECSTypes/Source/Generated/Types.cpp
)
target_link_libraries(DanfossECSTypes PRIVATE
    HJTypes
)
#AVX3NodeRecords
add_library(AVX3NodeRecords STATIC
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ACUBusGuardianNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ACUControlNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/BIUConsoleNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/CCUControlNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/CIUConsoleNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/DPIUExternalInterfaceNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ESIUBusGuardianNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/ESIUControlInterfaceNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/FFCUConsoleNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/HRIURemoteInterfaceNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/JCUControlNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/LCULocalControlNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/MBUConsoleNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/NTUMonitorNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCUBackupControlNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCUPropulsionLineNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/PCXUInputOutputNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUAPINodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUConsoleNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/SDUDisplayNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VCUControlNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VCUGateKeeperNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VDRIUBusGuardianNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/VDRIUExternalInterfaceNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XCIUBusGuardianNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XCIUControlInterfaceNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XIUBusGuardianNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/XIUExternalInterfaceNodeRecord.cpp
     ../AVX3/Platform/AVX3NodeRecords/AVX3NodeRecords/Source/Generated/xJUConsoleNodeRecord.cpp
)
target_link_libraries(AVX3NodeRecords PRIVATE
    AVX3Types
    CorvusESSTypes
    DanfossECSTypes
    HJTypes
    NMEA0183Types
    XCTypes
)
#AVX3Population
add_library(AVX3Population STATIC
     ../AVX3/Platform/AVX3Population/Source/ACUacPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/ACUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/BIUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/CCUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/CIUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/EIUethPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/EIUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/GPIUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/HRIUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/JCUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/LCUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/MBUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/NTUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/PCUbackupPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/PCUbackupV2Population.cpp
     ../AVX3/Platform/AVX3Population/Source/PCUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/PCUmainV2Population.cpp
     ../AVX3/Platform/AVX3Population/Source/SDUapiPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/SDUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/VCUgatePopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/VCUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/XIUmainPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/XIUxiPopulation.cpp
     ../AVX3/Platform/AVX3Population/Source/xJUmainPopulation.cpp
)
target_link_libraries(AVX3Population PRIVATE
    AVX3MemoryStructures
    HJTypes
)
#HJDatalinkComms
add_library(HJDatalinkComms STATIC
     ../AVX3/Platform/HJDataLinkComms/Source/AddressRecorder.cpp
     ../AVX3/Platform/HJDataLinkComms/Source/BusBridge.cpp
     ../AVX3/Platform/HJDataLinkComms/Source/BusPort.cpp
     ../AVX3/Platform/HJDataLinkComms/Source/GuardedBusPort.cpp
     ../AVX3/Platform/HJDataLinkComms/Source/MonitoringBusBridge.cpp
     ../AVX3/Platform/HJDataLinkComms/Source/NodeMonitor.cpp
)
target_link_libraries(HJDatalinkComms PRIVATE
    HJProtocol
    ISO11783Protocol
)
#HJFileSystem
add_library(HJFileSystem STATIC
     ../AVX3/Platform/HJFileSystem/Source/Bitset.cpp
     ../AVX3/Platform/HJFileSystem/Source/Block.cpp
     ../AVX3/Platform/HJFileSystem/Source/BlockHeader.cpp
     ../AVX3/Platform/HJFileSystem/Source/File.cpp
     ../AVX3/Platform/HJFileSystem/Source/FileSystemManager.cpp
     ../AVX3/Platform/HJFileSystem/Source/Extensions/NVFileSystem.cpp
     ../AVX3/Platform/HJFileSystem/Source/Extensions/NVStorage.cpp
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
     ../AVX3/Platform/HJHAL/Source/ADCDriver.cpp
     ../AVX3/Platform/HJHAL/Source/HAL.cpp
     ../AVX3/Platform/HJHAL/Source/CANOverNILDriver.cpp
     ../AVX3/Platform/HJHAL/Source/CANOverSocketDriver.cpp
     ../AVX3/Platform/HJHAL/Source/NILOverUSARTDriver.cpp
     ../AVX3/Platform/HJHAL/Source/USARTOverSocketDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxAACDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxAACDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxAD7327ADCDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxADCDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxADCDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxCANOverPipeDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxCANRingOverPipeDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxCaptureDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxCaptureDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxConstantCurrentDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxConstantCurrentDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxDACDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxDACDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxExternalInterruptDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxExternalInterruptDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxFormattedPipeDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxGPIODataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxGPIODriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxIOHWDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxISL28023ADCDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxMulticastSocketDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxNVDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPotentiometerDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPotentiometerDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPulseInDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPulseInDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPulseOutDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPulseOutDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPWMDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxPWMDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxRTCDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxSPIDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxSPIMasterDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxuPDriver.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxUSARTDataHandler.cpp
     ../AVX3/Platform/HJHAL/Source/Extensions/LinuxUSARTDriver.cpp

)
target_precompile_headers(HJHAL PRIVATE 
     ../AVX3/Platform/HJHAL/Source/PCH.h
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
     ../AVX3/Platform/HJNetworkComms/Source/AddressProxy.cpp
     ../AVX3/Platform/HJNetworkComms/Source/FrameTunnel.cpp
     ../AVX3/Platform/HJNetworkComms/Source/LoopbackPort.cpp
     ../AVX3/Platform/HJNetworkComms/Source/NetworkOverCANPort.cpp
     ../AVX3/Platform/HJNetworkComms/Source/NetworkOverSocketPort.cpp
     ../AVX3/Platform/HJNetworkComms/Source/NetworkPort.cpp
     ../AVX3/Platform/HJNetworkComms/Source/NetworkStack.cpp
     ../AVX3/Platform/HJNetworkComms/Source/NetworkService.cpp
     ../AVX3/Platform/HJNetworkComms/Source/TunnelledNetworkPort.cpp
)
target_link_libraries(HJNetworkComms PRIVATE
    HJProtocol
    #IPCProtocol
    NMEA2000Protocol
)
#ISO11783Comms
add_library(ISO11783Comms STATIC
     ../AVX3/Platform/ISO11783Comms/Source/AddressClaimSTM.cpp
     ../AVX3/Platform/ISO11783Comms/Source/ConnectedModeOriginatorSTM.cpp
     ../AVX3/Platform/ISO11783Comms/Source/ConnectedModeReceiverSTM.cpp
     ../AVX3/Platform/ISO11783Comms/Source/FrameMaker.cpp
     ../AVX3/Platform/ISO11783Comms/Source/PDU.cpp
     ../AVX3/Platform/ISO11783Comms/Source/PDUBuffer.cpp
     ../AVX3/Platform/ISO11783Comms/Source/PDUForge.cpp
     ../AVX3/Platform/ISO11783Comms/Source/PDUMaker.cpp
     ../AVX3/Platform/ISO11783Comms/Source/Generated/BaseAddressClaimSTM.cpp
     ../AVX3/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeOriginatorSTM.cpp
     ../AVX3/Platform/ISO11783Comms/Source/Generated/BaseConnectedModeReceiverSTM.cpp
)
target_link_libraries(ISO11783Comms PRIVATE
    ISO11783Protocol
    ISO11783Types
)
#PropulsionControlCommon
add_library(PropulsionControlCommon STATIC
     ../AVX3/Content/PropulsionControlCommon/Source/AuxiliaryElectricTransmission.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/AuxiliaryRelayManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/BatteryInputManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Clutch.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/DieselOnlyOutputController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/DPInterface.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ElectricOnlyOutputController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ElectricOnlyPowertrain.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ElectricOnlyTransmission.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/EmergencyDisengageMonitor.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/EmulatedGearbox.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/EngineStateManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ExternalHybridOutputController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ExternalHybridPowerModeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/FeedbackManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/FFSController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/FFSInterfaceSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/GearboxManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/GearboxMechanics.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/GearboxSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/HybridModeTransitions.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/HydraulicPowerManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/InterlockOverrideMonitor.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/InternalCombustionPowertrain.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/JetMechanics.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/JetModelManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/JetSetupMaster.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/JetSetupShaftEngagementManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/MeasureEndStopsSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/MeasureIDeadbandSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/MutuallyExclusiveGearboxOutputHardware.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/OutputController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/OutputMonitor.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/OutputMonitorManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ParallelHybridOutputController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ParallelHybridPowerModeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ParallelHybridPowertrain.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PowertrainOutput.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PropulsionControlParameters.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PropulsionLineCounters.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PropulsionLineIOExpander.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PropulsionLineSourceTracker.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PropulsionLineModeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/PropulsionOutputController.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ShaftBrakeManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ShaftBrakeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/SystemPowerManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleActuator.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleActuatorAmplitude.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleActuatorBuilder.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleActuatorCurrent.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleActuatorPulse.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleActuatorVoltage.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleBiasActuator.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleBiasManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ThrottleManager.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/ZeroThrustElectricStop.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseExternalHybridPowerModeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseFFSInterfaceSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseGearboxSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseMeasureEndStopsSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseMeasureIDeadbandSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseParallelHybridPowerModeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BasePropulsionLineModeSTM.cpp
     ../AVX3/Content/PropulsionControlCommon/Source/Generated/BaseShaftBrakeSTM.cpp
)
target_link_libraries(PropulsionControlCommon PRIVATE
    AVX3Protocol
    AVX3Types
    HJThrustModels
    HJTypes
    NMEA2000Protocol
    Common
)
#SystemModelBase
add_library(SystemModelBase STATIC
     ../AVX3/Platform/SystemModelBase/Source/ElectricalSystemScopeSpecific.cpp
     ../AVX3/Platform/SystemModelBase/Source/PropulsionLineMap.cpp
     ../AVX3/Platform/SystemModelBase/Source/SourceStatus.cpp
#     ../AVX3/Platform/SystemModelBase/Source/SystemModel.cpp
)
target_link_libraries(SystemModelBase PRIVATE
    HJTypes
)
#PCUPropulsionLine
add_executable(PCUPropulsionLine 
     ../AVX3/Content/PCUPropulsionLine/Source/Context.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/ControlSyncManager.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/MainTask.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCULocalUnitIdentityReporter.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCUPropulsionLineAdjustmentsOwner.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCUPropulsionLineMeasurements.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCUPropulsionLineParameters.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCUPropulsionLineSynchronisation.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCUPropulsionLineUnitMonitor.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PCUThrottleBiasActuator.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PropulsionLineElectricalSystemController.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PropulsionLineErrorControllerData.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PropulsionLineFrameFilters.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PropulsionLineModelManager.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/PropulsionLineSourceManager.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Implementations/V2BatteryInputManager.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Implementations/V2PCUmainPowerMonitor.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Implementations/V2PCUPropulsionLine.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Implementations/V2PCUPropulsionLineFaultMonitor.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/FunctionTriggers.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/NetworkPools-Win32.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/NetworkStack.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/PCUPropulsionLineDiagnostics.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/PeriodicTriggers.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/PGCommandTriggers.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/PGComplexRequestTriggers.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/PGRequestTriggers.cpp
     ../AVX3/Content/PCUPropulsionLine/Source/Generated/PGTriggers.cpp
     ../AVX3/Content/Common/Source/AppHeader.cpp
#     ../AVX3/Content/Common/Source/ParameterManagerTemp.cpp
     ../AVX3/Content/Common/Source/SoftwareVersionReporter.cpp

     main.cpp

     ../AVX3/Platform/HJConsoleApp/Source/LinuxCmdLineParser.cpp #created a copy as was very WIN32
     ../AVX3/Platform/HJConsoleApp/Source/LinuxIniParser.cpp #created a copy as was very WIN32
     ../AVX3/Platform/HJConsoleApp/Source/LinuxConfiguration.cpp #created a copy as was very WIN32

     ../AVX3/Content/PCUPropulsionLine/Source/Implementations/V2/Generated/HAL-Linux.cpp #edited - not generated
)
target_precompile_headers(PCUPropulsionLine PRIVATE 
     ../AVX3/Content/Common/Interface/PCH.h
)
target_link_libraries(PCUPropulsionLine PRIVATE
    AVX3Calibration
    AVX3MemoryStructures
    AVX3NodeDataStore
    AVX3NodeRecords
    AVX3Population
    AVX3Protocol
    AVX3SystemModel
    AVX3SystemTracking
    AVX3Types
    BaseProtocol
    Common
    HamRTime
    HJDatalinkComms
    HJDataUtilities
    HJFileSystem
    HJHAL
    HJIdentity
    HJNetworkComms
    HJProtocol
    HJThrustModels
    HJTypes
    IPCProtocol
    ISO11783Comms
    ISO11783Protocol
    NMEA0183Types
    NMEA2000Comms
    NMEA2000Protocol
    NMEA2000Types
    PropulsionControlCommon
    SystemModelBase
    XCTypes
)
#target_link_options(PCUPropulsionLine PRIVATE "-Wl,--unresolved-symbols=ignore-all")



