/// Class for decoding AVX3 Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/AVX3Protocol/PDUDecoder.cs -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



using System;
using System.Collections.Generic;
using HamJet.Protocols.BaseProtocol;
using HamJet.Comms.ISO11783;
using HamJet.Comms;
// Defines

// Types
namespace HamJet.Protocols.AVX3Protocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDControlSync, new DEPRECATEDControlSync() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDPropulsionLineOutput, new DEPRECATEDPropulsionLineOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBackupPropulsionDemand, new BackupPropulsionDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemotePropulsionDemand, new RemotePropulsionDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDPropulsionControlFeedback, new DEPRECATEDPropulsionControlFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDPropulsionIndicationFeedback, new DEPRECATEDPropulsionIndicationFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDJetFeedback, new DEPRECATEDJetFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNControlInput, new ControlInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDRemoteButtonInput, new DEPRECATEDRemoteButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAutopilotInput, new AutopilotInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAutopilotFeedback, new AutopilotFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDRemotePropulsionVectorDemand, new DEPRECATEDRemotePropulsionVectorDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDPropulsionVectorControlFeedback, new DEPRECATEDPropulsionVectorControlFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselVectorControlCapability, new VesselVectorControlCapability() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselVectorFeedback, new VesselVectorFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselControlInput, new VesselControlInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselVelocityFeedback, new VesselVelocityFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselAccelerationFeedback, new VesselAccelerationFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLocalPropulsionDemand, new LocalPropulsionDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLampTest, new LampTest() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNControlSync, new ControlSync() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemoteButtonInput, new RemoteButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNorthEastVelocity, new NorthEastVelocity() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRollPitchYawAngles, new RollPitchYawAngles() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRollPitchYawVelocities, new RollPitchYawVelocities() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGeographicCoordinates, new GeographicCoordinates() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemoteBackupButtonInput, new RemoteBackupButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineOutput, new ElectricMachineOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineFeedback, new ElectricMachineFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionIndicationFeedback, new PropulsionIndicationFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionControlFeedback, new PropulsionControlFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionVectorControlFeedback, new PropulsionVectorControlFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAreaIllumination, new AreaIllumination() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDAlertIndication, new DEPRECATEDAlertIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNIlluminationInput, new IlluminationInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemoteAvailabilityIndication, new RemoteAvailabilityIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLampTestIndication, new LampTestIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAlertIndication, new AlertIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineCounters, new PropulsionLineCounters() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemCounters, new ElectricalSystemCounters() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDLinearPropulsionLineOutput, new DEPRECATEDLinearPropulsionLineOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemoteElectricalSystemDemand, new RemoteElectricalSystemDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLinearJetFeedback, new LinearJetFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselParameterStatus, new VesselParameterStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNOperatorHMIButtonInput, new OperatorHMIButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionControlResponse, new PropulsionControlResponse() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridButtonInput, new HybridButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExternalHybridOutput, new ExternalHybridOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExternalHybridFeedback, new ExternalHybridFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterDemand, new BowThrusterDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterFeedback, new BowThrusterFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterSensorStatus, new BowThrusterSensorStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNFiFiDemand, new FiFiDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSecondaryControlInput, new SecondaryControlInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLinearPropulsionLineOutput, new LinearPropulsionLineOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPowertrainOutput, new PowertrainOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHeartbeat, new Heartbeat() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineStatus, new PropulsionLineStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSDUDisplayStatus, new SDUDisplayStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetOilStatus, new JetOilStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSupplyStatus, new SupplyStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDSystemCredentials, new DEPRECATEDSystemCredentials() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLocalUnitIdentity, new LocalUnitIdentity() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLeadershipStatus, new LeadershipStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDVesselControlStatus, new DEPRECATEDVesselControlStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlsSetpointStatus, new AdvancedControlsSetpointStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGPSStatus, new GPSStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlsLinearRateVesselControllerDetails, new AdvancedControlsLinearRateVesselControllerDetails() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlsAngularRateVesselControllerDetails, new AdvancedControlsAngularRateVesselControllerDetails() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSystemTime, new SystemTime() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselStatus, new VesselStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSystemCredentials, new SystemCredentials() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselControlStatus, new VesselControlStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDEnergyStorageSystemStatus, new DEPRECATEDEnergyStorageSystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemStatus, new ElectricalSystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEnergyStorageSystemStatus, new EnergyStorageSystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPROVISIONALThrottleControllerDetails, new PROVISIONALThrottleControllerDetails() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNParametersBackupStatus, new ParametersBackupStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNIndicatedNotification, new IndicatedNotification() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNFFSStatus, new FFSStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDirectPropulsionControlInputStatus, new DirectPropulsionControlInputStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDirectPropulsionControlOutputStatus, new DirectPropulsionControlOutputStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemotePropulsionVectorDemand, new RemotePropulsionVectorDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricAndHybridButtonInput, new ElectricAndHybridButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridModeLimits, new HybridModeLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPowertrainLimits, new PowertrainLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAlarmReset, new AlarmReset() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemOperation, new ElectricalSystemOperation() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselExtendedDigitalInput, new VesselExtendedDigitalInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBackupButtonInput, new BackupButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineIndication, new PropulsionLineIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDBackupAvailabilityIndication, new DEPRECATEDBackupAvailabilityIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxesIndication, new JetAxesIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDGearboxIndication, new DEPRECATEDGearboxIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBackupAvailabilityIndication, new BackupAvailabilityIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxIndication, new GearboxIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemoteJoystickIndication, new RemoteJoystickIndication() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineExtendedOutput, new PropulsionLineExtendedOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineExtendedDigitalInput, new PropulsionLineExtendedDigitalInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineExtendedAnalogInput, new PropulsionLineExtendedAnalogInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDirectPropulsionControlDemand, new DirectPropulsionControlDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDirectPropulsionControlFeedback, new DirectPropulsionControlFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionControlSync, new PropulsionControlSync() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdjustmentsRecordStatus, new AdjustmentsRecordStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdjustmentsRecordPage, new AdjustmentsRecordPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdjustmentItem, new AdjustmentItem() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNMeasurementsStatus, new MeasurementsStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNUnitContext, new UnitContext() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNStationOverrides, new StationOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNodeFaults, new NodeFaults() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRemoteErrorPage, new RemoteErrorPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDPropulsionLineErrorPage, new DEPRECATEDPropulsionLineErrorPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBackupErrorPage, new BackupErrorPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDNotification, new DEPRECATEDNotification() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDAlarmAcknowledge, new DEPRECATEDAlarmAcknowledge() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATED2Notification, new DEPRECATED2Notification() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATED2AlarmAcknowledge, new DEPRECATED2AlarmAcknowledge() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNUnitStatus, new UnitStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDEPRECATEDElectricalSystemErrorPage, new DEPRECATEDElectricalSystemErrorPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExtendedNodeFaults, new ExtendedNodeFaults() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineErrorPage, new PropulsionLineErrorPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNotification, new Notification() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAlarmAcknowledge, new AlarmAcknowledge() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemErrorPage, new ElectricalSystemErrorPage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSetupCurrentOutput, new JetSetupCurrentOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSetupGearboxOutput, new JetSetupGearboxOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSetupMuxRequest, new SetupMuxRequest() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineSetupThrottleOutput, new PropulsionLineSetupThrottleOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlSetupVelocityInput, new AdvancedControlSetupVelocityInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlSetupThrustInput, new AdvancedControlSetupThrustInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlSetupPositionInput, new AdvancedControlSetupPositionInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlSetupThrustAndYawVelocityInput, new AdvancedControlSetupThrustAndYawVelocityInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThreeAxisControlSetupControlInput, new ThreeAxisControlSetupControlInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRegistration, new Registration() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNUnitReplacementStatus, new UnitReplacementStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRegistrationUpdateData, new RegistrationUpdateData() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSetup, new JetSetup() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemControlOutput, new ElectricalSystemControlOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemParametersOutput, new ElectricalSystemParametersOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSourceDiagnostic, new SourceDiagnostic() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSetupShaftEngagementOutput, new JetSetupShaftEngagementOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDirectPropulsionControlSetup, new DirectPropulsionControlSetup() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemSeriesHybridOutput, new ElectricalSystemSeriesHybridOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShoreChargingInterfaceOverrides, new ShoreChargingInterfaceOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemModuleManualControlOutput, new ElectricalSystemModuleManualControlOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemErrorOverrides, new ElectricalSystemErrorOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxisPosition, new JetAxisPosition() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxisEndStops, new JetAxisEndStops() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxisIDeadband, new JetAxisIDeadband() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetCharacteristics, new JetCharacteristics() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxisResponse, new JetAxisResponse() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxisRamp, new JetAxisRamp() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleRamp, new ThrottleRamp() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselWidePropulsionLineControl, new VesselWidePropulsionLineControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineControl, new PropulsionLineControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxRatios, new GearboxRatios() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleControl, new ThrottleControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxInterface, new GearboxInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxInterlocks, new GearboxInterlocks() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleInterface, new ThrottleInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHydraulicOilLevel, new HydraulicOilLevel() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBearingOilLevel, new BearingOilLevel() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHydraulicOilTemperature, new HydraulicOilTemperature() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBearingOilTemperature, new BearingOilTemperature() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHydraulicOilPressure, new HydraulicOilPressure() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBearingOilPressure, new BearingOilPressure() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCombinedControlSensorInput, new CombinedControlSensorInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetInterface, new JetInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineStateDetection, new PropulsionLineStateDetection() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNStandardControl, new StandardControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThreeAxisControl, new ThreeAxisControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThreeAxisInput, new ThreeAxisInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxControl, new GearboxControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselControl, new VesselControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetOffset, new JetOffset() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEmergencyDisengage, new EmergencyDisengage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSounder, new Sounder() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineRelay, new PropulsionLineRelay() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAutopilotInterface, new AutopilotInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAnalogueOutput, new AnalogueOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLogFiltering, new LogFiltering() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDisplayHMI, new DisplayHMI() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVoyageDataRecorderInterface, new VoyageDataRecorderInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExternalControlAddressing, new ExternalControlAddressing() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControllerInterface, new AdvancedControllerInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControl, new AdvancedControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlVesselThrustEnvelope, new AdvancedControlVesselThrustEnvelope() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlGain, new AdvancedControlGain() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleResponse, new ThrottleResponse() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlJetThrustEnvelope, new AdvancedControlJetThrustEnvelope() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineInterface, new EngineInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionControllerJetAxisSetup, new PropulsionControllerJetAxisSetup() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridPropulsion, new HybridPropulsion() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineStartStop, new EngineStartStop() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridPowerCurve, new HybridPowerCurve() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleLeverCurve, new ThrottleLeverCurve() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEthernetInterface, new EthernetInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalControlSystem, new ElectricalControlSystem() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatterySystemController, new BatterySystemController() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryChargeLevel, new BatteryChargeLevel() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDCLink, new DCLink() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineRPMController, new EngineRPMController() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExternalElectricControlAddressing, new ExternalElectricControlAddressing() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNStaticCavitationProtection, new StaticCavitationProtection() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAuxiliaryClutch, new AuxiliaryClutch() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNInternalCombustionPowertrain, new InternalCombustionPowertrain() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRPMLimits, new RPMLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterInterface, new BowThrusterInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterCurrent, new BowThrusterCurrent() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterControl, new BowThrusterControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterOffset, new BowThrusterOffset() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVectorControlBowThrusterThrustEnvelope, new VectorControlBowThrusterThrustEnvelope() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNxJUInput, new xJUInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShaftBrake, new ShaftBrake() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShoreChargingInterface, new ShoreChargingInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAutomaticGearboxControl, new AutomaticGearboxControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExtendedInputOutput, new ExtendedInputOutput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExtendedAnalogIOConfig, new ExtendedAnalogIOConfig() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNFFSInterface, new FFSInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselFiFiControl, new VesselFiFiControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNFiFiControlSetThrottleControl, new FiFiControlSetThrottleControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDPInterfaceCalibration, new DPInterfaceCalibration() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDPIUIOConfig, new DPIUIOConfig() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemInterface, new ElectricalSystemInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDirectPropulsionControl, new DirectPropulsionControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGensetControl, new GensetControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEHDUAddressing, new EHDUAddressing() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEnergyStorageSystemMonitoring, new EnergyStorageSystemMonitoring() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExternalInterface, new ExternalInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPhysicalProperties, new PhysicalProperties() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdjustmentsRecord, new AdjustmentsRecord() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNParameterFile, new ParameterFile() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRecordedAddresses, new RecordedAddresses() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNodeRecord, new NodeRecord() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNMemberList, new MemberList() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSetupAxisMeasurements, new JetSetupAxisMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSoftwareVersion, new SoftwareVersion() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselIdentity, new VesselIdentity() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineSetupThrottleResponseMeasurements, new EngineSetupThrottleResponseMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselThrustAllocationEnvelope, new VesselThrustAllocationEnvelope() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNMaximumVelocityMeasurements, new MaximumVelocityMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetThrustEnvelope, new JetThrustEnvelope() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThreeAxisControlSwayMeasurements, new ThreeAxisControlSwayMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAxisControllerCoefficients, new AxisControllerCoefficients() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetAxisControllerPositionParameters, new JetAxisControllerPositionParameters() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGPSCharacteristics, new GPSCharacteristics() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThreeAxisControlThrottleMeasurements, new ThreeAxisControlThrottleMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSourceDiagnosticRange, new SourceDiagnosticRange() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNMissingUnitList, new MissingUnitList() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNUnexpectedUnitList, new UnexpectedUnitList() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNMovedUnitList, new MovedUnitList() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNUnitReplacementConfirmationList, new UnitReplacementConfirmationList() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNMemberMap, new MemberMap() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCumulativeRegistrationUpdateData, new CumulativeRegistrationUpdateData() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSupportOperationsSync, new SupportOperationsSync() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselKinematicsMeasurements, new VesselKinematicsMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineThrottleMeasurements, new PropulsionLineThrottleMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselThrottleMeasurements, new VesselThrottleMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineSetupThrottleControllerCoefficients, new EngineSetupThrottleControllerCoefficients() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPropulsionLineSetupAxisMeasurements, new PropulsionLineSetupAxisMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNStaticCavitationProtectionMeasurements, new StaticCavitationProtectionMeasurements() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBowThrusterThrustEnvelope, new BowThrusterThrustEnvelope() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDPInterfaceCalibrationMeasurements, new DPInterfaceCalibrationMeasurements() );
        }

        public static IParameterGroup Decode(PDU pdu)
        {
            IParameterGroup decoded = Decode( pdu.PGN(), pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() );

            if ( decoded != null )
            {
                decoded.TimeStamp = pdu.Timestamp();
            }

            return decoded;
        }

        public static IParameterGroup Decode(uint pgn, SWIGTYPE_p_unsigned_char pdata, uint dataLength)
        {
            IParameterGroup pg = GetParameterGroup(pgn, pdata, dataLength);
            if ( pg != null && pg.Unpack( new SwigUnpacker( pdata, dataLength ) ) )
            {
                return pg;
            }
            return null;
        }

        public static IParameterGroup GetParameterGroup(uint pgn)
        {
            if ( ( PDUDecoder.ParameterGroups != null ) &&
                 ( PDUDecoder.ParameterGroups.ContainsKey( pgn ) ) )
            {
                return PDUDecoder.ParameterGroups[pgn];
            }
            else
            {
                return null;
            }
        }

        private static IParameterGroup GetParameterGroup(uint pgn, SWIGTYPE_p_unsigned_char pdata, uint dataLength)
        {
            IParameterGroup pg;
            switch (pgn)
            {
                case (uint) PGNumber.PGNDEPRECATEDControlSync:
                    pg = new DEPRECATEDControlSync();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDPropulsionLineOutput:
                    pg = new DEPRECATEDPropulsionLineOutput();
                    break;
                case (uint) PGNumber.PGNBackupPropulsionDemand:
                    pg = new BackupPropulsionDemand();
                    break;
                case (uint) PGNumber.PGNRemotePropulsionDemand:
                    pg = new RemotePropulsionDemand();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDPropulsionControlFeedback:
                    pg = new DEPRECATEDPropulsionControlFeedback();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDPropulsionIndicationFeedback:
                    pg = new DEPRECATEDPropulsionIndicationFeedback();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDJetFeedback:
                    pg = new DEPRECATEDJetFeedback();
                    break;
                case (uint) PGNumber.PGNControlInput:
                    pg = new ControlInput();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDRemoteButtonInput:
                    pg = new DEPRECATEDRemoteButtonInput();
                    break;
                case (uint) PGNumber.PGNAutopilotInput:
                    pg = new AutopilotInput();
                    break;
                case (uint) PGNumber.PGNAutopilotFeedback:
                    pg = new AutopilotFeedback();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDRemotePropulsionVectorDemand:
                    pg = new DEPRECATEDRemotePropulsionVectorDemand();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDPropulsionVectorControlFeedback:
                    pg = new DEPRECATEDPropulsionVectorControlFeedback();
                    break;
                case (uint) PGNumber.PGNVesselVectorControlCapability:
                    pg = new VesselVectorControlCapability();
                    break;
                case (uint) PGNumber.PGNVesselVectorFeedback:
                    pg = new VesselVectorFeedback();
                    break;
                case (uint) PGNumber.PGNVesselControlInput:
                    pg = new VesselControlInput();
                    break;
                case (uint) PGNumber.PGNVesselVelocityFeedback:
                    pg = new VesselVelocityFeedback();
                    break;
                case (uint) PGNumber.PGNVesselAccelerationFeedback:
                    pg = new VesselAccelerationFeedback();
                    break;
                case (uint) PGNumber.PGNLocalPropulsionDemand:
                    pg = new LocalPropulsionDemand();
                    break;
                case (uint) PGNumber.PGNLampTest:
                    pg = new LampTest();
                    break;
                case (uint) PGNumber.PGNControlSync:
                    pg = new ControlSync();
                    break;
                case (uint) PGNumber.PGNRemoteButtonInput:
                    pg = new RemoteButtonInput();
                    break;
                case (uint) PGNumber.PGNNorthEastVelocity:
                    pg = new NorthEastVelocity();
                    break;
                case (uint) PGNumber.PGNRollPitchYawAngles:
                    pg = new RollPitchYawAngles();
                    break;
                case (uint) PGNumber.PGNRollPitchYawVelocities:
                    pg = new RollPitchYawVelocities();
                    break;
                case (uint) PGNumber.PGNGeographicCoordinates:
                    pg = new GeographicCoordinates();
                    break;
                case (uint) PGNumber.PGNRemoteBackupButtonInput:
                    pg = new RemoteBackupButtonInput();
                    break;
                case (uint) PGNumber.PGNElectricMachineOutput:
                    pg = new ElectricMachineOutput();
                    break;
                case (uint) PGNumber.PGNElectricMachineFeedback:
                    pg = new ElectricMachineFeedback();
                    break;
                case (uint) PGNumber.PGNPropulsionIndicationFeedback:
                    pg = new PropulsionIndicationFeedback();
                    break;
                case (uint) PGNumber.PGNPropulsionControlFeedback:
                    pg = new PropulsionControlFeedback();
                    break;
                case (uint) PGNumber.PGNPropulsionVectorControlFeedback:
                    pg = new PropulsionVectorControlFeedback();
                    break;
                case (uint) PGNumber.PGNAreaIllumination:
                    pg = new AreaIllumination();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDAlertIndication:
                    pg = new DEPRECATEDAlertIndication();
                    break;
                case (uint) PGNumber.PGNIlluminationInput:
                    pg = new IlluminationInput();
                    break;
                case (uint) PGNumber.PGNRemoteAvailabilityIndication:
                    pg = new RemoteAvailabilityIndication();
                    break;
                case (uint) PGNumber.PGNLampTestIndication:
                    pg = new LampTestIndication();
                    break;
                case (uint) PGNumber.PGNAlertIndication:
                    pg = new AlertIndication();
                    break;
                case (uint) PGNumber.PGNPropulsionLineCounters:
                    pg = new PropulsionLineCounters();
                    break;
                case (uint) PGNumber.PGNElectricalSystemCounters:
                    pg = new ElectricalSystemCounters();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDLinearPropulsionLineOutput:
                    pg = new DEPRECATEDLinearPropulsionLineOutput();
                    break;
                case (uint) PGNumber.PGNRemoteElectricalSystemDemand:
                    pg = new RemoteElectricalSystemDemand();
                    break;
                case (uint) PGNumber.PGNLinearJetFeedback:
                    pg = new LinearJetFeedback();
                    break;
                case (uint) PGNumber.PGNVesselParameterStatus:
                    pg = new VesselParameterStatus();
                    break;
                case (uint) PGNumber.PGNOperatorHMIButtonInput:
                    pg = new OperatorHMIButtonInput();
                    break;
                case (uint) PGNumber.PGNPropulsionControlResponse:
                    pg = new PropulsionControlResponse();
                    break;
                case (uint) PGNumber.PGNHybridButtonInput:
                    pg = new HybridButtonInput();
                    break;
                case (uint) PGNumber.PGNExternalHybridOutput:
                    pg = new ExternalHybridOutput();
                    break;
                case (uint) PGNumber.PGNExternalHybridFeedback:
                    pg = new ExternalHybridFeedback();
                    break;
                case (uint) PGNumber.PGNBowThrusterDemand:
                    pg = new BowThrusterDemand();
                    break;
                case (uint) PGNumber.PGNBowThrusterFeedback:
                    pg = new BowThrusterFeedback();
                    break;
                case (uint) PGNumber.PGNBowThrusterSensorStatus:
                    pg = new BowThrusterSensorStatus();
                    break;
                case (uint) PGNumber.PGNFiFiDemand:
                    pg = new FiFiDemand();
                    break;
                case (uint) PGNumber.PGNSecondaryControlInput:
                    pg = new SecondaryControlInput();
                    break;
                case (uint) PGNumber.PGNLinearPropulsionLineOutput:
                    pg = new LinearPropulsionLineOutput();
                    break;
                case (uint) PGNumber.PGNPowertrainOutput:
                    pg = new PowertrainOutput();
                    break;
                case (uint) PGNumber.PGNHeartbeat:
                    pg = new Heartbeat();
                    break;
                case (uint) PGNumber.PGNPropulsionLineStatus:
                    pg = new PropulsionLineStatus();
                    break;
                case (uint) PGNumber.PGNSDUDisplayStatus:
                    pg = new SDUDisplayStatus();
                    break;
                case (uint) PGNumber.PGNJetOilStatus:
                    pg = new JetOilStatus();
                    break;
                case (uint) PGNumber.PGNSupplyStatus:
                    pg = new SupplyStatus();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDSystemCredentials:
                    pg = new DEPRECATEDSystemCredentials();
                    break;
                case (uint) PGNumber.PGNLocalUnitIdentity:
                    pg = new LocalUnitIdentity();
                    break;
                case (uint) PGNumber.PGNLeadershipStatus:
                    pg = new LeadershipStatus();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDVesselControlStatus:
                    pg = new DEPRECATEDVesselControlStatus();
                    break;
                case (uint) PGNumber.PGNAdvancedControlsSetpointStatus:
                    pg = new AdvancedControlsSetpointStatus();
                    break;
                case (uint) PGNumber.PGNGPSStatus:
                    pg = new GPSStatus();
                    break;
                case (uint) PGNumber.PGNAdvancedControlsLinearRateVesselControllerDetails:
                    pg = new AdvancedControlsLinearRateVesselControllerDetails();
                    break;
                case (uint) PGNumber.PGNAdvancedControlsAngularRateVesselControllerDetails:
                    pg = new AdvancedControlsAngularRateVesselControllerDetails();
                    break;
                case (uint) PGNumber.PGNSystemTime:
                    pg = new SystemTime();
                    break;
                case (uint) PGNumber.PGNVesselStatus:
                    pg = new VesselStatus();
                    break;
                case (uint) PGNumber.PGNSystemCredentials:
                    pg = new SystemCredentials();
                    break;
                case (uint) PGNumber.PGNVesselControlStatus:
                    pg = new VesselControlStatus();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDEnergyStorageSystemStatus:
                    pg = new DEPRECATEDEnergyStorageSystemStatus();
                    break;
                case (uint) PGNumber.PGNElectricalSystemStatus:
                    pg = new ElectricalSystemStatus();
                    break;
                case (uint) PGNumber.PGNEnergyStorageSystemStatus:
                    pg = new EnergyStorageSystemStatus();
                    break;
                case (uint) PGNumber.PGNPROVISIONALThrottleControllerDetails:
                    pg = new PROVISIONALThrottleControllerDetails();
                    break;
                case (uint) PGNumber.PGNParametersBackupStatus:
                    pg = new ParametersBackupStatus();
                    break;
                case (uint) PGNumber.PGNIndicatedNotification:
                    pg = new IndicatedNotification();
                    break;
                case (uint) PGNumber.PGNFFSStatus:
                    pg = new FFSStatus();
                    break;
                case (uint) PGNumber.PGNDirectPropulsionControlInputStatus:
                    pg = new DirectPropulsionControlInputStatus();
                    break;
                case (uint) PGNumber.PGNDirectPropulsionControlOutputStatus:
                    pg = new DirectPropulsionControlOutputStatus();
                    break;
                case (uint) PGNumber.PGNRemotePropulsionVectorDemand:
                    pg = new RemotePropulsionVectorDemand();
                    break;
                case (uint) PGNumber.PGNElectricAndHybridButtonInput:
                    pg = new ElectricAndHybridButtonInput();
                    break;
                case (uint) PGNumber.PGNHybridModeLimits:
                    pg = new HybridModeLimits();
                    break;
                case (uint) PGNumber.PGNPowertrainLimits:
                    pg = new PowertrainLimits();
                    break;
                case (uint) PGNumber.PGNAlarmReset:
                    pg = new AlarmReset();
                    break;
                case (uint) PGNumber.PGNElectricalSystemOperation:
                    pg = new ElectricalSystemOperation();
                    break;
                case (uint) PGNumber.PGNVesselExtendedDigitalInput:
                    pg = new VesselExtendedDigitalInput();
                    break;
                case (uint) PGNumber.PGNBackupButtonInput:
                    pg = new BackupButtonInput();
                    break;
                case (uint) PGNumber.PGNPropulsionLineIndication:
                    pg = new PropulsionLineIndication();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDBackupAvailabilityIndication:
                    pg = new DEPRECATEDBackupAvailabilityIndication();
                    break;
                case (uint) PGNumber.PGNJetAxesIndication:
                    pg = new JetAxesIndication();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDGearboxIndication:
                    pg = new DEPRECATEDGearboxIndication();
                    break;
                case (uint) PGNumber.PGNBackupAvailabilityIndication:
                    pg = new BackupAvailabilityIndication();
                    break;
                case (uint) PGNumber.PGNGearboxIndication:
                    pg = new GearboxIndication();
                    break;
                case (uint) PGNumber.PGNRemoteJoystickIndication:
                    pg = new RemoteJoystickIndication();
                    break;
                case (uint) PGNumber.PGNPropulsionLineExtendedOutput:
                    pg = new PropulsionLineExtendedOutput();
                    break;
                case (uint) PGNumber.PGNPropulsionLineExtendedDigitalInput:
                    pg = new PropulsionLineExtendedDigitalInput();
                    break;
                case (uint) PGNumber.PGNPropulsionLineExtendedAnalogInput:
                    pg = new PropulsionLineExtendedAnalogInput();
                    break;
                case (uint) PGNumber.PGNDirectPropulsionControlDemand:
                    pg = new DirectPropulsionControlDemand();
                    break;
                case (uint) PGNumber.PGNDirectPropulsionControlFeedback:
                    pg = new DirectPropulsionControlFeedback();
                    break;
                case (uint) PGNumber.PGNPropulsionControlSync:
                    pg = new PropulsionControlSync();
                    break;
                case (uint) PGNumber.PGNAdjustmentsRecordStatus:
                    pg = new AdjustmentsRecordStatus();
                    break;
                case (uint) PGNumber.PGNAdjustmentsRecordPage:
                    pg = new AdjustmentsRecordPage();
                    break;
                case (uint) PGNumber.PGNAdjustmentItem:
                    pg = new AdjustmentItem();
                    break;
                case (uint) PGNumber.PGNMeasurementsStatus:
                    pg = new MeasurementsStatus();
                    break;
                case (uint) PGNumber.PGNUnitContext:
                    pg = new UnitContext();
                    break;
                case (uint) PGNumber.PGNStationOverrides:
                    pg = new StationOverrides();
                    break;
                case (uint) PGNumber.PGNNodeFaults:
                    pg = new NodeFaults();
                    break;
                case (uint) PGNumber.PGNRemoteErrorPage:
                    pg = new RemoteErrorPage();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDPropulsionLineErrorPage:
                    pg = new DEPRECATEDPropulsionLineErrorPage();
                    break;
                case (uint) PGNumber.PGNBackupErrorPage:
                    pg = new BackupErrorPage();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDNotification:
                    pg = new DEPRECATEDNotification();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDAlarmAcknowledge:
                    pg = new DEPRECATEDAlarmAcknowledge();
                    break;
                case (uint) PGNumber.PGNDEPRECATED2Notification:
                    pg = new DEPRECATED2Notification();
                    break;
                case (uint) PGNumber.PGNDEPRECATED2AlarmAcknowledge:
                    pg = new DEPRECATED2AlarmAcknowledge();
                    break;
                case (uint) PGNumber.PGNUnitStatus:
                    pg = new UnitStatus();
                    break;
                case (uint) PGNumber.PGNDEPRECATEDElectricalSystemErrorPage:
                    pg = new DEPRECATEDElectricalSystemErrorPage();
                    break;
                case (uint) PGNumber.PGNExtendedNodeFaults:
                    pg = new ExtendedNodeFaults();
                    break;
                case (uint) PGNumber.PGNPropulsionLineErrorPage:
                    pg = new PropulsionLineErrorPage();
                    break;
                case (uint) PGNumber.PGNNotification:
                    pg = new Notification();
                    break;
                case (uint) PGNumber.PGNAlarmAcknowledge:
                    pg = new AlarmAcknowledge();
                    break;
                case (uint) PGNumber.PGNElectricalSystemErrorPage:
                    pg = new ElectricalSystemErrorPage();
                    break;
                case (uint) PGNumber.PGNJetSetupCurrentOutput:
                    pg = new JetSetupCurrentOutput();
                    break;
                case (uint) PGNumber.PGNJetSetupGearboxOutput:
                    pg = new JetSetupGearboxOutput();
                    break;
                case (uint) PGNumber.PGNSetupMuxRequest:
                    pg = new SetupMuxRequest();
                    break;
                case (uint) PGNumber.PGNPropulsionLineSetupThrottleOutput:
                    pg = new PropulsionLineSetupThrottleOutput();
                    break;
                case (uint) PGNumber.PGNAdvancedControlSetupVelocityInput:
                    pg = new AdvancedControlSetupVelocityInput();
                    break;
                case (uint) PGNumber.PGNAdvancedControlSetupThrustInput:
                    pg = new AdvancedControlSetupThrustInput();
                    break;
                case (uint) PGNumber.PGNAdvancedControlSetupPositionInput:
                    pg = new AdvancedControlSetupPositionInput();
                    break;
                case (uint) PGNumber.PGNAdvancedControlSetupThrustAndYawVelocityInput:
                    pg = new AdvancedControlSetupThrustAndYawVelocityInput();
                    break;
                case (uint) PGNumber.PGNThreeAxisControlSetupControlInput:
                    pg = new ThreeAxisControlSetupControlInput();
                    break;
                case (uint) PGNumber.PGNRegistration:
                    pg = new Registration();
                    break;
                case (uint) PGNumber.PGNUnitReplacementStatus:
                    pg = new UnitReplacementStatus();
                    break;
                case (uint) PGNumber.PGNRegistrationUpdateData:
                    pg = new RegistrationUpdateData();
                    break;
                case (uint) PGNumber.PGNJetSetup:
                    pg = new JetSetup();
                    break;
                case (uint) PGNumber.PGNElectricalSystemControlOutput:
                    pg = new ElectricalSystemControlOutput();
                    break;
                case (uint) PGNumber.PGNElectricalSystemParametersOutput:
                    pg = new ElectricalSystemParametersOutput();
                    break;
                case (uint) PGNumber.PGNSourceDiagnostic:
                    pg = new SourceDiagnostic();
                    break;
                case (uint) PGNumber.PGNJetSetupShaftEngagementOutput:
                    pg = new JetSetupShaftEngagementOutput();
                    break;
                case (uint) PGNumber.PGNDirectPropulsionControlSetup:
                    pg = new DirectPropulsionControlSetup();
                    break;
                case (uint) PGNumber.PGNElectricalSystemSeriesHybridOutput:
                    pg = new ElectricalSystemSeriesHybridOutput();
                    break;
                case (uint) PGNumber.PGNShoreChargingInterfaceOverrides:
                    pg = new ShoreChargingInterfaceOverrides();
                    break;
                case (uint) PGNumber.PGNElectricalSystemModuleManualControlOutput:
                    pg = new ElectricalSystemModuleManualControlOutput();
                    break;
                case (uint) PGNumber.PGNElectricalSystemErrorOverrides:
                    pg = new ElectricalSystemErrorOverrides();
                    break;
                case (uint) PGNumber.PGNJetAxisPosition:
                    pg = new JetAxisPosition();
                    break;
                case (uint) PGNumber.PGNJetAxisEndStops:
                    pg = new JetAxisEndStops();
                    break;
                case (uint) PGNumber.PGNJetAxisIDeadband:
                    pg = new JetAxisIDeadband();
                    break;
                case (uint) PGNumber.PGNJetCharacteristics:
                    pg = new JetCharacteristics();
                    break;
                case (uint) PGNumber.PGNJetAxisResponse:
                    pg = new JetAxisResponse();
                    break;
                case (uint) PGNumber.PGNJetAxisRamp:
                    pg = new JetAxisRamp();
                    break;
                case (uint) PGNumber.PGNThrottleRamp:
                    pg = new ThrottleRamp();
                    break;
                case (uint) PGNumber.PGNVesselWidePropulsionLineControl:
                    pg = new VesselWidePropulsionLineControl();
                    break;
                case (uint) PGNumber.PGNPropulsionLineControl:
                    pg = new PropulsionLineControl();
                    break;
                case (uint) PGNumber.PGNGearboxRatios:
                    pg = new GearboxRatios();
                    break;
                case (uint) PGNumber.PGNThrottleControl:
                    pg = new ThrottleControl();
                    break;
                case (uint) PGNumber.PGNGearboxInterface:
                    pg = new GearboxInterface();
                    break;
                case (uint) PGNumber.PGNGearboxInterlocks:
                    pg = new GearboxInterlocks();
                    break;
                case (uint) PGNumber.PGNThrottleInterface:
                    pg = new ThrottleInterface();
                    break;
                case (uint) PGNumber.PGNHydraulicOilLevel:
                    pg = new HydraulicOilLevel();
                    break;
                case (uint) PGNumber.PGNBearingOilLevel:
                    pg = new BearingOilLevel();
                    break;
                case (uint) PGNumber.PGNHydraulicOilTemperature:
                    pg = new HydraulicOilTemperature();
                    break;
                case (uint) PGNumber.PGNBearingOilTemperature:
                    pg = new BearingOilTemperature();
                    break;
                case (uint) PGNumber.PGNHydraulicOilPressure:
                    pg = new HydraulicOilPressure();
                    break;
                case (uint) PGNumber.PGNBearingOilPressure:
                    pg = new BearingOilPressure();
                    break;
                case (uint) PGNumber.PGNCombinedControlSensorInput:
                    pg = new CombinedControlSensorInput();
                    break;
                case (uint) PGNumber.PGNJetInterface:
                    pg = new JetInterface();
                    break;
                case (uint) PGNumber.PGNPropulsionLineStateDetection:
                    pg = new PropulsionLineStateDetection();
                    break;
                case (uint) PGNumber.PGNStandardControl:
                    pg = new StandardControl();
                    break;
                case (uint) PGNumber.PGNThreeAxisControl:
                    pg = new ThreeAxisControl();
                    break;
                case (uint) PGNumber.PGNThreeAxisInput:
                    pg = new ThreeAxisInput();
                    break;
                case (uint) PGNumber.PGNGearboxControl:
                    pg = new GearboxControl();
                    break;
                case (uint) PGNumber.PGNVesselControl:
                    pg = new VesselControl();
                    break;
                case (uint) PGNumber.PGNJetOffset:
                    pg = new JetOffset();
                    break;
                case (uint) PGNumber.PGNEmergencyDisengage:
                    pg = new EmergencyDisengage();
                    break;
                case (uint) PGNumber.PGNSounder:
                    pg = new Sounder();
                    break;
                case (uint) PGNumber.PGNPropulsionLineRelay:
                    pg = new PropulsionLineRelay();
                    break;
                case (uint) PGNumber.PGNAutopilotInterface:
                    pg = new AutopilotInterface();
                    break;
                case (uint) PGNumber.PGNAnalogueOutput:
                    pg = new AnalogueOutput();
                    break;
                case (uint) PGNumber.PGNLogFiltering:
                    pg = new LogFiltering();
                    break;
                case (uint) PGNumber.PGNDisplayHMI:
                    pg = new DisplayHMI();
                    break;
                case (uint) PGNumber.PGNVoyageDataRecorderInterface:
                    pg = new VoyageDataRecorderInterface();
                    break;
                case (uint) PGNumber.PGNExternalControlAddressing:
                    pg = new ExternalControlAddressing();
                    break;
                case (uint) PGNumber.PGNAdvancedControllerInterface:
                    pg = new AdvancedControllerInterface();
                    break;
                case (uint) PGNumber.PGNAdvancedControl:
                    pg = new AdvancedControl();
                    break;
                case (uint) PGNumber.PGNAdvancedControlVesselThrustEnvelope:
                    pg = new AdvancedControlVesselThrustEnvelope();
                    break;
                case (uint) PGNumber.PGNAdvancedControlGain:
                    pg = new AdvancedControlGain();
                    break;
                case (uint) PGNumber.PGNThrottleResponse:
                    pg = new ThrottleResponse();
                    break;
                case (uint) PGNumber.PGNAdvancedControlJetThrustEnvelope:
                    pg = new AdvancedControlJetThrustEnvelope();
                    break;
                case (uint) PGNumber.PGNEngineInterface:
                    pg = new EngineInterface();
                    break;
                case (uint) PGNumber.PGNPropulsionControllerJetAxisSetup:
                    pg = new PropulsionControllerJetAxisSetup();
                    break;
                case (uint) PGNumber.PGNHybridPropulsion:
                    pg = new HybridPropulsion();
                    break;
                case (uint) PGNumber.PGNEngineStartStop:
                    pg = new EngineStartStop();
                    break;
                case (uint) PGNumber.PGNHybridPowerCurve:
                    pg = new HybridPowerCurve();
                    break;
                case (uint) PGNumber.PGNThrottleLeverCurve:
                    pg = new ThrottleLeverCurve();
                    break;
                case (uint) PGNumber.PGNEthernetInterface:
                    pg = new EthernetInterface();
                    break;
                case (uint) PGNumber.PGNElectricalControlSystem:
                    pg = new ElectricalControlSystem();
                    break;
                case (uint) PGNumber.PGNBatterySystemController:
                    pg = new BatterySystemController();
                    break;
                case (uint) PGNumber.PGNBatteryChargeLevel:
                    pg = new BatteryChargeLevel();
                    break;
                case (uint) PGNumber.PGNDCLink:
                    pg = new DCLink();
                    break;
                case (uint) PGNumber.PGNEngineRPMController:
                    pg = new EngineRPMController();
                    break;
                case (uint) PGNumber.PGNExternalElectricControlAddressing:
                    pg = new ExternalElectricControlAddressing();
                    break;
                case (uint) PGNumber.PGNStaticCavitationProtection:
                    pg = new StaticCavitationProtection();
                    break;
                case (uint) PGNumber.PGNAuxiliaryClutch:
                    pg = new AuxiliaryClutch();
                    break;
                case (uint) PGNumber.PGNInternalCombustionPowertrain:
                    pg = new InternalCombustionPowertrain();
                    break;
                case (uint) PGNumber.PGNRPMLimits:
                    pg = new RPMLimits();
                    break;
                case (uint) PGNumber.PGNBowThrusterInterface:
                    pg = new BowThrusterInterface();
                    break;
                case (uint) PGNumber.PGNBowThrusterCurrent:
                    pg = new BowThrusterCurrent();
                    break;
                case (uint) PGNumber.PGNBowThrusterControl:
                    pg = new BowThrusterControl();
                    break;
                case (uint) PGNumber.PGNBowThrusterOffset:
                    pg = new BowThrusterOffset();
                    break;
                case (uint) PGNumber.PGNVectorControlBowThrusterThrustEnvelope:
                    pg = new VectorControlBowThrusterThrustEnvelope();
                    break;
                case (uint) PGNumber.PGNxJUInput:
                    pg = new xJUInput();
                    break;
                case (uint) PGNumber.PGNShaftBrake:
                    pg = new ShaftBrake();
                    break;
                case (uint) PGNumber.PGNShoreChargingInterface:
                    pg = new ShoreChargingInterface();
                    break;
                case (uint) PGNumber.PGNAutomaticGearboxControl:
                    pg = new AutomaticGearboxControl();
                    break;
                case (uint) PGNumber.PGNExtendedInputOutput:
                    pg = new ExtendedInputOutput();
                    break;
                case (uint) PGNumber.PGNExtendedAnalogIOConfig:
                    pg = new ExtendedAnalogIOConfig();
                    break;
                case (uint) PGNumber.PGNFFSInterface:
                    pg = new FFSInterface();
                    break;
                case (uint) PGNumber.PGNVesselFiFiControl:
                    pg = new VesselFiFiControl();
                    break;
                case (uint) PGNumber.PGNFiFiControlSetThrottleControl:
                    pg = new FiFiControlSetThrottleControl();
                    break;
                case (uint) PGNumber.PGNDPInterfaceCalibration:
                    pg = new DPInterfaceCalibration();
                    break;
                case (uint) PGNumber.PGNDPIUIOConfig:
                    pg = new DPIUIOConfig();
                    break;
                case (uint) PGNumber.PGNElectricalSystemInterface:
                    pg = new ElectricalSystemInterface();
                    break;
                case (uint) PGNumber.PGNDirectPropulsionControl:
                    pg = new DirectPropulsionControl();
                    break;
                case (uint) PGNumber.PGNGensetControl:
                    pg = new GensetControl();
                    break;
                case (uint) PGNumber.PGNEHDUAddressing:
                    pg = new EHDUAddressing();
                    break;
                case (uint) PGNumber.PGNEnergyStorageSystemMonitoring:
                    pg = new EnergyStorageSystemMonitoring();
                    break;
                case (uint) PGNumber.PGNExternalInterface:
                    pg = new ExternalInterface();
                    break;
                case (uint) PGNumber.PGNPhysicalProperties:
                    pg = new PhysicalProperties();
                    break;
                case (uint) PGNumber.PGNAdjustmentsRecord:
                    pg = new AdjustmentsRecord();
                    break;
                case (uint) PGNumber.PGNParameterFile:
                    pg = new ParameterFile();
                    break;
                case (uint) PGNumber.PGNRecordedAddresses:
                    pg = new RecordedAddresses();
                    break;
                case (uint) PGNumber.PGNNodeRecord:
                    pg = new NodeRecord();
                    break;
                case (uint) PGNumber.PGNMemberList:
                    pg = new MemberList();
                    break;
                case (uint) PGNumber.PGNJetSetupAxisMeasurements:
                    pg = new JetSetupAxisMeasurements();
                    break;
                case (uint) PGNumber.PGNSoftwareVersion:
                    pg = new SoftwareVersion();
                    break;
                case (uint) PGNumber.PGNVesselIdentity:
                    pg = new VesselIdentity();
                    break;
                case (uint) PGNumber.PGNEngineSetupThrottleResponseMeasurements:
                    pg = new EngineSetupThrottleResponseMeasurements();
                    break;
                case (uint) PGNumber.PGNVesselThrustAllocationEnvelope:
                    pg = new VesselThrustAllocationEnvelope();
                    break;
                case (uint) PGNumber.PGNMaximumVelocityMeasurements:
                    pg = new MaximumVelocityMeasurements();
                    break;
                case (uint) PGNumber.PGNJetThrustEnvelope:
                    pg = new JetThrustEnvelope();
                    break;
                case (uint) PGNumber.PGNThreeAxisControlSwayMeasurements:
                    pg = new ThreeAxisControlSwayMeasurements();
                    break;
                case (uint) PGNumber.PGNAxisControllerCoefficients:
                    pg = new AxisControllerCoefficients();
                    break;
                case (uint) PGNumber.PGNJetAxisControllerPositionParameters:
                    pg = new JetAxisControllerPositionParameters();
                    break;
                case (uint) PGNumber.PGNGPSCharacteristics:
                    pg = new GPSCharacteristics();
                    break;
                case (uint) PGNumber.PGNThreeAxisControlThrottleMeasurements:
                    pg = new ThreeAxisControlThrottleMeasurements();
                    break;
                case (uint) PGNumber.PGNSourceDiagnosticRange:
                    pg = new SourceDiagnosticRange();
                    break;
                case (uint) PGNumber.PGNMissingUnitList:
                    pg = new MissingUnitList();
                    break;
                case (uint) PGNumber.PGNUnexpectedUnitList:
                    pg = new UnexpectedUnitList();
                    break;
                case (uint) PGNumber.PGNMovedUnitList:
                    pg = new MovedUnitList();
                    break;
                case (uint) PGNumber.PGNUnitReplacementConfirmationList:
                    pg = new UnitReplacementConfirmationList();
                    break;
                case (uint) PGNumber.PGNMemberMap:
                    pg = new MemberMap();
                    break;
                case (uint) PGNumber.PGNCumulativeRegistrationUpdateData:
                    pg = new CumulativeRegistrationUpdateData();
                    break;
                case (uint) PGNumber.PGNSupportOperationsSync:
                    pg = new SupportOperationsSync();
                    break;
                case (uint) PGNumber.PGNVesselKinematicsMeasurements:
                    pg = new VesselKinematicsMeasurements();
                    break;
                case (uint) PGNumber.PGNPropulsionLineThrottleMeasurements:
                    pg = new PropulsionLineThrottleMeasurements();
                    break;
                case (uint) PGNumber.PGNVesselThrottleMeasurements:
                    pg = new VesselThrottleMeasurements();
                    break;
                case (uint) PGNumber.PGNEngineSetupThrottleControllerCoefficients:
                    pg = new EngineSetupThrottleControllerCoefficients();
                    break;
                case (uint) PGNumber.PGNPropulsionLineSetupAxisMeasurements:
                    pg = new PropulsionLineSetupAxisMeasurements();
                    break;
                case (uint) PGNumber.PGNStaticCavitationProtectionMeasurements:
                    pg = new StaticCavitationProtectionMeasurements();
                    break;
                case (uint) PGNumber.PGNBowThrusterThrustEnvelope:
                    pg = new BowThrusterThrustEnvelope();
                    break;
                case (uint) PGNumber.PGNDPInterfaceCalibrationMeasurements:
                    pg = new DPInterfaceCalibrationMeasurements();
                    break;
                default:
                    // Don't understand this PGN - return null
                    // It may belong to a different protocol
                    pg = null;
                    break;
            }

            return pg;
        }

    }
}
