/// Class for decoding NMEA2000 Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/NMEA2000Protocol/PDUDecoder.cs -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.NMEA2000Protocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNPGNList, new PGNList() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSystemTime, new SystemTime() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHeartbeat, new Heartbeat() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNProductInformation, new ProductInformation() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDestinationAddressableSingleFrame, new DestinationAddressableSingleFrame() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDestinationAddressableFastPacket, new DestinationAddressableFastPacket() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNVesselHeading, new VesselHeading() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRateOfTurn, new RateOfTurn() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineParametersRapidUpdate, new EngineParametersRapidUpdate() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNEngineParametersDynamic, new EngineParametersDynamic() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPositionRapidUpdate, new PositionRapidUpdate() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCOGandSOGRapidUpdate, new COGandSOGRapidUpdate() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGNSSPositionData, new GNSSPositionData() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCrossTrackError, new CrossTrackError() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNavigationData, new NavigationData() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSetandDriftRapidUpdate, new SetandDriftRapidUpdate() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNGNSSDOPs, new GNSSDOPs() );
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
                case (uint) PGNumber.PGNAcknowledgeGroupFunction:
                    pg = GetGroupFunctionParameterGroup(pdata, dataLength, new AcknowledgeGroupFunction());
                    break;
                case (uint) PGNumber.PGNPGNList:
                    pg = new PGNList();
                    break;
                case (uint) PGNumber.PGNSystemTime:
                    pg = new SystemTime();
                    break;
                case (uint) PGNumber.PGNHeartbeat:
                    pg = new Heartbeat();
                    break;
                case (uint) PGNumber.PGNProductInformation:
                    pg = new ProductInformation();
                    break;
                case (uint) PGNumber.PGNDestinationAddressableSingleFrame:
                    pg = new DestinationAddressableSingleFrame();
                    break;
                case (uint) PGNumber.PGNDestinationAddressableFastPacket:
                    pg = new DestinationAddressableFastPacket();
                    break;
                case (uint) PGNumber.PGNVesselHeading:
                    pg = new VesselHeading();
                    break;
                case (uint) PGNumber.PGNRateOfTurn:
                    pg = new RateOfTurn();
                    break;
                case (uint) PGNumber.PGNEngineParametersRapidUpdate:
                    pg = new EngineParametersRapidUpdate();
                    break;
                case (uint) PGNumber.PGNEngineParametersDynamic:
                    pg = new EngineParametersDynamic();
                    break;
                case (uint) PGNumber.PGNPositionRapidUpdate:
                    pg = new PositionRapidUpdate();
                    break;
                case (uint) PGNumber.PGNCOGandSOGRapidUpdate:
                    pg = new COGandSOGRapidUpdate();
                    break;
                case (uint) PGNumber.PGNGNSSPositionData:
                    pg = new GNSSPositionData();
                    break;
                case (uint) PGNumber.PGNCrossTrackError:
                    pg = new CrossTrackError();
                    break;
                case (uint) PGNumber.PGNNavigationData:
                    pg = new NavigationData();
                    break;
                case (uint) PGNumber.PGNSetandDriftRapidUpdate:
                    pg = new SetandDriftRapidUpdate();
                    break;
                case (uint) PGNumber.PGNGNSSDOPs:
                    pg = new GNSSDOPs();
                    break;
                default:
                    // Don't understand this PGN - return null
                    // It may belong to a different protocol
                    pg = null;
                    break;
            }

            return pg;
        }

        private static IParameterGroup GetGroupFunctionParameterGroup(SWIGTYPE_p_unsigned_char pdata, uint dataLength, AcknowledgeGroupFunction dummyPG)
        {
            dummyPG.Unpack( new SwigUnpacker( pdata, dataLength ) );
            IParameterGroup pg;
            switch (dummyPG.AcknowledgmentGroupFunctionCode)
            {
                case HamJet.Types.NMEA2000Types.GroupFunction.RequestMessage:
                    pg = new RequestGroupFunction();
                    break;
                case HamJet.Types.NMEA2000Types.GroupFunction.AcknowledgeMessage:
                    pg = new AcknowledgeGroupFunction();
                    break;
                case HamJet.Types.NMEA2000Types.GroupFunction.CommandMessage:
                    pg = new CommandGroupFunction();
                    break;
                default:
                    pg = null;
                    break;
            }
            return pg;
        }
    }
}
