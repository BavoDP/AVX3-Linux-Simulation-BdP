/// Class for decoding PLE Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/CANMessageDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/PLEProtocol/CANMessageDecoder.cs -d ../../Platform/PLETypes/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.PLEProtocol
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
                case (uint) PGNumber.PGNECUSettings:
                    pg = new ECUSettings();
                    break;
                case (uint) PGNumber.PGNEngineModel:
                    pg = new EngineModel();
                    break;
                case (uint) PGNumber.PGNGearboxRatios:
                    pg = new GearboxRatios();
                    break;
                case (uint) PGNumber.PGNGearboxOverrides:
                    pg = new GearboxOverrides();
                    break;
                case (uint) PGNumber.PGNGearboxDynamics:
                    pg = new GearboxDynamics();
                    break;
                case (uint) PGNumber.PGNAxisCylinderSettings:
                    pg = new AxisCylinderSettings();
                    break;
                case (uint) PGNumber.PGNAxisValveSettings:
                    pg = new AxisValveSettings();
                    break;
                case (uint) PGNumber.PGNAxisLoadingSettings:
                    pg = new AxisLoadingSettings();
                    break;
                case (uint) PGNumber.PGNJetSimJHPUSettings:
                    pg = new JetSimJHPUSettings();
                    break;
                case (uint) PGNumber.PGNJHPUOverrides:
                    pg = new JHPUOverrides();
                    break;
                case (uint) PGNumber.PGNJetSettings:
                    pg = new JetSettings();
                    break;
                case (uint) PGNumber.PGNJetOverrides:
                    pg = new JetOverrides();
                    break;
                case (uint) PGNumber.PGNEngineDynamics:
                    pg = new EngineDynamics();
                    break;
                case (uint) PGNumber.PGNGearboxAuxiliary:
                    pg = new GearboxAuxiliary();
                    break;
                case (uint) PGNumber.PGNPowertrainSettings:
                    pg = new PowertrainSettings();
                    break;
                case (uint) PGNumber.PGNPowertrainOverrides:
                    pg = new PowertrainOverrides();
                    break;
                case (uint) PGNumber.PGNHeartbeat:
                    pg = new Heartbeat();
                    break;
                case (uint) PGNumber.PGNElectricMachineFeedback:
                    pg = new ElectricMachineFeedback();
                    break;
                case (uint) PGNumber.PGNElectricMachineDemand:
                    pg = new ElectricMachineDemand();
                    break;
                case (uint) PGNumber.PGNEngineFeedback:
                    pg = new EngineFeedback();
                    break;
                case (uint) PGNumber.PGNBatteryStatus:
                    pg = new BatteryStatus();
                    break;
                case (uint) PGNumber.PGNJetFeedback:
                    pg = new JetFeedback();
                    break;
                case (uint) PGNumber.PGNJetSimAxisStatus:
                    pg = new JetSimAxisStatus();
                    break;
                case (uint) PGNumber.PGNJetSimTransmissionStatus:
                    pg = new JetSimTransmissionStatus();
                    break;
                case (uint) PGNumber.PGNJetSimEngineStatus:
                    pg = new JetSimEngineStatus();
                    break;
                case (uint) PGNumber.PGNJetSimEngineInputsStatus:
                    pg = new JetSimEngineInputsStatus();
                    break;
                case (uint) PGNumber.PGNJetSimBearingStatus:
                    pg = new JetSimBearingStatus();
                    break;
                case (uint) PGNumber.PGNJetSimJHPUStatus:
                    pg = new JetSimJHPUStatus();
                    break;
                case (uint) PGNumber.PGNIdentifyUnit:
                    pg = new IdentifyUnit();
                    break;
                case (uint) PGNumber.PGNJetSimSettings:
                    pg = new JetSimSettings();
                    break;
                case (uint) PGNumber.PGNXCPToDanfossECSAdapter:
                    pg = new XCPToDanfossECSAdapter();
                    break;
                case (uint) PGNumber.PGNEthernetInterface:
                    pg = new EthernetInterface();
                    break;
                case (uint) PGNumber.PGNElectricalControlSystem:
                    pg = new ElectricalControlSystem();
                    break;
                case (uint) PGNumber.PGNEnergyStorageSystem:
                    pg = new EnergyStorageSystem();
                    break;
                case (uint) PGNumber.PGNBasicUnitConfiguration:
                    pg = new BasicUnitConfiguration();
                    break;
                case (uint) PGNumber.PGNDigitalInputConfiguration:
                    pg = new DigitalInputConfiguration();
                    break;
                case (uint) PGNumber.PGNDigitalOutputConfiguration:
                    pg = new DigitalOutputConfiguration();
                    break;
                case (uint) PGNumber.PGNAnalogInputConfiguration:
                    pg = new AnalogInputConfiguration();
                    break;
                case (uint) PGNumber.PGNAnalogOutputConfiguration:
                    pg = new AnalogOutputConfiguration();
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
