/// Class for decoding Transfluid Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o Source/Generated/TransfluidProtocol/PDUDecoder.cs -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.TransfluidProtocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNDrivetrainControlRequestTF, new DrivetrainControlRequestTF() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDrivetrainControlRequestHJ, new DrivetrainControlRequestHJ() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNDrivetrainControl, new DrivetrainControl() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHeartbeat, new Heartbeat() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNControlFeedbackPort, new ControlFeedbackPort() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNControlFeedbackStarboard, new ControlFeedbackStarboard() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleAttenuationPort, new ThrottleAttenuationPort() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNThrottleAttenuationStarboard, new ThrottleAttenuationStarboard() );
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
                case (uint) PGNumber.PGNDrivetrainControlRequestTF:
                    pg = new DrivetrainControlRequestTF();
                    break;
                case (uint) PGNumber.PGNDrivetrainControlRequestHJ:
                    pg = new DrivetrainControlRequestHJ();
                    break;
                case (uint) PGNumber.PGNDrivetrainControl:
                    pg = new DrivetrainControl();
                    break;
                case (uint) PGNumber.PGNHeartbeat:
                    pg = new Heartbeat();
                    break;
                case (uint) PGNumber.PGNControlFeedbackPort:
                    pg = new ControlFeedbackPort();
                    break;
                case (uint) PGNumber.PGNControlFeedbackStarboard:
                    pg = new ControlFeedbackStarboard();
                    break;
                case (uint) PGNumber.PGNThrottleAttenuationPort:
                    pg = new ThrottleAttenuationPort();
                    break;
                case (uint) PGNumber.PGNThrottleAttenuationStarboard:
                    pg = new ThrottleAttenuationStarboard();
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
