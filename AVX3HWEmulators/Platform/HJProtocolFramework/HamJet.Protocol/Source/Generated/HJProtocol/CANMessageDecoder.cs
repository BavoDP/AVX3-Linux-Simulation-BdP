/// Class for decoding HJ Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/CANMessageDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/HJProtocol/CANMessageDecoder.cs -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.HJProtocol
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
                case (uint) PGNumber.PGNValueDiagnostic:
                    pg = new ValueDiagnostic();
                    break;
                case (uint) PGNumber.PGNLevelDiagnostic:
                    pg = new LevelDiagnostic();
                    break;
                case (uint) PGNumber.PGNValueDiagnosticRange:
                    pg = new ValueDiagnosticRange();
                    break;
                case (uint) PGNumber.PGNLevelDiagnosticRange:
                    pg = new LevelDiagnosticRange();
                    break;
                case (uint) PGNumber.PGNTextDiagnostic:
                    pg = new TextDiagnostic();
                    break;
                case (uint) PGNumber.PGNApplicationVersion:
                    pg = new ApplicationVersion();
                    break;
                case (uint) PGNumber.PGNBootloaderVersion:
                    pg = new BootloaderVersion();
                    break;
                case (uint) PGNumber.PGNPackageVersion:
                    pg = new PackageVersion();
                    break;
                case (uint) PGNumber.PGNPoolCounters:
                    pg = new PoolCounters();
                    break;
                case (uint) PGNumber.PGNPortCounters:
                    pg = new PortCounters();
                    break;
                case (uint) PGNumber.PGNApplicationVersionExtended:
                    pg = new ApplicationVersionExtended();
                    break;
                case (uint) PGNumber.PGNBootloaderVersionExtended:
                    pg = new BootloaderVersionExtended();
                    break;
                case (uint) PGNumber.PGNPackageVersionExtended:
                    pg = new PackageVersionExtended();
                    break;
                case (uint) PGNumber.PGNCANTermination:
                    pg = new CANTermination();
                    break;
                case (uint) PGNumber.PGNReformatNVFileSystem:
                    pg = new ReformatNVFileSystem();
                    break;
                case (uint) PGNumber.PGNNVEraseDirectory:
                    pg = new NVEraseDirectory();
                    break;
                case (uint) PGNumber.PGNHWVCommandBlock:
                    pg = new HWVCommandBlock();
                    break;
                case (uint) PGNumber.PGNHWVDataBlock:
                    pg = new HWVDataBlock();
                    break;
                case (uint) PGNumber.PGNBootMessage:
                    pg = new BootMessage();
                    break;
                case (uint) PGNumber.PGNLabel:
                    pg = new Label();
                    break;
                case (uint) PGNumber.PGNNVFile:
                    pg = new NVFile();
                    break;
                case (uint) PGNumber.PGNHWVCommand:
                    pg = new HWVCommand();
                    break;
                case (uint) PGNumber.PGNHWVData:
                    pg = new HWVData();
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
