/// Common class for handling button events on a control panel with all buttons.
/// Used to determine the propulsion line demands from button inputs.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "GearboxDemandSTM.h"
#include "IncDecBuffer.h"

// Defines

// Types
namespace AVX3
{
    class ControlPanel
    {
    public:
        ControlPanel( GearboxDemandSTM* pgearboxDemandStateMachine = nullptr, uint_fast8_t propulsionLineCount = 1 );

        void SetShaftEngagementControlIsFitted( bool isFitted );

        void SetBackflushIsAvailable( bool isAvailable );

        void SetGearChangeWaitTime( HamJet::Types::HJTypes::TimeInterval waitTime );

        void SetGearboxButtonIsAvailable( bool isAvailable );

        void HandleShaftEngagementOutput( HamJet::Types::HJTypes::GearboxState output, HamJet::Types::AVX3Types::PropulsionLineMode mode,
                                          HamJet::Types::AVX3Types::PropulsionLineMode panelControlMode );

        void Tick();

        void HandleShaftEngagementFeedback( HamJet::Types::HJTypes::GearboxState feedback,
                                            bool isForcingNeutral,
                                            bool propulsionLineIsUnderPanelControl );

        // Button Handlers: will return true if there is something to send
        bool HandleSteeringButtonEvent( HamJet::Types::HJTypes::ButtonEvent plusButtonEvent,
                                        HamJet::Types::HJTypes::ButtonEvent minusButtonEvent );

        bool HandleReverseButtonEvent( HamJet::Types::HJTypes::ButtonEvent plusButtonEvent,
                                       HamJet::Types::HJTypes::ButtonEvent minusButtonEvent );

        bool HandleRPMButtonEvent( HamJet::Types::HJTypes::ButtonEvent plusButtonEvent,
                                   HamJet::Types::HJTypes::ButtonState plusButtonState,
                                   HamJet::Types::HJTypes::ButtonEvent minusButtonEvent,
                                   HamJet::Types::HJTypes::ButtonState minusButtonState );

        void HandleGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent gearboxButtonEvent,
                                       bool gearboxButtonInactive );

        // Demand Accessors:
        HamJet::Types::HJTypes::IncDec SteeringDemand() const;

        HamJet::Types::HJTypes::IncDec ReverseDemand() const;

        /// This Throttle Demand is used to drive the Primary/Secondary throttles,
        /// NOT the Increment/Decrement throttle.
        HamJet::Types::HJTypes::IncDec ThrottleDemand() const;

        HamJet::Types::HJTypes::GearboxState GearboxDemand() const;

        /// These Throttle Demands get passed straight through
        /// to the Increment/Decrement throttle and don't affect
        /// Primary/Secondary Throttles at all.
        HamJet::Types::HJTypes::Discrete ThrottleIncrement() const;
        HamJet::Types::HJTypes::Discrete ThrottleDecrement() const;

        // Message control:
        bool DemandsShouldBeSentImmediately() const;

        void RegisterDemandsSent();

        /// Set the number of propulsion lines this Control Panel manages.
        void SetPropulsionLineCount( uint_fast8_t count );

    private:
        HamJet::Types::HJTypes::IncDec InterpretIncDecButtonEvent( HamJet::Types::HJTypes::ButtonEvent plusButtonEvent,
                                                                   HamJet::Types::HJTypes::ButtonEvent minusButtonEvent );

        bool ButtonWasPressed( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        HamJet::Types::HJTypes::Discrete ButtonIsPressed( HamJet::Types::HJTypes::ButtonState buttonState );

        // Demands:
        GearboxDemandSTM* _pgearboxDemandStateMachine;
        IncDecBuffer _steeringDemand;
        IncDecBuffer _reverseDemand;
        IncDecBuffer _throttleDemand;
        HamJet::Types::HJTypes::Discrete _throttleIncrement;
        HamJet::Types::HJTypes::Discrete _throttleDecrement;

        uint8_t _propulsionLineCount;
        uint8_t _sendCount;
    };
}


