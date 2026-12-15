/// Win32 implementation of PulseInDriver.
///

// Includes
#include "HJHAL/Extensions/Win32PulseInDriver.h"


using namespace HamJet::Drivers;


// Defines

// Class Implementation

/// Win32PWMDriver Constructor
///
Win32PulseInDriver::Win32PulseInDriver( uint32_t port, Win32PulseInDataHandler& dataHandler ) :
    _port( port ),
    _dataHandler( dataHandler )
{
}

bool Win32PulseInDriver::Frequency( uint32_t channel, uint32_t& frequency )
{
    _dataHandler.ReadFrequency( _port, channel, frequency );
    return true;
}

bool Win32PulseInDriver::DutyCycle( uint32_t channel, uint16_t& dutyCycle )
{
    _dataHandler.ReadDutyCycle( _port, channel, dutyCycle );
    // Scale from centi-percent to 0x0000 - 0xFFFF
    dutyCycle = (uint16_t)( (uint32_t)dutyCycle * (uint32_t)BaseFSD / ( 100 * 100 ) );
    return true;
}