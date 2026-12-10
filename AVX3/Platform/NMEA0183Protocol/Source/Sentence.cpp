/// NMEA0183 Sentence base class.
///
/// @file   Sentence.cpp
/// @date   11/10/2017
///

// Includes
#include "NMEA0183Protocol/Sentence.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Collections/StaticMap.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Protocols::NMEA0183Protocol;
using HamJet::RTE::Collections::StaticMap;
using HamJet::RTE::Collections::StringKeyType;
typedef StaticMap<StringKeyType, HamJet::Types::NMEA0183Types::TalkerID> NMEA0183TalkerIDMap;
typedef StaticMap<StringKeyType, SentenceID> NMEA0183SentenceIDMap;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

HamJet::Types::NMEA0183Types::TalkerID Sentence::Talker( const HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    return  HamJet::Types::NMEA0183Types::StringTo( ( char* )frame.Talker(),
                                                    HamJet::Types::NMEA0183Types::TalkerID::Unknown );
}

SentenceID Sentence::ID( const HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame )
{
    return NMEA0183SentenceIDMap::Find( NMEA0183ProtocolSentences, ( uint32_t )SentenceID::Count, (const char*)frame.ID(), SentenceID::Unknown );
}

bool Sentence::IDMatch( const HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame, SentenceID matchingID )
{
    return ( strcmp( NMEA0183ProtocolSentences[( uint32_t )matchingID].Key.Name,
                   ( const char* )frame.ID() ) == 0 );
}