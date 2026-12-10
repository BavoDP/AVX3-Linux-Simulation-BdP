/// PGN definition for Transfluid Protocol.
/// Protocol Version = 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o ./Source/Generated/TransfluidProtocol/PGN.cs -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.TransfluidProtocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________GENERAL_________________________
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
    // : 0x181
    PGNDrivetrainControlRequestTF = 2147484033,
    // : 0x182
    PGNDrivetrainControl = 2147484034,
    // : 0x183
    PGNThrottleAttenuationPort = 2147484035,
    // : 0x184
    PGNThrottleAttenuationStarboard = 2147484036,
    // : 0x282
    PGNDrivetrainControlRequestHJ = 2147484290,
    // : 0x387
    PGNControlFeedbackPort = 2147484551,
    // : 0x388
    PGNControlFeedbackStarboard = 2147484552,
    // : 0x702
    PGNHeartbeat = 2147485442,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
};

}
// namespace HamJet.Protocols.TransfluidProtocol
