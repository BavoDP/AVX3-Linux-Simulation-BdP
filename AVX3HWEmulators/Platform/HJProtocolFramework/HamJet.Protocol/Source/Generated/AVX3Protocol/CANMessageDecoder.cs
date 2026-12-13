/// Class for decoding AVX3 Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/CANMessageDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/AVX3Protocol/CANMessageDecoder.cs -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



using System;
using System.Collections.Generic;
using HamJet.Protocols.BaseProtocol;
using HamJet.Data.Utilities;
using HamJet.Protocols.IPCProtocol;
using ISO11783Protocol = HamJet.Protocols.ISO11783Protocol;

// Types
namespace HamJet.Protocols.AVX3Protocol
{
    public class CANMessageDecoder
    {
        public static IParameterGroup Decode(CANMessage canMessage)
        {

            var frame = new ISO11783Protocol.CANFrame(canMessage.Arbitrator,
                                                      canMessage.Data,
                                                      canMessage.DLC,
                                                      canMessage.TimeStamp);


            IParameterGroup decoded = GetParameterGroup(frame);
            if ( decoded != null )
            {
                if ( decoded.Unpack( new Unpacker(frame.Data ) ) )
                {
                    decoded.TimeStamp = canMessage.TimeStamp;
                }
                else
                {
                    decoded = null;
                }
            }

            return decoded;
        }

        private static IParameterGroup GetParameterGroup(ISO11783Protocol.CANFrame frame)
        {
            IParameterGroup pg;
            switch (frame.PGN)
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
