/// Class for decoding NMEA2000 Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/CANMessageDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/NMEA2000Protocol/CANMessageDecoder.cs -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.NMEA2000Protocol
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
                case (uint) PGNumber.PGNAcknowledgeGroupFunction:
                    pg = GetGroupFunctionParameterGroup(frame, new AcknowledgeGroupFunction());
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

        private static IParameterGroup GetGroupFunctionParameterGroup(ISO11783Protocol.CANFrame frame, AcknowledgeGroupFunction dummyPG)
        {
            dummyPG.UnpackFromBytes( frame.Data );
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
