/// Class for decoding InTech CCL Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o Source/Generated/InTechCCLProtocol/PDUDecoder.cs -d ../../Platform/InTechCCLTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.InTechCCLProtocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_Shutdown, new CCL_Shutdown() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_ChargingState, new CCL_ChargingState() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_EVSEChargingValues_1, new CCL_EVSEChargingValues_1() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_EVSEMaxLimits, new CCL_EVSEMaxLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_EVSEMinLimits, new CCL_EVSEMinLimits() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_VersionInformation, new CCL_VersionInformation() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_SafePlugStates, new CCL_SafePlugStates() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_EVSEChargingValues_2, new CCL_EVSEChargingValues_2() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_Temperature, new CCL_Temperature() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_External_AC, new CCL_External_AC() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_Vdv261, new CCL_Vdv261() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_TemperatureResistors, new CCL_TemperatureResistors() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_ChargingValues, new VCU_ChargingValues() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_LimitsSettings, new VCU_LimitsSettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_ChargingPermission, new VCU_ChargingPermission() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_EVEnergyOfferSchedule, new VCU_EVEnergyOfferSchedule() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_StateOfCharge, new VCU_StateOfCharge() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_SafeSignals, new VCU_SafeSignals() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_LEDControl, new VCU_LEDControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_EVCCID, new VCU_EVCCID() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVCU_SecuritySettings, new VCU_SecuritySettings() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCCL_ParameterChecksums, new CCL_ParameterChecksums() );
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
                case (uint) PGNumber.PGNCCL_Shutdown:
                    pg = new CCL_Shutdown();
                    break;
                case (uint) PGNumber.PGNCCL_ChargingState:
                    pg = new CCL_ChargingState();
                    break;
                case (uint) PGNumber.PGNCCL_EVSEChargingValues_1:
                    pg = new CCL_EVSEChargingValues_1();
                    break;
                case (uint) PGNumber.PGNCCL_EVSEMaxLimits:
                    pg = new CCL_EVSEMaxLimits();
                    break;
                case (uint) PGNumber.PGNCCL_EVSEMinLimits:
                    pg = new CCL_EVSEMinLimits();
                    break;
                case (uint) PGNumber.PGNCCL_VersionInformation:
                    pg = new CCL_VersionInformation();
                    break;
                case (uint) PGNumber.PGNCCL_SafePlugStates:
                    pg = new CCL_SafePlugStates();
                    break;
                case (uint) PGNumber.PGNCCL_EVSEChargingValues_2:
                    pg = new CCL_EVSEChargingValues_2();
                    break;
                case (uint) PGNumber.PGNCCL_EVSEID:
                    pg = GetGroupFunctionParameterGroup(pdata, dataLength, new CCL_EVSEID());
                    break;
                case (uint) PGNumber.PGNCCL_Temperature:
                    pg = new CCL_Temperature();
                    break;
                case (uint) PGNumber.PGNCCL_External_AC:
                    pg = new CCL_External_AC();
                    break;
                case (uint) PGNumber.PGNCCL_EVSEAcDcPower:
                    pg = GetGroupFunctionParameterGroup(pdata, dataLength, new CCL_EVSEAcDcPower());
                    break;
                case (uint) PGNumber.PGNCCL_Vdv261:
                    pg = new CCL_Vdv261();
                    break;
                case (uint) PGNumber.PGNCCL_TemperatureResistors:
                    pg = new CCL_TemperatureResistors();
                    break;
                case (uint) PGNumber.PGNVCU_ChargingValues:
                    pg = new VCU_ChargingValues();
                    break;
                case (uint) PGNumber.PGNVCU_LimitsSettings:
                    pg = new VCU_LimitsSettings();
                    break;
                case (uint) PGNumber.PGNVCU_ChargingPermission:
                    pg = new VCU_ChargingPermission();
                    break;
                case (uint) PGNumber.PGNVCU_EVEnergyOfferSchedule:
                    pg = new VCU_EVEnergyOfferSchedule();
                    break;
                case (uint) PGNumber.PGNVCU_StateOfCharge:
                    pg = new VCU_StateOfCharge();
                    break;
                case (uint) PGNumber.PGNVCU_SafeSignals:
                    pg = new VCU_SafeSignals();
                    break;
                case (uint) PGNumber.PGNVCU_LEDControl:
                    pg = new VCU_LEDControl();
                    break;
                case (uint) PGNumber.PGNVCU_EVCCID:
                    pg = new VCU_EVCCID();
                    break;
                case (uint) PGNumber.PGNVCU_Vdv261:
                    pg = GetGroupFunctionParameterGroup(pdata, dataLength, new VCU_Vdv261());
                    break;
                case (uint) PGNumber.PGNVCU_LimitSettings_ISO20:
                    pg = GetGroupFunctionParameterGroup(pdata, dataLength, new VCU_LimitSettings_ISO20());
                    break;
                case (uint) PGNumber.PGNVCU_SecuritySettings:
                    pg = new VCU_SecuritySettings();
                    break;
                case (uint) PGNumber.PGNCCL_ParameterChecksums:
                    pg = new CCL_ParameterChecksums();
                    break;
                default:
                    // Don't understand this PGN - return null
                    // It may belong to a different protocol
                    pg = null;
                    break;
            }

            return pg;
        }

        private static IParameterGroup GetGroupFunctionParameterGroup(SWIGTYPE_p_unsigned_char pdata, uint dataLength, CCL_EVSEID dummyPG)
        {
            dummyPG.Unpack( new SwigUnpacker( pdata, dataLength ) );
            IParameterGroup pg;
            switch (dummyPG.)
            {
                case :
                    pg = new CCL_EVSEID();
                    break;
                case :
                    pg = new CCL_EVSEID_1();
                    break;
                case :
                    pg = new CCL_EVSEID_2();
                    break;
                case :
                    pg = new CCL_EVSEID_3();
                    break;
                case :
                    pg = new CCL_EVSEID_4();
                    break;
                case :
                    pg = new CCL_EVSEID_5();
                    break;
                case :
                    pg = new CCL_EVSEID_6();
                    break;
                default:
                    pg = null;
                    break;
            }
            return pg;
        }
        private static IParameterGroup GetGroupFunctionParameterGroup(SWIGTYPE_p_unsigned_char pdata, uint dataLength, CCL_EVSEAcDcPower dummyPG)
        {
            dummyPG.Unpack( new SwigUnpacker( pdata, dataLength ) );
            IParameterGroup pg;
            switch (dummyPG.)
            {
                case :
                    pg = new CCL_EVSEAcDcPower();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_DCMaxDischargeValues();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_DCMinDischargeValues();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_ACDCMinChargePower();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_ACMaxChargePower();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_ACPresentActivePower();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_ACTargetActivePower();
                    break;
                case :
                    pg = new CCL_EVSEAcDcPower_ACTargetReactivePower();
                    break;
                default:
                    pg = null;
                    break;
            }
            return pg;
        }
        private static IParameterGroup GetGroupFunctionParameterGroup(SWIGTYPE_p_unsigned_char pdata, uint dataLength, VCU_Vdv261 dummyPG)
        {
            dummyPG.Unpack( new SwigUnpacker( pdata, dataLength ) );
            IParameterGroup pg;
            switch (dummyPG.VCU_VDV261_Mux)
            {
                case :
                    pg = new VCU_Vdv261();
                    break;
                case HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo0:
                    pg = new VCU_Vdv261_0();
                    break;
                case HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo1:
                    pg = new VCU_Vdv261_1();
                    break;
                case HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo2:
                    pg = new VCU_Vdv261_2();
                    break;
                case HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo3:
                    pg = new VCU_Vdv261_3();
                    break;
                case HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo4:
                    pg = new VCU_Vdv261_4();
                    break;
                default:
                    pg = null;
                    break;
            }
            return pg;
        }
        private static IParameterGroup GetGroupFunctionParameterGroup(SWIGTYPE_p_unsigned_char pdata, uint dataLength, VCU_LimitSettings_ISO20 dummyPG)
        {
            dummyPG.Unpack( new SwigUnpacker( pdata, dataLength ) );
            IParameterGroup pg;
            switch (dummyPG.VCU_LimitSettings_ISO20_Mux)
            {
                case :
                    pg = new VCU_LimitSettings_ISO20();
                    break;
                case 0x0:
                    pg = new VCU_LimitSettings_ISO20_0();
                    break;
                case 0x1:
                    pg = new VCU_LimitSettings_ISO20_1();
                    break;
                case 0x2:
                    pg = new VCU_LimitSettings_ISO20_2();
                    break;
                case 0x3:
                    pg = new VCU_LimitSettings_ISO20_3();
                    break;
                case 0x4:
                    pg = new VCU_LimitSettings_ISO20_4();
                    break;
                default:
                    pg = null;
                    break;
            }
            return pg;
        }
    }
}
