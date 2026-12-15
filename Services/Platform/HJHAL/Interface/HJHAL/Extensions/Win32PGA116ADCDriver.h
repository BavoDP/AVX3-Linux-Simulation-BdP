/// Win32 implementation of the PGA116 ADC Driver.
/// Required so that we can emulate the Gain ranges and report Voltages correctly.
///

#pragma once

// Includes
#include "Win32ADCDriver.h"


// Types

namespace HamJet::Drivers
{
    /// Win32 implementation of PGA116 ADC Driver.
    /// Required so that we can emulate the Gain ranges and report Voltages correctly.
    ///
    class Win32PGA116ADCDriver : public Win32ADCDriver
    {
    public:
        Win32PGA116ADCDriver( uint16_t port, IWin32ADCDataHandler& dataHandler,
                              HamJet::Types::HJTypes::Voltage fullScaleVoltage ) :
            Win32ADCDriver( port, dataHandler, fullScaleVoltage )
        { }


        /// Report the full-scale voltage of a specified channel.
        /// THIS is where the magic happens!
        ///
        /// @see ADCDriver::FullScaleVoltage()
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override;

    protected:
        /// For this Driver we need to fiddle with the data as it comes in from the Hander.
        /// This is where we apply the Gain.
        bool ReadData( uint16_t port, uint16_t channel, uint16_t& reading ) override;

    };

}
// namespace HamJet::Drivers
