/// A mock implementation of a RTCDriver for use in Unit Tests.
///
/// @file   MockRTCDriver.mock.cpp
/// @date   11/10/2019
///

#include "HJHAL/Dummies/MockRTCDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


// RTCDriver mock implementation

MockRTCDriver::MockRTCDriver() :
    _currentTime( UnixTime::NotFitted ),
    _currentCentiSeconds( CentiSeconds::NotFitted )
{
    // Status is 'ErrorNotInitialised'
}

bool MockRTCDriver::Time( UnixTime& time, CentiSeconds& centiSeconds ) const
{
    if ( _status == ErrorNo::ErrorOK )
    {
        time = _currentTime;
        centiSeconds = _currentCentiSeconds;

        return true;
    }
    return false;
}

bool MockRTCDriver::SetTime( UnixTime time, CentiSeconds centiSeconds )
{
    if ( IsInRange( time ) && IsInRange( centiSeconds ) )
    {
        _currentTime = time;
        _currentCentiSeconds = centiSeconds;
        _status = ErrorNo::ErrorOK;
        return true;
    }
    return false;
}


void MockRTCDriver::Advance( uint32_t seconds )
{
    if ( IsInRange( _currentTime ) )
    {
        _currentTime = _currentTime + seconds;
    }

    _status = ( IsInRange( _currentTime ) && IsInRange( _currentCentiSeconds ) ) ? ErrorNo::ErrorOK
                                                                                : ErrorNo::ErrorInvalid;
}

// Make it all bung...
void MockRTCDriver::Invalidate()
{
    _currentTime = UnixTime::Error;
    _currentCentiSeconds = CentiSeconds::Error;
    _status = ErrorNo::ErrorInvalid;
}
