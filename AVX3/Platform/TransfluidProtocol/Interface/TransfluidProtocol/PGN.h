/// PGN definition for TransfluidProtocol.
/// Protocol Version = 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.h.tmpl -o ./Interface/TransfluidProtocol/PGN.h -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

#pragma once

// Includes

// Defines

// Types

namespace HamJet::Protocols::TransfluidProtocol
{

/// All of the parameter group numbers.
enum PGNumber : uint32_t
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

// Check the PGNs are within the predefined range

}
// namespace HamJet::Protocols::TransfluidProtocol
