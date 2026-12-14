/// Linux implementation of PulseOutDriver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxPulseOutDriver.h"


using namespace HamJet::Drivers;


// Defines

// Class Implementation

/// LinuxPWMDriver Constructor
///
LinuxPulseOutDriver::LinuxPulseOutDriver( uint32_t port, LinuxPulseOutDataHandler& dataHandler ) :
    _port( port ),
    _dataHandler( dataHandler )
{
}

bool LinuxPulseOutDriver::SetFrequency( int32_t milliHertz )
{
    _dataHandler.SetFrequency( _port, milliHertz );
    return true;

}

bool LinuxPulseOutDriver::SetSequence( const uint16_t* psequence, uint_fast8_t seqLength )
{
    _dataHandler.SetSequence( _port, psequence, seqLength );
    return true;
}