# Libraries shared by the AVX3 Linux simulators. Added through cmake/AVX3Common.cmake.

add_custom_target(Common_run_external_make ALL
    COMMAND ${MAKE_EXE} -w -f ${AVX3_ROOT}/Content/Common/GenerateCode.mk all
    PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running code generation Makefile for Common"
)



#Libraries

#Common
set(COMMON_GENERATED_SOURCES
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseAutomaticGearboxDemandSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseGearboxDemandSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseLeadershipSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseOperatingConditionSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/NotificationDatabase.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/SounderNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/SummaryNotificationDatabase.cpp
)
set_source_files_properties(${COMMON_GENERATED_SOURCES} PROPERTIES GENERATED TRUE)
add_library(Common STATIC
     ${AVX3_ROOT}/Content/Common/Source/AbsoluteSensor.cpp
     ${AVX3_ROOT}/Content/Common/Source/AbsoluteSensorBuilder.cpp
     ${AVX3_ROOT}/Content/Common/Source/ADCAxis.cpp
     ${AVX3_ROOT}/Content/Common/Source/ADCInput.cpp
     ${AVX3_ROOT}/Content/Common/Source/AdjustmentData.cpp
     ${AVX3_ROOT}/Content/Common/Source/Adjustments.cpp
     ${AVX3_ROOT}/Content/Common/Source/AdjustmentsBackup.cpp
     ${AVX3_ROOT}/Content/Common/Source/AdjustmentsCache.cpp
     ${AVX3_ROOT}/Content/Common/Source/AdjustmentsOwner.cpp
     ${AVX3_ROOT}/Content/Common/Source/AdvancedControlsLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/AIO.cpp
     ${AVX3_ROOT}/Content/Common/Source/AngularOrthogonalADCAxis.cpp
     ${AVX3_ROOT}/Content/Common/Source/Animator.cpp
     ${AVX3_ROOT}/Content/Common/Source/AutomaticGearboxDemandSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Axis.cpp
     ${AVX3_ROOT}/Content/Common/Source/AxisMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/BackupMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/BatteryStateOfCharge.cpp
     ${AVX3_ROOT}/Content/Common/Source/BurstOnChangeSender.cpp
     ${AVX3_ROOT}/Content/Common/Source/BusStatus.cpp
     ${AVX3_ROOT}/Content/Common/Source/Button.cpp
     ${AVX3_ROOT}/Content/Common/Source/ButtonReceiver.cpp
     ${AVX3_ROOT}/Content/Common/Source/CANTerminator.cpp
     ${AVX3_ROOT}/Content/Common/Source/CommandTask.cpp
     ${AVX3_ROOT}/Content/Common/Source/CommonCommandHandler.cpp
     ${AVX3_ROOT}/Content/Common/Source/ControlLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/ControlPanel.cpp
     ${AVX3_ROOT}/Content/Common/Source/ControlSyncClient.cpp
     ${AVX3_ROOT}/Content/Common/Source/Cyclers.cpp
     ${AVX3_ROOT}/Content/Common/Source/DefaultSynchronisation.cpp
     ${AVX3_ROOT}/Content/Common/Source/DiagnosticItem.cpp
     ${AVX3_ROOT}/Content/Common/Source/DiagnosticsMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/DIO.cpp
     ${AVX3_ROOT}/Content/Common/Source/DiscreteDebouncer.cpp
     ${AVX3_ROOT}/Content/Common/Source/DualPortStatusLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/ElectricalSystemSubCode.cpp
     ${AVX3_ROOT}/Content/Common/Source/ElectionMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/ErrorController.cpp
     ${AVX3_ROOT}/Content/Common/Source/ExtensionFrameFilters.cpp
     ${AVX3_ROOT}/Content/Common/Source/ExternalAxis.cpp
     ${AVX3_ROOT}/Content/Common/Source/ExternalButton.cpp
     ${AVX3_ROOT}/Content/Common/Source/FaultMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/GearboxDemandSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/GearboxLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/GPIOIndicator.cpp
     ${AVX3_ROOT}/Content/Common/Source/GPIOInput.cpp
     ${AVX3_ROOT}/Content/Common/Source/IdleTask-LinuxSimulation.cpp
     ${AVX3_ROOT}/Content/Common/Source/IlluminationManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/IncDecBuffer.cpp
     ${AVX3_ROOT}/Content/Common/Source/Indicator.cpp
     ${AVX3_ROOT}/Content/Common/Source/InputButton.cpp
     ${AVX3_ROOT}/Content/Common/Source/InputSwitch.cpp
     ${AVX3_ROOT}/Content/Common/Source/JetAxesLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/JetSetupController.cpp
     ${AVX3_ROOT}/Content/Common/Source/Job.cpp
     ${AVX3_ROOT}/Content/Common/Source/JobRunner.cpp
     ${AVX3_ROOT}/Content/Common/Source/LabelReporter.cpp
     ${AVX3_ROOT}/Content/Common/Source/LampTester.cpp
     ${AVX3_ROOT}/Content/Common/Source/Leadership.cpp
     ${AVX3_ROOT}/Content/Common/Source/LeadershipManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/LeadershipSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/LinuxMuxManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/MainTask.cpp
     ${AVX3_ROOT}/Content/Common/Source/ManualMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/MaskedErrors.cpp
     ${AVX3_ROOT}/Content/Common/Source/Measurements.cpp
     ${AVX3_ROOT}/Content/Common/Source/MeasurementsBackupManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/Membership.cpp
     ${AVX3_ROOT}/Content/Common/Source/MembershipManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/MuxManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/NegotiatedMultiplexer.cpp
     ${AVX3_ROOT}/Content/Common/Source/Node.cpp
     ${AVX3_ROOT}/Content/Common/Source/NodeIdentity.cpp
     ${AVX3_ROOT}/Content/Common/Source/NotificationController.cpp
     ${AVX3_ROOT}/Content/Common/Source/NotificationDataUtilities.cpp
     ${AVX3_ROOT}/Content/Common/Source/NotificationLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/NotificationScheduler.cpp
     ${AVX3_ROOT}/Content/Common/Source/OperatingConditionManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/OperatingConditionSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Pacemaker.cpp
     ${AVX3_ROOT}/Content/Common/Source/PCH.cpp
     ${AVX3_ROOT}/Content/Common/Source/PerformanceMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/PowerMonitor.cpp
     ${AVX3_ROOT}/Content/Common/Source/PowerSupplyManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/PrivateMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/PropulsionLineIndicationManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/PropulsionLineMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/PWMFlusher.cpp
     ${AVX3_ROOT}/Content/Common/Source/PWMIndicator.cpp
     ${AVX3_ROOT}/Content/Common/Source/RateLimitedSender.cpp
     ${AVX3_ROOT}/Content/Common/Source/RateOfChangeAxis.cpp
     ${AVX3_ROOT}/Content/Common/Source/RatiometricADCAxis.cpp
     ${AVX3_ROOT}/Content/Common/Source/RatiometricSensor.cpp
     ${AVX3_ROOT}/Content/Common/Source/RecordedAddressesReporter.cpp
     ${AVX3_ROOT}/Content/Common/Source/RemoteIlluminationManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/RemoteIndicationManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/RemoteMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/RPMSensor.cpp
     ${AVX3_ROOT}/Content/Common/Source/ScheduledNotification.cpp
     ${AVX3_ROOT}/Content/Common/Source/SettingsModel.cpp
     ${AVX3_ROOT}/Content/Common/Source/Sounder.cpp
     ${AVX3_ROOT}/Content/Common/Source/StatusLamp.cpp
     ${AVX3_ROOT}/Content/Common/Source/SummaryNotificationData.cpp
     ${AVX3_ROOT}/Content/Common/Source/Switch.cpp
     ${AVX3_ROOT}/Content/Common/Source/SystemFaultTracker.cpp
     ${AVX3_ROOT}/Content/Common/Source/SystemMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/SystemModelManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/TimeServer.cpp
     ${AVX3_ROOT}/Content/Common/Source/TrackbarIndicator.cpp
     ${AVX3_ROOT}/Content/Common/Source/TransferRules.cpp
     ${AVX3_ROOT}/Content/Common/Source/Utilities.cpp
     ${AVX3_ROOT}/Content/Common/Source/VesselIdentityManager.cpp
     ${AVX3_ROOT}/Content/Common/Source/VesselIdentityValidator.cpp
     ${AVX3_ROOT}/Content/Common/Source/VesselOrPropulsionLineMembership.cpp
     ${AVX3_ROOT}/Content/Common/Source/VirtualButton.cpp
     ${AVX3_ROOT}/Content/Common/Source/XCPTypeConvert.cpp
     ${AVX3_ROOT}/Content/Common/Source/Watchdog.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseAutomaticGearboxDemandSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseGearboxDemandSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseLeadershipSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/BaseOperatingConditionSTM.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/NotificationDatabase.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/SounderNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/Common/Source/Generated/SummaryNotificationDatabase.cpp
     ${AVX3_ROOT}/Content/Common/Source/Implementations/Win32NodeIdentity.cpp #although this is Win32 I think it means 'Simulation'
)
target_precompile_headers(Common PRIVATE 
     ${AVX3_ROOT}/Content/Common/Interface/PCH.h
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
    SystemModelBase
    XCTypes
)
add_dependencies(Common Common_run_external_make)