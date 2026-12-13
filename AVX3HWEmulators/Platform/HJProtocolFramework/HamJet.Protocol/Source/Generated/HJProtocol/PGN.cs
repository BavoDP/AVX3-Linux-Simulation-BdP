/// PGN definition for HJ Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/HJProtocol/PGN.cs -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.HJProtocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________DIAGNOSTICS_________________________
    // Messages used for diagnostic and system query purposes (0xFFD0 - 0xFFDF)
    // A simple Diagnostic that only reports the immediate value and it's status.
    //                 NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd0
    PGNValueDiagnostic = 65488,
    // A Diagnostic that reports a measured value and it's status.
    //                 NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd1
    PGNLevelDiagnostic = 65489,
    // The last PGN in DIAGNOSTICS collection should never exceed 65503.

    //_________________________SUPPORT_________________________
    // Messages used for general system support purposes (0xFFF0 - 0xFFFF)
    // Application Software Version information. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).
    //                 This is actually packed into 6 bytes - so that the same packing could also be
    //                 used in the Bootloader - tho' that would require a change to the Bootloader...
    //                 BUT if I had my time over, I would actually make this the same as the Bootloader.
    //                 I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //                 Hence, the addition of 'Application Version Extended'.: 0xfff0
    PGNApplicationVersion = 65520,
    // Bootloader Software Version information. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).
    //                 This is actually packed into 6 bytes - so that the same packing could also be
    //                 used in the Bootloader - tho' that would require a change to the Bootloader...
    //                 BUT if I had my time over, I would actually make this the same as the Bootloader.
    //                 I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //                 Hence, the addition of 'Bootloader Version Extended'.: 0xfff1
    PGNBootloaderVersion = 65521,
    // Application Software Package information. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).
    //                 This is actually packed into 6 bytes - so that the same packing could also be used
    //                 in the Bootloader - tho' that would require a change to the Bootloader...
    //                 BUT if I had my time over, I would make this the same as the Bootloader.
    //                 I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
    //                 Hence, the addition of 'Package Version Extended'.: 0xfff2
    PGNPackageVersion = 65522,
    // : 0xfff3
    PGNPoolCounters = 65523,
    // : 0xfff4
    PGNPortCounters = 65524,
    // Application Software Version information. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).
    //                 This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
    //                 Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //                 This is intended to replace 'Application Version' (which will be deprecated) and provide an extended 'Patch' range as well as
    //                 limits that line up with the Bootloader's Software Version message limits.: 0xfff5
    PGNApplicationVersionExtended = 65525,
    // Bootloader Software Version information. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).
    //                 This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
    //                 Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //                 This is intended to replace 'Bootloader Version' (which will be deprecated) and provide an extended 'Patch' range as well as
    //                 limits that line up with the Bootloader's Software Version message limits.: 0xfff6
    PGNBootloaderVersionExtended = 65526,
    // Application Software Package information. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).
    //                 This is actually packed into 6 bytes - and exactly the same as the Bootloader.
    //                 I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
    //                 This is intended to replace 'Package Version' (which will be deprecated) and provide an extended 'Patch' range as well as
    //                 limits that line up with the Bootloader Package Version message limits.: 0xfff7
    PGNPackageVersionExtended = 65527,
    // Message used to set or query CAN Termination state. This must be restricted to 7 bytes
    //                 as it may need to be sent to a specific address (which uses up a byte).: 0xfff8
    PGNCANTermination = 65528,
    // Used by external Tools to reformat the NV File System.
    //                 The Node must be "Stopped", "Non-Participating", or in an equivalent application defined safe state for this to work.
    //                 AVX3 performs the reformat based on handling a Request, but sends an Ack rather than the requested PG.
    //                 Other HJ Node Apps (possibly also future versions of AVX3), perform the reformat based on handling a Command.
    //                 Direct transmission of this PG (not as a Request or Command) has no effect for any implementations.
    //                 Requests/Commands for this PG must always be addressed to a specific Node on a Network, broadcast will be ignored (not even a NACK).: 0xfff9
    PGNReformatNVFileSystem = 65529,
    // Used by external Tools to erase a directory from the NV File System.
    //                 Only used by Command so always addressed to a specific Node on a Network,
    //                 and in AVX3 the Node must be 'Stopped' for this to work.: 0xfffa
    PGNNVEraseDirectory = 65530,
    // : 0xfffc
    PGNHWVCommandBlock = 65532,
    // : 0xfffd
    PGNHWVDataBlock = 65533,
    // Command sent to or response sent by the Bootloader, OR Reset-to-Boot
    //             commands sent to the application.
    //             All Bootloader commands are encapsulated within this one PGN in a "NMEA2000 Group
    //             Function" style, where the first field identifies the sub-command.
    //             The "Sequence" field is used only for the Start Write and Write sub-commands.
    //             Additional data (0-6 bytes) may be attached in the "Data" field.: 0xffff
    PGNBootMessage = 65535,
    // The last PGN in SUPPORT collection should never exceed 65535.

    //_________________________EXTENDED DIAGNOSTICS_________________________
    // Extended (Fast-Packet) messages used for diagnostic and system query purposes (0x1FFD0 - 0x1FFDF)
    // A Diagnostic that reports the range of a simple value.: 0x1ffd0
    PGNValueDiagnosticRange = 131024,
    // A Diagnostic that reports the range of a measured value.: 0x1ffd1
    PGNLevelDiagnosticRange = 131025,
    // A Diagnostic that reports a null terminated UTF-8 string.: 0x1ffd2
    PGNTextDiagnostic = 131026,
    // The last PGN in EXTENDED DIAGNOSTICS collection should never exceed 131039.

    //_________________________EXTENDED SUPPORT_________________________
    // Extended (Fast-Packet) messages used for general system support purposes (0x1FFF0 - 0x1FFFF)
    // A label that contains a null terminated Text string as a blob of bytes: 0x1fff0
    PGNLabel = 131056,
    // Provides read file access to a nodes NV file system.
    //                 Only used with Request so always addressed to a specific Node on a Network: 0x1fff1
    PGNNVFile = 131057,
    // Fast-Packet implementation of HWV Command Block @ 65532 [0xFFFC] (PGN = 0x1FFFC): 0x1fffc
    PGNHWVCommand = 131068,
    // Fast-Packet implementation of HWV Data Block @ 65533 [0xFFFD] (PGN = 0x1FFFD): 0x1fffd
    PGNHWVData = 131069,
    // The last PGN in EXTENDED SUPPORT collection should never exceed 131071.

    //_________________________GENERAL_________________________
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
    //_________________________DIAGNOSTICS_________________________
    // Messages used for diagnostic and system query purposes (0xFFD0 - 0xFFDF)
    DiagnosticsStart = 65488,
    DiagnosticsEnd = 65503,

    //_________________________SUPPORT_________________________
    // Messages used for general system support purposes (0xFFF0 - 0xFFFF)
    SupportStart = 65520,
    SupportEnd = 65535,

    //_________________________EXTENDED DIAGNOSTICS_________________________
    // Extended (Fast-Packet) messages used for diagnostic and system query purposes (0x1FFD0 - 0x1FFDF)
    ExtendedDiagnosticsStart = 131024,
    ExtendedDiagnosticsEnd = 131039,

    //_________________________EXTENDED SUPPORT_________________________
    // Extended (Fast-Packet) messages used for general system support purposes (0x1FFF0 - 0x1FFFF)
    ExtendedSupportStart = 131056,
    ExtendedSupportEnd = 131071,

};

}
// namespace HamJet.Protocols.HJProtocol
