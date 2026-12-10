/// Gearbox Demand StateMachine
///
/// Based on various inputs this determines the gearbox demand a user is requesting
///
#pragma once

//Includes
#include "GenericGearboxDemandSTM.h"
#include "BaseGearboxDemandSTM.h"


namespace AVX3
{
class GearboxDemandSTM : public GenericGearboxDemandSTM, protected BaseGearboxDemandSTM
{
public:
    // NOTE that unlike most other STMs in this case the 'Base' uses `protected` inheritance.
    // This is 'cos we instead expose the required functions via the `GenericGearboxDemandSTM` interface so we can use polymorphism
    // between Manual and Automatic Gearbox control.
    // However at this stage we still need to expose the `Signal` enum publicly, so we do that explicitly here.
    // PENDING BstJ: Should we add a Generic `Signal` enum to `GenericGearboxDemandSTM` so we can common-ise all the 'SignalEmitted()' Handlers???
    using Signal = BaseGearboxDemandSTM::Signal;

    GearboxDemandSTM()
    {
        StartMachine();
    }

    ~GearboxDemandSTM() override;

    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function.
    ///
    void Emit( Signal signal ) const override { SignalEmitted( _location, signal ); }


    HamJet::Types::HJTypes::GearboxState GearboxDemand() const override;

    /// Check to see whether any timers have expired and do the relevant action
    ///
    void CheckExpiry() override;

    void GearboxFitted() override { BaseGearboxDemandSTM::GearboxFitted(); }
    void ForceNotFitted() override { BaseGearboxDemandSTM::ForceNotFitted(); }

    /// Handle a ButtonEvent from a Gearbox Button
    /// If the ButtonEvent is None, but the gearboxButton is Inactive (Up or Unknown) we should stop demanding Backflush
    ///
    void HandleGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive ) override;

    void Update( HamJet::Types::HJTypes::GearboxState gearboxFeedbackState,
                 bool forceNeutral,
                 bool allowForceUnknown ) override;

    void Update( HamJet::Types::HJTypes::GearboxState gearboxOutputState,
                 bool propulsionLineNotUnderControl ) override;

    void Update( HamJet::Types::HJTypes::GearboxState gearboxDemandState ) override;

    void Command( HamJet::Types::HJTypes::GearboxState gearboxCommandState,
                  HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

    /// Provide Unit Test access to the 'protected' GetState() function
    ///
    BaseGearboxDemandSTM::State GetState() const override { return BaseGearboxDemandSTM::GetState(); }
protected:
    // STM Activity Functions
    void StartWaitForGearChangeTimer() override { _waitForGearChangeTimer.Start( _waitTime ); }
    void StopWaitForGearChangeTimer() override { _waitForGearChangeTimer.Stop(); }

    // STM Guard Conditions
    bool GearboxButtonIsAvailable() override { return _gearboxButtonAvailable; }
    bool BackflushIsAvailable() override { return _backflushAvailable; }

private:
    /// Passes on signals emitted by the Base state machine to any handlers.
    ///
    /// @attribute Trigger(GearboxDemandSTMSignal, Function)
    ///
    static void SignalEmitted( HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal );

};

}
// namespace AVX3
