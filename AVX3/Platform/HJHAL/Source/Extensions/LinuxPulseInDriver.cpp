/// Linux implementation of PulseInDriver.
///

// Includes
#include "HJHAL/Extensions/LinuxPulseInDriver.h"


using namespace HamJet::Drivers;


// Defines

// Class Implementation

/// LinuxPWMDriver Constructor
///
LinuxPulseInDriver::LinuxPulseInDriver( uint32_t port, LinuxPulseInDataHandler& dataHandler ) :
    _port( port ),
    _dataHandler( dataHandler )
{
}

bool LinuxPulseInDriver::Frequency( uint32_t channel, uint32_t& frequency )
{
    _dataHandler.ReadFrequency( _port, channel, frequency );
    return true;
}

bool LinuxPulseInDriver::DutyCycle( uint32_t channel, uint16_t& dutyCycle )
{
    _dataHandler.ReadDutyCycle( _port, channel, dutyCycle );
    // Scale from centi-percent to 0x0000 - 0xFFFF
    dutyCycle = (uint16_t)( (uint32_t)dutyCycle * (uint32_t)BaseFSD / ( 100 * 100 ) );
    return true;
}