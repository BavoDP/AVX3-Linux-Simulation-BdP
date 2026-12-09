/// Win32 implementation of PulseOutDriver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32PulseOutDriver.h"


using namespace HamJet::Drivers;


// Defines

// Class Implementation

/// Win32PWMDriver Constructor
///
Win32PulseOutDriver::Win32PulseOutDriver( uint32_t port, Win32PulseOutDataHandler& dataHandler ) :
    _port( port ),
    _dataHandler( dataHandler )
{
}

bool Win32PulseOutDriver::SetFrequency( int32_t milliHertz )
{
    _dataHandler.SetFrequency( _port, milliHertz );
    return true;

}

bool Win32PulseOutDriver::SetSequence( const uint16_t* psequence, uint_fast8_t seqLength )
{
    _dataHandler.SetSequence( _port, psequence, seqLength );
    return true;
}