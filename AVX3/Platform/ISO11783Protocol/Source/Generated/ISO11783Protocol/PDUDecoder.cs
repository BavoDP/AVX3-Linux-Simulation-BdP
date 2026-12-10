/// Class for decoding ISO11783 Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o Source/Generated/ISO11783Protocol/PDUDecoder.cs -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.ISO11783Protocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNAddressClaimed, new AddressClaimed() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNRequest, new Request() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNAcknowledgementMessage, new AcknowledgementMessage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNTransportProtocolDataTransfer, new TransportProtocolDataTransfer() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNTimeDate, new TimeDate() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNComponentIdentification, new ComponentIdentification() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNSoftwareIdentification, new SoftwareIdentification() );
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
                case (uint) PGNumber.PGNAddressClaimed:
                    pg = new AddressClaimed();
                    break;
                case (uint) PGNumber.PGNRequest:
                    pg = new Request();
                    break;
                case (uint) PGNumber.PGNAcknowledgementMessage:
                    pg = new AcknowledgementMessage();
                    break;
                case (uint) PGNumber.PGNConnectionModeRequestToSend:
                    pg = GetGroupFunctionParameterGroup(pdata, dataLength, new ConnectionModeRequestToSend());
                    break;
                case (uint) PGNumber.PGNTransportProtocolDataTransfer:
                    pg = new TransportProtocolDataTransfer();
                    break;
                case (uint) PGNumber.PGNTimeDate:
                    pg = new TimeDate();
                    break;
                case (uint) PGNumber.PGNComponentIdentification:
                    pg = new ComponentIdentification();
                    break;
                case (uint) PGNumber.PGNSoftwareIdentification:
                    pg = new SoftwareIdentification();
                    break;
                default:
                    // Don't understand this PGN - return null
                    // It may belong to a different protocol
                    pg = null;
                    break;
            }

            return pg;
        }

        private static IParameterGroup GetGroupFunctionParameterGroup(SWIGTYPE_p_unsigned_char pdata, uint dataLength, ConnectionModeRequestToSend dummyPG)
        {
            dummyPG.Unpack( new SwigUnpacker( pdata, dataLength ) );
            IParameterGroup pg;
            switch (dummyPG.ControlByte)
            {
                case HamJet.Types.ISO11783Types.GroupFunction.ConnectionModeRequestToSend:
                    pg = new ConnectionModeRequestToSend();
                    break;
                case HamJet.Types.ISO11783Types.GroupFunction.ConnectionModeClearToSend:
                    pg = new ConnectionModeClearToSend();
                    break;
                case HamJet.Types.ISO11783Types.GroupFunction.EndOfMessageAcknowledgement:
                    pg = new EndOfMessageAcknowledgement();
                    break;
                case HamJet.Types.ISO11783Types.GroupFunction.ConnectionAbort:
                    pg = new ConnectionAbort();
                    break;
                default:
                    pg = null;
                    break;
            }
            return pg;
        }
    }
}
