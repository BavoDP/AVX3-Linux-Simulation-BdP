/// Win32 implementation of AAC Driver.
///

// Includes
#include "HJHAL/Extensions/Win32AACDriver.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;


// Class Implementation
using namespace HamJet::Drivers;

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr Voltage Win32AACDriver::_TwoVoltsFive;
constexpr Voltage Win32AACDriver::_FiveVolts;
constexpr Voltage Win32AACDriver::_SixVolts;
constexpr Voltage Win32AACDriver::_TenVolts;
constexpr Voltage Win32AACDriver::_TwelveVolts;
constexpr CurrentUltraLow Win32AACDriver::_ZeroMilliAmps;
constexpr CurrentUltraLow Win32AACDriver::_FourMilliAmps;
constexpr CurrentUltraLow Win32AACDriver::_TwentyMilliAmps;
constexpr CurrentUltraLow Win32AACDriver::_TwentyFourMilliAmps;


Win32AACDriver::Win32AACDriver( uint16_t port, Win32AACDataHandler& dataHandler ) :
    _port( port ), _dataHandler( dataHandler )
{ }

/// @see    AACDriver::Enable()
///
bool Win32AACDriver::Enable( uint16_t channel, bool enable )
{
    _enabled = ( _mode != AACMode::Unconfigured ) ? enable : false;

    _dataHandler.Configure( _port, channel, static_cast<uint16_t>( _mode ), _enabled );

    return ( _mode != AACMode::Unconfigured );
}

void Win32AACDriver::Flush()
{
    // Driver currently doesn't need flushing, commands are sent when set.
}

bool Win32AACDriver::ConfigureOutput( uint16_t channel, Voltage& maxVoltage, bool isBipolar )
{
    (void)channel;
    if ( ( maxVoltage <= _TwoVoltsFive ) && isBipolar )
    {
        maxVoltage = _TwoVoltsFive;
        _mode = AACMode::OutputPlusMinus2V5;
    }
    else if ( maxVoltage <= _FiveVolts )
    {
        maxVoltage = _FiveVolts;
        _mode = isBipolar ? AACMode::OutputPlusMinus5V : AACMode::Output0to5V;
    }
    else if ( maxVoltage <= _SixVolts )
    {
        maxVoltage = _SixVolts;
        _mode = isBipolar ? AACMode::OutputPlusMinus6V : AACMode::Output0to6V;
    }
    else if ( maxVoltage <= _TenVolts )
    {
        maxVoltage = _TenVolts;
        _mode = isBipolar ? AACMode::OutputPlusMinus10V : AACMode::Output0to10V;
    }
    else if ( maxVoltage <= _TwelveVolts )
    {
        maxVoltage = _TwelveVolts;
        _mode = isBipolar ? AACMode::OutputPlusMinus12V : AACMode::Output0to12V;
    }
    else
    {
        maxVoltage = Voltage::Error;
        _mode = AACMode::Unconfigured;
        _enabled = false;
    }
    _dataHandler.Configure( _port, channel, static_cast<uint16_t>( _mode ), _enabled );
    return ( _mode != AACMode::Unconfigured );
}

bool Win32AACDriver::ConfigureOutput( uint16_t channel, CurrentUltraLow& minCurrent, CurrentUltraLow& maxCurrent )
{
    (void)channel;
    if ( maxCurrent <= _TwentyMilliAmps )
    {
        maxCurrent = _TwentyMilliAmps;
        // 4-20 mA Range
        if ( _FourMilliAmps <= minCurrent )
        {
            minCurrent = _FourMilliAmps;
            _mode = AACMode::Output4to20mA;
        }
        // 0-20 mA Range
        else
        {
            minCurrent = _ZeroMilliAmps;
            _mode = AACMode::Output0to20mA;
        }
    }
    // 0-24 mA Range
    else if ( maxCurrent <= _TwentyFourMilliAmps )
    {
        maxCurrent = _TwentyFourMilliAmps;
        minCurrent = _ZeroMilliAmps;
        _mode = AACMode::Output0to24mA;
    }
    else
    {
        minCurrent = maxCurrent = CurrentUltraLow::Error;
        _mode = AACMode::Unconfigured;
        _enabled = false;
    }
    _dataHandler.Configure( _port, channel, static_cast<uint16_t>( _mode ), _enabled );
    return ( _mode != AACMode::Unconfigured );
}
