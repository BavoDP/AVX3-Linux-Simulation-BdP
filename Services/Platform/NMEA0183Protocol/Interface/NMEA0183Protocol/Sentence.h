/// NMEA0183 Sentence base class.
///
/// @file   Sentence.h
/// @date   11/10/2017
///

#pragma once

// Includes
#include <stdint.h>
#include "NMEA0183Types/Types.h"
#include "NMEA0183Protocol/SentenceID.h"
#include "BaseProtocol/NMEA0183Frame.h"

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace NMEA0183Protocol
{
class Sentence
{
public:
    /// Get the Talker ID
    ///
    static HamJet::Types::NMEA0183Types::TalkerID Talker( const HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame );

    /// Get the Sentence ID
    ///
    static SentenceID ID( const HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame );

    /// Return true if the sentence ID stored in the frame matches the given sentence ID.
    ///
    static bool IDMatch( const HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame, SentenceID matchingID );

    /// Decode the contents of the sentence
    /// If the SentenceID does not match this will have no effect and will return false.
    ///
    virtual bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) = 0;

    /// Encode the contents of the sentence into bytes
    ///
    virtual int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const = 0;
};

// Global data

// Macros

// Functions

}
}
}
// namespace HamJet::Protocols::NMEA0183Protocol
