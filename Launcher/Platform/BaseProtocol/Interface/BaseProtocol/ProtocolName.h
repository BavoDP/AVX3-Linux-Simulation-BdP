/// A definition of all of the supported Protocols in the HamJet Protocol namespace.
///

#pragma once

namespace HamJet::Protocols::BaseProtocol
{

enum ProtocolName
{
    HJ,
    AVX3,
    XC,
    ISO11783,
    NMEA2000,
    PLE,
    // PENDING - provisional name, likely to change
    CorvusBMS,
    InTechCCL,
    Transfluid,
    DanfossEditronConverter,
    HJECS,
    Dilong

};

}
// namespace HamJet::Protocols::BaseProtocol
