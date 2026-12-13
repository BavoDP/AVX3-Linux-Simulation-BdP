/// Class for decoding XC Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/CANMessageDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/XCProtocol/CANMessageDecoder.cs -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.XCProtocol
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
