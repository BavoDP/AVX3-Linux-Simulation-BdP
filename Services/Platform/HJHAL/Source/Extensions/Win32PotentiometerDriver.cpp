/// Win32 implementation of Potentiometer Driver.
///

// Includes
#include "HJHAL/Extensions/Win32PotentiometerDriver.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
Win32PotentiometerDriver::Win32PotentiometerDriver( uint16_t port, Win32PotentiometerDataHandler& dataHandler ) :
    _port( port ), _dataHandler( dataHandler ), _disabledChannels( 0 )
{ }

/// Enable the selected Potentiometer channel. Disabled channels are equivalent to 0 (i.e - steady inactive state).
///
/// @param  channel     Channel to enable/disable.
/// @param  enable      True to enable, false to disable
///
/// @return True on success, False on failure
///
bool Win32PotentiometerDriver::Enable(uint16_t channel, bool enable)
{
    _disabledChannels = ( _disabledChannels & ~( 1 << channel ) ) | ( !enable << channel );

    if ( !enable )
    {
        return Set( channel, 0 );
    }
    return true;
}

bool Win32PotentiometerDriver::Set(uint16_t channel, uint16_t value)
{
    uint16_t normalisedValue = DenormaliseFromBaseFSD( value );

    if ( ( _disabledChannels & ( 1 << channel ) ) == 0 )
    {
        _dataHandler.Set( _port, channel, normalisedValue );
        return true;
    }
    else
    {
        // Do nothing, channel is disabled
    }
    return false;
}

bool Win32PotentiometerDriver::Commit(uint16_t channel, uint16_t value)
{
    // Doesn't do anything extra under Win32
    return Set( channel, value );
}

void Win32PotentiometerDriver::Flush()
{
    // Driver currently doesn't need flushing, commands are sent when set
}

}
}
// namespace HamJet::Drivers