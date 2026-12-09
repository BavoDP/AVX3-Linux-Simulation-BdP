/// Provides RGB Colours corresponding to the Inlet Status and Indication.
/// Some colour combinations will have a time component, so this should be used to
/// update the LED regularly (not just on change of status).
///

#pragma once

#include "HJTypes/Types.h"

namespace AVX3
{
    namespace InletLED
    {
        // Three channel RGB, nominally from 0 to 100 (%), but can exceed that in some circumstances with mixing colours.
        // It is the responsibility of the consumer to clamp to the desired range.
        struct Colour
        {
            float Red;
            float Green;
            float Blue;
        };

        constexpr Colour FromHex( uint32_t hex )
        {
            // Hex in form: 0xABCDEF, where r=0xAB, g = 0xCD, b = 0xEF.
            // Then normalised to 0..100 rather than 0x00 to 0xFF to form a Colour.
            // If we had std::bit_cast we could make ByteRepresetation constexpr and then do:
            // const auto [r, g, b] = HamJet::Data::Utilities::ByteRepresentation( hex ).Slice<3>( 1 ).Bytes;
            const uint8_t r = ( hex >> 16 ) & 0xFF;
            const uint8_t g = ( hex >> 8 ) & 0xFF;
            const uint8_t b = ( hex ) & 0xFF;
            return
            {
                (float)r * 100.0f / 0xFF,
                (float)g * 100.0f / 0xFF,
                (float)b * 100.0f / 0xFF
            };
        }

        Colour TestPattern( uint8_t pattern );
        Colour FromShoreChargeState( HamJet::Types::HJTypes::ShoreChargingChargeState state );
    }
}
