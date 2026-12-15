/// Win32 implementation of the PCA9532 combined PWM/GPIO Driver.
/// It masquerades as BOTH a Win32 GPIO Driver AND a Win32 PWM Driver.
/// It is initialized like a Win32 GPIO Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32PCA9532PWMGPIODriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;


// Defines

// Class Implementation

/// Win32PCA9532PWMGPIODriver Constructor
///
Win32PCA9532PWMGPIODriver::Win32PCA9532PWMGPIODriver( uint16_t port, Win32Config* pconfigs, uint32_t nconfigs, Win32GPIODataHandler& dataHandler ):
    PWMDriver(),
    Win32GPIODriver( port, pconfigs, nconfigs, dataHandler ),
    _frequency( MaxFrequencyLimit ),
    _pwmPort( UINT16_MAX ),
    _ppwmPipe( nullptr )
{
    for ( uint8_t i = 0; i < NUM_ELEMS(_enable); i++ )
    {
        _enable[i] = false;
    }
    for ( uint8_t i = 0; i < NUM_ELEMS(_dutyCycle); i++ )
    {
        _dutyCycle[i] = 0;
    }
}

void Win32PCA9532PWMGPIODriver::SetupPWMDriver( uint16_t pwmPort, Win32PWMDataHandler* ppwmPipe )
{
    _pwmPort = pwmPort;
    _ppwmPipe = ppwmPipe;
}

bool Win32PCA9532PWMGPIODriver::Enable( uint16_t channel, bool enable )
{
    _DEBUG_ASSERT_( channel < _nconfigs );
    if ( channel >= _nconfigs )
    {
        PWMDriver::_status = ErrorNo::ErrorIllegal;
        return false;
    }

    uint16_t dutyCycle;
    bool doWrite = false;

    if ( (_configs[channel].Config & (Config::Type + Config::Alternate)) == (Config::TypeAlternate + Config::Alternate0) )
    {
        _enable[channel] = enable;
        dutyCycle = _dutyCycle[0];
        doWrite = true;
    }
    else if ( (_configs[channel].Config & (Config::Type + Config::Alternate)) == (Config::TypeAlternate + Config::Alternate1) )
    {
        _enable[channel] = enable;
        dutyCycle = _dutyCycle[1];
        doWrite = true;
    }
    else
    {
        // Do nothing - not a PWM Pin...
    }

    if ( doWrite && _ppwmPipe != nullptr )
    {
        // Update the selected Channel
        _ppwmPipe->Write( _pwmPort, channel, _enable[channel], _frequency, dutyCycle );
        PWMDriver::_status = ErrorNo::ErrorOK;
        return true;
    }
    PWMDriver::_status = ErrorNo::ErrorIllegal;
    return false;
}

bool Win32PCA9532PWMGPIODriver::SetFrequency( uint32_t hertz )
{
    if ( MinFrequencyLimit <= hertz && hertz <= MaxFrequencyLimit )
    {
        _frequency = hertz;
        PWMDriver::_status = ErrorNo::ErrorOK;
        // PENDING:(WLF:) This should really re-write ALL the PWM channels, but I can't be arsed...
        return true;
    }
    PWMDriver::_status = ErrorNo::ErrorIllegal;
    return false;
}

bool Win32PCA9532PWMGPIODriver::SetDutyCycle( uint16_t channel, uint16_t dutyCycle )
{
    _DEBUG_ASSERT_( channel < _nconfigs );
    if ( channel >= _nconfigs )
    {
        PWMDriver::_status = ErrorNo::ErrorIllegal;
        return false;
    }

    GPIODriver::Config matchingConfig = Config::DefaultConfig;
    bool doWrite = false;

    // NOTE: We only update if the Duty Cycle has CHANGED!
    // This stops us writing ALL channels repeatedly over and over and over again when PWM Indicators are Ramping...
    // Each channel gets updated regularly by Enable() anyway...
    if ( (_configs[channel].Config & (Config::Type + Config::Alternate)) == (Config::TypeAlternate + Config::Alternate0) )
    {
        doWrite = _dutyCycle[0] != dutyCycle;
        _dutyCycle[0] = dutyCycle;
        matchingConfig = (GPIODriver::Config)(Config::TypeAlternate + Config::Alternate0);
    }
    else if ( (_configs[channel].Config & (Config::Type + Config::Alternate)) == (Config::TypeAlternate + Config::Alternate1) )
    {
        doWrite = _dutyCycle[1] != dutyCycle;
        _dutyCycle[1] = dutyCycle;
        matchingConfig = (GPIODriver::Config)(Config::TypeAlternate + Config::Alternate1);
    }
    else
    {
        // Do nothing - not a PWM Pin...
    }

    if ( (matchingConfig != Config::DefaultConfig) && (_ppwmPipe != nullptr) )
    {
        if ( doWrite )
        {
            // Update ALL Channels on the same PWM as the selected Channel
            for ( uint_fast8_t i = 0; i < NUM_ELEMS(_enable); i++ )
            {
                if ( (_configs[i].Config & (Config::Type + Config::Alternate)) == matchingConfig )
                {
                    _ppwmPipe->Write( _pwmPort, i, _enable[i], _frequency, dutyCycle );
                }
            }
        }
        PWMDriver::_status = ErrorNo::ErrorOK;
        return true;
    }
    PWMDriver::_status = ErrorNo::ErrorIllegal;
    return false;
}
