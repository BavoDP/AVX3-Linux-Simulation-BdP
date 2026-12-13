/// Class for decoding XC Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/XCProtocol/PDUDecoder.cs -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.XCProtocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNSystemStatus, new SystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNExternalControlInterface, new ExternalControlInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAutopilotStatus, new AutopilotStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNWaterjetSteeringStatus, new WaterjetSteeringStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNWaterjetReverseStatus, new WaterjetReverseStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrustBearing, new ThrustBearing() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHydraulicPowerUnit, new HydraulicPowerUnit() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNWaterjetControllerStatus, new WaterjetControllerStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNTransmissionStatus, new TransmissionStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShaftStatus, new ShaftStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineStatus, new EngineStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineControllerStatus, new EngineControllerStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSupplyStatus, new SupplyStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAlarm, new Alarm() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAlarmText, new AlarmText() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNWaterjetSteeringDemand, new WaterjetSteeringDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNWaterjetReverseDemand, new WaterjetReverseDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineDemand, new EngineDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNIdleRPMDemand, new IdleRPMDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselThrustDemand, new VesselThrustDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNTransmissionDemand, new TransmissionDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNTransferDemand, new TransferDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAlarmAcknowledge, new AlarmAcknowledge() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNControlSetFeedback, new ControlSetFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlStatus, new AdvancedControlStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlErrors, new AdvancedControlErrors() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlGPSDynamics, new AdvancedControlGPSDynamics() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlGPSPositionAndAccuracy, new AdvancedControlGPSPositionAndAccuracy() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAdvancedControlDemand, new AdvancedControlDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselHeadingAndVelocityStatus, new VesselHeadingAndVelocityStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselHeadingAndVelocityDemand, new VesselHeadingAndVelocityDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselHeadingAndSurgeThrustDemand, new VesselHeadingAndSurgeThrustDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselYawThrustAndVelocityDemand, new VesselYawThrustAndVelocityDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineDemand, new ElectricMachineDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineFeedback, new ElectricMachineFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalSystemFaults, new ElectricalSystemFaults() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricPropulsionFaults, new ElectricPropulsionFaults() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEnergyStorageSystemStatus, new EnergyStorageSystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineDemandFlagBased, new ElectricMachineDemandFlagBased() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineFeedbackFlagBased, new ElectricMachineFeedbackFlagBased() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDCLinkStatus, new DCLinkStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGensetStatus, new GensetStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGensetEngineStatus, new GensetEngineStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGensetElectricMachineStatus, new GensetElectricMachineStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatterySystemStatus, new BatterySystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatterySystemPowerStatus, new BatterySystemPowerStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatterySystemEnvironmentStatus, new BatterySystemEnvironmentStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryStringGroupStatus, new BatteryStringGroupStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryStringGroupFilterStatus, new BatteryStringGroupFilterStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryStringStatus, new BatteryStringStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryStringElectricalStatus, new BatteryStringElectricalStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryCellVoltages, new BatteryCellVoltages() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryCellStatus, new BatteryCellStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHouseLoadStatus, new HouseLoadStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHouseLoadFeedback, new HouseLoadFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHouseLoadTransformerStatus, new HouseLoadTransformerStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShoreChargingSystemStatus, new ShoreChargingSystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShoreChargingInletStatus, new ShoreChargingInletStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShoreChargingInletElectricalStatus, new ShoreChargingInletElectricalStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNShoreChargingInletTemperatureStatus, new ShoreChargingInletTemperatureStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricConverterStatus, new ElectricConverterStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHighVoltagePowerSystemStatus, new HighVoltagePowerSystemStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridPowertrainDemand, new HybridPowertrainDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridPowertrainStatus, new HybridPowertrainStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridPowertrainModeLimits, new HybridPowertrainModeLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHybridPowertrainLimits, new HybridPowertrainLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineStatus, new ElectricMachineStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineTemperatures, new ElectricMachineTemperatures() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricRangeFeedback, new ElectricRangeFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricAndHybridVesselStatus, new ElectricAndHybridVesselStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricAndHybridButtonInput, new ElectricAndHybridButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNOperatorPositionButtonInput, new OperatorPositionButtonInput() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNOperatorPositionStatus, new OperatorPositionStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSubSystemReset, new SubSystemReset() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryStackStatus, new BatteryStackStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryCellTemperatures, new BatteryCellTemperatures() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNErrorPage, new ErrorPage() );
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
                case (uint) PGNumber.PGNSystemStatus:
                    pg = new SystemStatus();
                    break;
                case (uint) PGNumber.PGNExternalControlInterface:
                    pg = new ExternalControlInterface();
                    break;
                case (uint) PGNumber.PGNAutopilotStatus:
                    pg = new AutopilotStatus();
                    break;
                case (uint) PGNumber.PGNWaterjetSteeringStatus:
                    pg = new WaterjetSteeringStatus();
                    break;
                case (uint) PGNumber.PGNWaterjetReverseStatus:
                    pg = new WaterjetReverseStatus();
                    break;
                case (uint) PGNumber.PGNThrustBearing:
                    pg = new ThrustBearing();
                    break;
                case (uint) PGNumber.PGNHydraulicPowerUnit:
                    pg = new HydraulicPowerUnit();
                    break;
                case (uint) PGNumber.PGNWaterjetControllerStatus:
                    pg = new WaterjetControllerStatus();
                    break;
                case (uint) PGNumber.PGNTransmissionStatus:
                    pg = new TransmissionStatus();
                    break;
                case (uint) PGNumber.PGNShaftStatus:
                    pg = new ShaftStatus();
                    break;
                case (uint) PGNumber.PGNEngineStatus:
                    pg = new EngineStatus();
                    break;
                case (uint) PGNumber.PGNEngineControllerStatus:
                    pg = new EngineControllerStatus();
                    break;
                case (uint) PGNumber.PGNSupplyStatus:
                    pg = new SupplyStatus();
                    break;
                case (uint) PGNumber.PGNAlarm:
                    pg = new Alarm();
                    break;
                case (uint) PGNumber.PGNAlarmText:
                    pg = new AlarmText();
                    break;
                case (uint) PGNumber.PGNWaterjetSteeringDemand:
                    pg = new WaterjetSteeringDemand();
                    break;
                case (uint) PGNumber.PGNWaterjetReverseDemand:
                    pg = new WaterjetReverseDemand();
                    break;
                case (uint) PGNumber.PGNEngineDemand:
                    pg = new EngineDemand();
                    break;
                case (uint) PGNumber.PGNIdleRPMDemand:
                    pg = new IdleRPMDemand();
                    break;
                case (uint) PGNumber.PGNVesselThrustDemand:
                    pg = new VesselThrustDemand();
                    break;
                case (uint) PGNumber.PGNTransmissionDemand:
                    pg = new TransmissionDemand();
                    break;
                case (uint) PGNumber.PGNTransferDemand:
                    pg = new TransferDemand();
                    break;
                case (uint) PGNumber.PGNAlarmAcknowledge:
                    pg = new AlarmAcknowledge();
                    break;
                case (uint) PGNumber.PGNControlSetFeedback:
                    pg = new ControlSetFeedback();
                    break;
                case (uint) PGNumber.PGNAdvancedControlStatus:
                    pg = new AdvancedControlStatus();
                    break;
                case (uint) PGNumber.PGNAdvancedControlErrors:
                    pg = new AdvancedControlErrors();
                    break;
                case (uint) PGNumber.PGNAdvancedControlGPSDynamics:
                    pg = new AdvancedControlGPSDynamics();
                    break;
                case (uint) PGNumber.PGNAdvancedControlGPSPositionAndAccuracy:
                    pg = new AdvancedControlGPSPositionAndAccuracy();
                    break;
                case (uint) PGNumber.PGNAdvancedControlDemand:
                    pg = new AdvancedControlDemand();
                    break;
                case (uint) PGNumber.PGNVesselHeadingAndVelocityStatus:
                    pg = new VesselHeadingAndVelocityStatus();
                    break;
                case (uint) PGNumber.PGNVesselHeadingAndVelocityDemand:
                    pg = new VesselHeadingAndVelocityDemand();
                    break;
                case (uint) PGNumber.PGNVesselHeadingAndSurgeThrustDemand:
                    pg = new VesselHeadingAndSurgeThrustDemand();
                    break;
                case (uint) PGNumber.PGNVesselYawThrustAndVelocityDemand:
                    pg = new VesselYawThrustAndVelocityDemand();
                    break;
                case (uint) PGNumber.PGNElectricMachineDemand:
                    pg = new ElectricMachineDemand();
                    break;
                case (uint) PGNumber.PGNElectricMachineFeedback:
                    pg = new ElectricMachineFeedback();
                    break;
                case (uint) PGNumber.PGNElectricalSystemFaults:
                    pg = new ElectricalSystemFaults();
                    break;
                case (uint) PGNumber.PGNElectricPropulsionFaults:
                    pg = new ElectricPropulsionFaults();
                    break;
                case (uint) PGNumber.PGNEnergyStorageSystemStatus:
                    pg = new EnergyStorageSystemStatus();
                    break;
                case (uint) PGNumber.PGNElectricMachineDemandFlagBased:
                    pg = new ElectricMachineDemandFlagBased();
                    break;
                case (uint) PGNumber.PGNElectricMachineFeedbackFlagBased:
                    pg = new ElectricMachineFeedbackFlagBased();
                    break;
                case (uint) PGNumber.PGNDCLinkStatus:
                    pg = new DCLinkStatus();
                    break;
                case (uint) PGNumber.PGNGensetStatus:
                    pg = new GensetStatus();
                    break;
                case (uint) PGNumber.PGNGensetEngineStatus:
                    pg = new GensetEngineStatus();
                    break;
                case (uint) PGNumber.PGNGensetElectricMachineStatus:
                    pg = new GensetElectricMachineStatus();
                    break;
                case (uint) PGNumber.PGNBatterySystemStatus:
                    pg = new BatterySystemStatus();
                    break;
                case (uint) PGNumber.PGNBatterySystemPowerStatus:
                    pg = new BatterySystemPowerStatus();
                    break;
                case (uint) PGNumber.PGNBatterySystemEnvironmentStatus:
                    pg = new BatterySystemEnvironmentStatus();
                    break;
                case (uint) PGNumber.PGNBatteryStringGroupStatus:
                    pg = new BatteryStringGroupStatus();
                    break;
                case (uint) PGNumber.PGNBatteryStringGroupFilterStatus:
                    pg = new BatteryStringGroupFilterStatus();
                    break;
                case (uint) PGNumber.PGNBatteryStringStatus:
                    pg = new BatteryStringStatus();
                    break;
                case (uint) PGNumber.PGNBatteryStringElectricalStatus:
                    pg = new BatteryStringElectricalStatus();
                    break;
                case (uint) PGNumber.PGNBatteryCellVoltages:
                    pg = new BatteryCellVoltages();
                    break;
                case (uint) PGNumber.PGNBatteryCellStatus:
                    pg = new BatteryCellStatus();
                    break;
                case (uint) PGNumber.PGNHouseLoadStatus:
                    pg = new HouseLoadStatus();
                    break;
                case (uint) PGNumber.PGNHouseLoadFeedback:
                    pg = new HouseLoadFeedback();
                    break;
                case (uint) PGNumber.PGNHouseLoadTransformerStatus:
                    pg = new HouseLoadTransformerStatus();
                    break;
                case (uint) PGNumber.PGNShoreChargingSystemStatus:
                    pg = new ShoreChargingSystemStatus();
                    break;
                case (uint) PGNumber.PGNShoreChargingInletStatus:
                    pg = new ShoreChargingInletStatus();
                    break;
                case (uint) PGNumber.PGNShoreChargingInletElectricalStatus:
                    pg = new ShoreChargingInletElectricalStatus();
                    break;
                case (uint) PGNumber.PGNShoreChargingInletTemperatureStatus:
                    pg = new ShoreChargingInletTemperatureStatus();
                    break;
                case (uint) PGNumber.PGNElectricConverterStatus:
                    pg = new ElectricConverterStatus();
                    break;
                case (uint) PGNumber.PGNHighVoltagePowerSystemStatus:
                    pg = new HighVoltagePowerSystemStatus();
                    break;
                case (uint) PGNumber.PGNHybridPowertrainDemand:
                    pg = new HybridPowertrainDemand();
                    break;
                case (uint) PGNumber.PGNHybridPowertrainStatus:
                    pg = new HybridPowertrainStatus();
                    break;
                case (uint) PGNumber.PGNHybridPowertrainModeLimits:
                    pg = new HybridPowertrainModeLimits();
                    break;
                case (uint) PGNumber.PGNHybridPowertrainLimits:
                    pg = new HybridPowertrainLimits();
                    break;
                case (uint) PGNumber.PGNElectricMachineStatus:
                    pg = new ElectricMachineStatus();
                    break;
                case (uint) PGNumber.PGNElectricMachineTemperatures:
                    pg = new ElectricMachineTemperatures();
                    break;
                case (uint) PGNumber.PGNElectricRangeFeedback:
                    pg = new ElectricRangeFeedback();
                    break;
                case (uint) PGNumber.PGNElectricAndHybridVesselStatus:
                    pg = new ElectricAndHybridVesselStatus();
                    break;
                case (uint) PGNumber.PGNElectricAndHybridButtonInput:
                    pg = new ElectricAndHybridButtonInput();
                    break;
                case (uint) PGNumber.PGNOperatorPositionButtonInput:
                    pg = new OperatorPositionButtonInput();
                    break;
                case (uint) PGNumber.PGNOperatorPositionStatus:
                    pg = new OperatorPositionStatus();
                    break;
                case (uint) PGNumber.PGNSubSystemReset:
                    pg = new SubSystemReset();
                    break;
                case (uint) PGNumber.PGNBatteryStackStatus:
                    pg = new BatteryStackStatus();
                    break;
                case (uint) PGNumber.PGNBatteryCellTemperatures:
                    pg = new BatteryCellTemperatures();
                    break;
                case (uint) PGNumber.PGNErrorPage:
                    pg = new ErrorPage();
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
