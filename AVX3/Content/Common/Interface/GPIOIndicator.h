/// A Flashing Indicator that wraps a single of GPIO channel.
///
/// Currently we have no need for wrapping multiple O/P Pins into a single FlashingIndicator - if we ever do, then feel
/// free to add it. Suggest looking back at past implementations of this class for inspiration (circa Revision @30000).
/// HOWEVER... be aware that if you reinstate the `List`-based implementation, you will need an alternative method of
/// reassigning pins after construction. The Assignment Operator is only allowed 'cos currently construction does NOT call 'new'.
///

#pragma once

// Includes
#include "Indicator.h"

#include "HJHAL/HAL.h"


namespace AVX3
{
    // Types
    class GPIOIndicator : public Indicator
    {
    public:
        /// Create a placeholder GPIOIndicator not assigned to any hardware (and NOT "always enabled").
        /// This must be assigned with the Assignment Operator before use.
        ///
        GPIOIndicator() :
            Indicator( false ),
            _pin( static_cast<HamJet::Drivers::HWMap::OutputPin>( HamJet::Drivers::HWMap::ChannelNone ) )
        { }

        /// Create a GPIOIndicator to wrap a single GPIO channel
        ///
        explicit GPIOIndicator( HamJet::Drivers::HWMap::OutputPin pin, bool alwaysEnabled = false ) :
            Indicator( alwaysEnabled ),
            _pin( pin )
        { }

        /// @see Indicator::SetState
        ///
        void SetState( bool active ) override;

        /// Set the GPIO pin
        ///
        void SetPin( HamJet::Drivers::HWMap::OutputPin pin ) { _pin = pin; };

    private:
        HamJet::Drivers::HWMap::OutputPin _pin;

    };

}
// namespace AVX3
