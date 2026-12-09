/// Win32 implementation of DAC Driver.
///
/// @file   Win32DACDriver.h
/// @date   03/06/2016
///

// Includes
#include "HJHAL/Extensions/Win32DACDriver.h"

#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace Drivers 
{

Win32DACDriver::Win32DACDriver( uint16_t port, Win32DACDataHandler& dataHandler )
    : _port(port), _dataHandler(dataHandler), _disabledChannels(0)
{
}

    /// Enable the selected DAC channel. Disabled channels are equivalent to
    /// 0 (i.e - steady inactive state).
    ///
    /// @param  channel     Channel to enable/disable.
    /// @param  enable      True to enable, false to disable
    ///
void Win32DACDriver::Enable(uint16_t channel, bool enable)
{
    _disabledChannels = (_disabledChannels & ~(1 << channel)) | (!enable << channel);
    
    if (!enable)
    {
        Set(channel, 0);
    }
}

void Win32DACDriver::Set(uint16_t channel, uint16_t value)
{
    if ((_disabledChannels & (1 << channel)) == 0)
    {
        _dataHandler.Set(_port, channel, value);
    }
    else
    {
        // Do nothing, channel is disabled.
    }
}

void Win32DACDriver::Flush()
{
    // Driver currently doesn't need flushing, commands are 
    // sent when set.
}

} // namespace HamJet
} // namespace Drivers