/// Class for decoding HJ Protocol PDUs to a protocol class implementing IParameterGroup.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PDUDecoder.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/HJProtocol/PDUDecoder.cs -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.HJProtocol
{
    public class PDUDecoder
    {
        public static Dictionary<UInt32, IParameterGroup> ParameterGroups { get; private set; }

        public static void Init()
        {
            ParameterGroups = new Dictionary<uint, IParameterGroup>();

            ParameterGroups.Add( (UInt32)PGNumber.PGNValueDiagnostic, new ValueDiagnostic() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLevelDiagnostic, new LevelDiagnostic() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNValueDiagnosticRange, new ValueDiagnosticRange() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLevelDiagnosticRange, new LevelDiagnosticRange() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNTextDiagnostic, new TextDiagnostic() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNApplicationVersion, new ApplicationVersion() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBootloaderVersion, new BootloaderVersion() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPackageVersion, new PackageVersion() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPoolCounters, new PoolCounters() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPortCounters, new PortCounters() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNApplicationVersionExtended, new ApplicationVersionExtended() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBootloaderVersionExtended, new BootloaderVersionExtended() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNPackageVersionExtended, new PackageVersionExtended() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNCANTermination, new CANTermination() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNReformatNVFileSystem, new ReformatNVFileSystem() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNVEraseDirectory, new NVEraseDirectory() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHWVCommandBlock, new HWVCommandBlock() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHWVDataBlock, new HWVDataBlock() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNBootMessage, new BootMessage() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNLabel, new Label() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNNVFile, new NVFile() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHWVCommand, new HWVCommand() );
            ParameterGroups.Add( (UInt32)PGNumber.PGNHWVData, new HWVData() );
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
