/// AutopilotInputSensorBangBang is a Autopilot Input Sensor for Bang-Bang-based
/// Autopilots.
///
/// @file   AutopilotInputSensorBangBang.cpp
/// @date   28/01/2019
///

// Includes
#include "AutopilotInputSensorBangBang.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;


// Defines & Macros

// Types

// Constant data
// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr SignalBipolar AVX3::AutopilotInputSensorBangBang::_PositionMaximum;
constexpr SignalBipolar AVX3::AutopilotInputSensorBangBang::_PositionMinimum;

// Class Implementation
using AVX3::AutopilotInputSensorBangBang;


bool AutopilotInputSensorBangBang::ParametersAreSupported( TimeIntervalShort inputSlewRate )
{
    return IsInRange( inputSlewRate );
}


AutopilotInputSensorBangBang::AutopilotInputSensorBangBang( HWMap::InputPin portPin,
                                                            HWMap::InputPin starboardPin,
                                                            TimeIntervalShort inputSlewRate,
                                                            TimeInterval updateTime ) :
    _PortPin( portPin ),
    _StarboardPin( starboardPin ),
    _positionStep( 0 )
{
    _DEBUG_ASSERT_( (portPin != HWMap::ChannelNone) && (starboardPin != HWMap::ChannelNone) );
    Status = ( (portPin != HWMap::ChannelNone) &&
                (starboardPin != HWMap::ChannelNone) &&
                IsInRange( updateTime ) &&
                ParametersAreSupported( inputSlewRate ) )
            ? ErrorOK : ErrorInvalid;
    if ( Status == ErrorOK )
    {
        _positionStep = CalculatePositionStep( inputSlewRate, updateTime );
    }
    // Initialise to Mid-Point (steer straight)
    // We have to do this here for this Sensor - we can't leave it at 'Errpr' until the first
    // call to UpdateInput() due to the way it works. It MUST start from 'Centered'.
    _input = SignalBipolar( 0 );
}


void AutopilotInputSensorBangBang::UpdateInput( bool isActivated )
{
    if ( !isActivated )
    {
        // Re-Set to Mid-Point (steer straight)
        _input = SignalBipolar(0);
    }
    else
    {
        // Read hardware to determine position value - default to 'No change'
        bool port = false;
        bool stbd = false;
        (void)HAL::ReadPin( _PortPin, port, true );
        (void)HAL::ReadPin( _StarboardPin, stbd, true );

        if ( port && !stbd )
        {
            int32_t newPosition = (int32_t)_input - _positionStep;

            if ( newPosition < _PositionMinimum )
            {
                _input = _PositionMinimum;
            }
            else
            {
                _input = (SignalBipolar)newPosition;
            }
        }
        else if ( stbd && !port )
        {
            int32_t newPosition = (int32_t)_input + _positionStep;

            if ( _PositionMaximum < newPosition )
            {
                _input = _PositionMaximum;
            }
            else
            {
                _input = (SignalBipolar)newPosition;
            }
        }
        else
        {
            // Leave position unchanged
            if ( stbd && port )
            {
                // Autopilot input is faulty
                // PENDING: What to do here???
            }
        }
    }
}


int32_t AutopilotInputSensorBangBang::CalculatePositionStep( TimeIntervalShort slewRate, TimeInterval updateTime )
{
    // Minimum Slew Rate Lock-to-Lock is the Update Time - we can't go faster than that
    return ( _PositionSpan * updateTime ) / Math::Max( Convert::TypeTo<TimeInterval>( slewRate ), updateTime );
}
