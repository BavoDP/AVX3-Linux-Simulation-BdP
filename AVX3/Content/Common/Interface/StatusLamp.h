/// Manages a single status lamp owned by a node.
///
/// A lamp is defined as one or more indicators which may encode more state information
/// than a simple on/off by using several indicator configurations and/or time dependent
/// flashing behaviour.
///
/// In this case the Status Lamp consists of a red and green indicator, each with a flashing pattern
/// to display different activity and error cases.
///

#pragma once

// Includes
#include "GPIOIndicator.h"
#include "OperatingConditionSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"


namespace AVX3
{
    // Types
    class StatusLamp
    {
    public:
        /// Initialise the StatusLamp with hardware output pins for the Indicators that it will use
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin green, HamJet::Drivers::HWMap::OutputPin red );

        /// @attribute Handler(CommandTick, 200)
        ///
        static void Tick();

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

        /// Handle Lamp Test Command messages to this specific Node.
        /// Can be used to indicate a specific Unit during Binding.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTest)
        ///
        static bool HandleLampTestCommand( const HamJet::Protocols::AVX3Protocol::LampTestParameterPairs& fields,
                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );


    private:
        // Private & deleted constructor & destructor as this is a static class
        StatusLamp() = delete;
        ~StatusLamp() = delete;

        static void UpdatePattern( HamJet::Types::AVX3Types::OperatingCondition operatingCondition );

        static GPIOIndicator _greenIndicator;
        static GPIOIndicator _redIndicator;
        static FlashableIndicator _flashableGreenIndicator;
        static FlashableIndicator _flashableRedIndicator;
        static HamJet::RTE::Timing::ExpiryTimer _lampTestTimer;
    };

}
// namespace AVX3
