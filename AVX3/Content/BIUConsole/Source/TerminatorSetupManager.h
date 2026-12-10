/// TerminatorSetupManager.
///
/// Static class for controlling the TerminatorSetupTM.
/// This class exists as we can not make the TerminatorSetupSTM and BaseTerminatorSetupSTM
/// classes static due to virtual functions.
/// This class creates an instance of a TerminatorSetupSTM and provides static
/// functions to control the Terminator Setup Process.
///
/// In BIUConsole, terminator is set in this order:
/// 1. Boot instruction ( if set )
/// 2. HAL init always set to OFF
/// 3. Node init set to what the boot instruction says ( if set )
/// 4. ParamaterLoaded set to what the parameter says ( if set )
///

#pragma once

// Includes
#include <stdint.h>

#include "TerminatorSetupSTM.h"
#include "OperatingConditionSTM.h"
#include "Indicator.h"
#include "TrackbarIndicator.h"

#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJTypes/Types.h"

// Defines & Macros

// Types

namespace AVX3
{
    class TerminatorSetupManager
    {
    public:
        /// Initialise the required indicators.
        ///
        static void Init();

        /// Whether we are in terminator setup or not.
        ///
        static bool InSetup() { return _terminatorSetupSTM.InInSetup(); };

        /// Handler function for state machine state changes
        ///
        /// @attribute Handler(TerminatorSetupSTMStateChanged, Function)
        ///
        static void HandleStateChanged(BaseTerminatorSetupSTM::State previous, BaseTerminatorSetupSTM::State current);

        /// Handle OperatingConditionSTM Signal
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
            OperatingConditionSTM::State previous,
            OperatingConditionSTM::State current );

        /// Handler local steering buttons pressed event
        ///
        /// @attribute Handler(SteeringButtonsPressed, Function)
        ///
        static void HandleSteeringButtonsPressed();

        /// Handler local backup OnOff button event
        ///
        /// @attribute Handler(OnOffButtonEvent, Function)
        ///
        static void HandleOnOffButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// Handler local backup reverse increment button event
        ///
        /// @attribute Handler(ReverseIncrementButtonEvent, Function)
        ///
        static void HandleReverseIncrementButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// Handler local backup reverse decrement button event
        ///
        /// @attribute Handler(ReverseDecrementButtonEvent, Function)
        ///
        static void HandleReverseDecrementButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    private:
        /// Private constructor as this is a static class
        TerminatorSetupManager() = delete;
        ~TerminatorSetupManager() = delete;

        // 5Hz
        static const uint_fast8_t _FastRateFlashInterval = 200;
        // 2Hz
        static const uint_fast16_t _SlowRateFlashInterval = 500;

        /// Toggle Jet Axis Cross Indicators
        static void ToggleJetAxisCross();

        static TerminatorSetupSTM _terminatorSetupSTM;
        static HamJet::RTE::Patterns::Function<void> _jetAxisFlashingCallback;
        static HamJet::RTE::Timing::Timer _jetAxisFlashingTimer;
    };

}