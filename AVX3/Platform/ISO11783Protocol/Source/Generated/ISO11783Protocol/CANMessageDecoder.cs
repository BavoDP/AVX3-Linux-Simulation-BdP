/// Class for decoding ISO11783 Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/CANMessageDecoder.cs.tmpl -o Source/Generated/ISO11783Protocol/CANMessageDecoder.cs -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.ISO11783Protocol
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
                    pg = GetGroupFunctionParameterGroup(frame, new ConnectionModeRequestToSend());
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

        private static IParameterGroup GetGroupFunctionParameterGroup(ISO11783Protocol.CANFrame frame, ConnectionModeRequestToSend dummyPG)
        {
            dummyPG.UnpackFromBytes( frame.Data );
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
