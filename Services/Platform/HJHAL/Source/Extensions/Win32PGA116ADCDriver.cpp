/// Win32 implementation of the PGA116 ADC Driver.
/// Required so that we can emulate the Gain ranges and report Voltages correctly.
///

// Includes
#include "HJHAL/Extensions/Win32PGA116ADCDriver.h"

#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;



// Class Implementation

bool Win32PGA116ADCDriver::ReadData( uint16_t port, uint16_t channel, uint16_t& reading )
{
    // Decode the channel number.
    // 'channel' contains the channel number and gain.
    if ( _dataHandler.Read( _port, channel & 0xF0, reading ) )
    {
        // Decode and apply gain - See Gain in *real* PGA116ADCDriver
        reading *= ( 1 << ( channel & 0x0F ) );

        // Now carry on as normal again...
        return true;
    }
    return false;
}


VoltageBipolarLong Win32PGA116ADCDriver::FullScaleVoltage( uint_fast16_t channel ) const
{
    const int32_t gain = 1L << ( channel & 0x0F );

    if ( auto fsv = _FullScaleVoltage;
         IsInRange( fsv ) )
    {
        // For this driver we have to factor in the channel Gain
        return fsv / gain;
    }
    return VoltageBipolarLong::Error;
}
