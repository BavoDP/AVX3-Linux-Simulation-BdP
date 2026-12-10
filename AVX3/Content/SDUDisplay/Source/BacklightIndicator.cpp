/// An adjustable indicator that controls the Backlight.
/// SetLevel is implemented in a platform specific Win32/LinuxBacklightIndicator.cpp file.
///

// Includes
#include "BacklightIndicator.h"

#include "HamRTime/Math/Math.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types::HJTypes;


// Local Functions

BacklightIndicator::BacklightIndicator() :
    // It is not possible to turn off the Backlight (although this is actually managed elsewhere - see SetState() and SetLevel() overrides)
    AdjustableIndicator( true ),
    // Set the current level to an out of range value so that the first SetLevel always counts as a change.
    _currentLevel( BacklightLevel::BacklightLevelCount )
{ }


BacklightIndicator::BacklightLevel BacklightIndicator::ConvertLevelToBacklightLevel( uint16_t level )
{
    static_assert( _BacklightLevelCount == 7, "The mapping needs to be updated for the new levels" );
    // If the level given is less than or equal to the i'th element but greater than all previous, the level is i
    // PENDING: This needs to be refined
    // a) testing for comparative brightness and
    // b) matching with the illumination Inc/Dec amount for a good user experience (one level should be a sensible step of inc/decs).
    // For reference this mapping corresponds to the Illumination steps:
    // 0% = Off: 0 (PENDING: Need other level and mechanism to turn off?)
    // 0.1% = Minimum: 1
    // 0.78% = Dark: 2
    // 25% = Dim: 3
    // 50% = Normal: 4
    // 75% = Bright: 5
    // 100% = Maximum: 6
    static const uint16_t mapping[_BacklightLevelCount] =
    {
        0,
        1,
        Square((uint16_t)(0.078 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum)),
        Square((uint16_t)(0.25 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum)),
        Square((uint16_t)(0.5 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum)),
        Square((uint16_t)(0.75 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum)),
        UINT16_MAX,
    };

    BacklightLevel backlightLevel = BacklightLevel::Highest;
    if ( level <= mapping[0] )
    {
        backlightLevel = BacklightLevel::Lowest;
    }
    else
    {
        // Loop until either all levels in the mapping are checked, or until we hit a mapping greater than the level
        for ( uint8_t i = 0; ( i < _BacklightLevelCount ) && ( level >= mapping[i] ); i++ )
        {
            backlightLevel = static_cast<BacklightLevel>( i );
        }
    }
    // If the level is higher than all levels in the mapping this will return BacklightLevel::Highest
    return backlightLevel;
}
