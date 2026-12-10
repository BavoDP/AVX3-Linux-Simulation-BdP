/// Win32 implementation of the ISL28023 ADC Driver.
/// Required so that we can change Channel ranges and report Voltages correctly.
///

// Includes
#include "HJHAL/Extensions/Win32ISL28023ADCDriver.h"

#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


// Constant Data
namespace
{
    // The ADC channels provided by an ISL28023 chip
    enum Channel : uint_fast16_t
    {
        READ_VBUS = 0,          // 16-bit unsigned value; 1mV / bit
        READ_VSENSE = 1,        // 16-bit signed value; scaled to 1 uV / bit
        READ_VBUS_AUX = 2,      // 16-bit unsigned value; scaled to 1 mV / bit
        READ_VSENSE_AUX = 3,    // 16-bit signed value; scaled to 1 uV / bit
        READ_TEMP = 4,          // 16-bit signed value; scaled to 0.1 degrees C / bit
        Count
    };

    // FSV is per-channel, and constant for each channel.
    // NOTE that Simulation receives the already "scaled" value from the H/W Emulators (see the *real* ISL28023ADCDriver for more information).
    // So in the case of VSENSE for example, it is the responsibility of the H/W Emulator to present the reading in 1 uV / bit and not the
    // device's actual value of 2.5uV / bit.
    // Personally I don't like this as the IPC ADC Message is limited to `uint16_t` - and the scaling means we either need bipolar `int32_t`
    // (-81918 - +81917) OR we limit ourselves to 16-bit ranges (-32768 - +32767). NOTE that current HWEs ONLY support unsigned values (0 - 65535).
    // So the HWE is effectively being limited by the IPC transfer and can't expose the full range capability of the actual device.
    // It would be far better if the HWE could simply emulate the registers of a *real* ISL28023 and this driver did the same scaling
    // as the *real* ISL28023ADCDriver.
    // But there's a LOT of work to change that...
    const VoltageBipolarLong ChannelRanges[Channel::Count] =
    {
        // 16-bit unsigned value; 1mV / bit
        VoltageBipolarLong::FromConstant( 65.535f ),
        // 16-bit signed value; 2.5uV / bit, scaled to 1 uV / bit - Emulation forces unsigned 0-65535 range (relative to ADCDriver::BaseFSD)
        VoltageBipolarLong::FromConstant( 0.065535f ),
        // 16-bit unsigned value; 100uV / bit, scaled to 1 mV / bit
        VoltageBipolarLong::FromConstant( 65.535f ),
        // 16-bit signed value; 2.5uV / bit, scaled to 1 uV / bit - Emulation forces unsigned 0-65535 range (relative to ADCDriver::BaseFSD)
        VoltageBipolarLong::FromConstant( 0.065535f ),
        // 16-bit signed value; 0.016 degrees C / bit, scaled to 0.1 degrees C / bit
        VoltageBipolarLong::NotFitted
    };
}
// Anonymous namespace


// Class Implementation

VoltageBipolarLong Win32ISL28023ADCDriver::FullScaleVoltage( uint_fast16_t channel ) const
{
    if ( channel >= Channel::Count )
    {
        return VoltageBipolarLong::Error;
    }
    return ChannelRanges[channel];
}
