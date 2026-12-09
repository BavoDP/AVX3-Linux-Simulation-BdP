/// Manages dual port status lamps.
///
/// A lamp is defined as one or more indicators which may encode more state information
/// than a simple on/off by using several indicator configurations and/or time dependent
/// flashing behaviour.
///
/// In this case the Status Lamp consists of TWO red and green indicators, each with a flashing pattern
/// to display different activity and error cases.
///

#pragma once

// Includes
#include "GPIOIndicator.h"
#include "OperatingConditionSTM.h"


namespace AVX3
{
    // Types
    class DualPortStatusLamp
    {
    public:
        /// Initialise the StatusLamp with hardware output pins for the Indicators that it will use
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin greenPort1, HamJet::Drivers::HWMap::OutputPin redPort1,
                          HamJet::Drivers::HWMap::OutputPin greenPort2, HamJet::Drivers::HWMap::OutputPin redPort2 );

        /// Handler for changes to the operating condition which effects what is being
        /// displayed by the indicators
        ///
        /// @param psignallingSTM  Pointer to the STM calling the trigger
        /// @param previous        The Previous state of the STM
        /// @param current         The Current state of the STM
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

    private:
        // Private & deleted constructor & destructor as this is a static class
        DualPortStatusLamp() = delete;
        ~DualPortStatusLamp() = delete;

        static GPIOIndicator _greenPort1Indicator;
        static GPIOIndicator _redPort1Indicator;
        static GPIOIndicator _greenPort2Indicator;
        static GPIOIndicator _redPort2Indicator;

        static FlashableIndicator _flashableGreenPort1Indicator;
        static FlashableIndicator _flashableRedPort1Indicator;
        static FlashableIndicator _flashableGreenPort2Indicator;
        static FlashableIndicator _flashableRedPort2Indicator;
    };

}
// namespace AVX3
