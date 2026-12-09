/// As the same CRC is used in several places, the CRC configuration and helper function are pulled out here to avoid duplication.
///

#pragma once

#include "HamRTime/Utilities/CRC.h"
#include "HamRTime/Collections/Span.h"
#include <optional>

namespace HamJet::Models::System::InTech::CRC
{
    static constexpr uint8_t Seed = 0xFF;

    inline uint8_t Hash( HamJet::RTE::Collections::Span<const uint8_t*> data )
    {
        // This E2E protection is according to AUTOSAR Profile 1 with the following parameters:
        // CRC-Width: 8, Polynomial: 0x1D, XOR IN: 0xFF, XOR OUT: 0xFF
        using CRC = HamJet::RTE::Utilities::CRC<uint8_t, 0x1D, false, false, 0xFF>;
        return CRC::Hash( Seed, data );
    }

    /// All usage of the InTech CRC on a ParameterGroup follows the following pattern:
    /// "To calculate the payload of Byte 1-7 are collected and afterwards the CRC will be calculated over this payload and
    /// added to message as Byte 0."
    /// May fail if the message cannot be packed into the MaxEncodedSize (should never happen in practice).
    ///
    template<typename ParameterGroup>
    inline std::optional<uint8_t> HashExcludingFirstByte( const ParameterGroup& message )
    {
        uint8_t bytes[ParameterGroup::MaxEncodedSize]{};
        if ( const int32_t packed = message.PackIntoBytes( bytes, std::size( bytes ) );
             packed > 1 )
        {
            return Hash( HamJet::RTE::Collections::Span{ &bytes[1], &bytes[packed] } );
        }

        return {};
    }
}