/// Linux implementation of Potentiometer Driver.
///

// Includes
#include "HJHAL/Extensions/LinuxPotentiometerDriver.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
LinuxPotentiometerDriver::LinuxPotentiometerDriver( uint16_t port, LinuxPotentiometerDataHandler& dataHandler ) :
    _port( port ), _dataHandler( dataHandler ), _disabledChannels( 0 )
{ }

/// Enable the selected Potentiometer channel. Disabled channels are equivalent to 0 (i.e - steady inactive state).
///
/// @param  channel     Channel to enable/disable.
/// @param  enable      True to enable, false to disable
///
/// @return True on success, False on failure
///
bool LinuxPotentiometerDriver::Enable(uint16_t channel, bool enable)
{
    _disabledChannels = ( _disabledChannels & ~( 1 << channel ) ) | ( !enable << channel );

    if ( !enable )
    {
        return Set( channel, 0 );
    }
    return true;
}

bool LinuxPotentiometerDriver::Set(uint16_t channel, uint16_t value)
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

bool LinuxPotentiometerDriver::Commit(uint16_t channel, uint16_t value)
{
    // Doesn't do anything extra under Linux
    return Set( channel, value );
}

void LinuxPotentiometerDriver::Flush()
{
    // Driver currently doesn't need flushing, commands are sent when set
}

}
}
// namespace HamJet::Drivers