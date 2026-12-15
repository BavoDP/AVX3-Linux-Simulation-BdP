/// Win32 implementation of the ISL28023 ADC Driver.
/// Required so that we can change Channel ranges and report Voltages correctly.
///

#pragma once

// Includes
#include "Win32ADCDriver.h"


// Types

namespace HamJet::Drivers
{
    /// Win32 implementation of ISL28023 ADC Driver.
    /// Required so that we can report Channel ranges and therefore Voltages correctly.
    ///
    class Win32ISL28023ADCDriver : public Win32ADCDriver
    {
    public:
        Win32ISL28023ADCDriver( uint16_t port, IWin32ADCDataHandler& dataHandler ) :
            Win32ADCDriver( port, dataHandler, HamJet::Types::HJTypes::Voltage::Maximum )
        { }


        /// Report the full-scale voltage of a specified channel.
        /// THIS is where the magic happens!
        ///
        /// @see ADCDriver::FullScaleVoltage()
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override;

    protected:
        /// 'IsBipolar()' will essentially have no effect as this is natively a 16-bit ADC - but it is correct(ish) to call it a Bipolar ADC...
        bool IsBipolar() const override { return true; }

    };

}
// namespace HamJet::Drivers
