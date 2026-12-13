/// Class for decoding PLE Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/PLEProtocol/PDUDecoder.cs -d ../../Platform/PLETypes/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.PLEProtocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNECUSettings, new ECUSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineModel, new EngineModel() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxRatios, new GearboxRatios() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxOverrides, new GearboxOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxDynamics, new GearboxDynamics() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAxisCylinderSettings, new AxisCylinderSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAxisValveSettings, new AxisValveSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAxisLoadingSettings, new AxisLoadingSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimJHPUSettings, new JetSimJHPUSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJHPUOverrides, new JHPUOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSettings, new JetSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetOverrides, new JetOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineDynamics, new EngineDynamics() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGearboxAuxiliary, new GearboxAuxiliary() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPowertrainSettings, new PowertrainSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPowertrainOverrides, new PowertrainOverrides() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHeartbeat, new Heartbeat() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineFeedback, new ElectricMachineFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricMachineDemand, new ElectricMachineDemand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineFeedback, new EngineFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBatteryStatus, new BatteryStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetFeedback, new JetFeedback() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimAxisStatus, new JetSimAxisStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimTransmissionStatus, new JetSimTransmissionStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimEngineStatus, new JetSimEngineStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimEngineInputsStatus, new JetSimEngineInputsStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimBearingStatus, new JetSimBearingStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimJHPUStatus, new JetSimJHPUStatus() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNIdentifyUnit, new IdentifyUnit() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNJetSimSettings, new JetSimSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNXCPToDanfossECSAdapter, new XCPToDanfossECSAdapter() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEthernetInterface, new EthernetInterface() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNElectricalControlSystem, new ElectricalControlSystem() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEnergyStorageSystem, new EnergyStorageSystem() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBasicUnitConfiguration, new BasicUnitConfiguration() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDigitalInputConfiguration, new DigitalInputConfiguration() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDigitalOutputConfiguration, new DigitalOutputConfiguration() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAnalogInputConfiguration, new AnalogInputConfiguration() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAnalogOutputConfiguration, new AnalogOutputConfiguration() );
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
