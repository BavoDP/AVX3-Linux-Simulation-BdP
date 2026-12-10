/// Automatic Gearbox Demand StateMachine
///
/// Based on various inputs this determines the automatic gearbox demand a user is requesting
///

#pragma once

//Includes
#include "GenericGearboxDemandSTM.h"
#include "BaseAutomaticGearboxDemandSTM.h"

namespace AVX3
{
class AutomaticGearboxDemandSTM : public GenericGearboxDemandSTM, protected BaseAutomaticGearboxDemandSTM
{
public:
    // NOTE that unlike most other STMs in this case the 'Base' uses `protected` inheritance.
    // This is 'cos we instead expose the required functions via the `GenericGearboxDemandSTM` interface so we can use polymorphism
    // between Manual and Automatic Gearbox control.
    // However at this stage we still need to expose the `Signal` enum publicly, so we do that explicitly here.
    // PENDING BstJ: Should we add a Generic `Signal` enum to `GenericGearboxDemandSTM` so we can common-ise all the 'SignalEmitted()' Handlers???
    using Signal = BaseAutomaticGearboxDemandSTM::Signal;

    AutomaticGearboxDemandSTM() :
        // Default to "no delay" if never set
        _disengageDelayTime( 0 ),
        _autoEngageIsDisabled( false )
    {
        StartMachine();
    }

    ~AutomaticGearboxDemandSTM() override;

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

    void GearboxFitted() override { BaseAutomaticGearboxDemandSTM::GearboxFitted(); }
    void ForceNotFitted() override { BaseAutomaticGearboxDemandSTM::ForceNotFitted(); }

    /// Handle a ButtonEvent from a Gearbox Button
    ///
    void HandleGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive ) override;

    void Update( HamJet::Types::HJTypes::GearboxState gearboxFeedbackState,
                 bool forceNeutral, bool allowForceUnknown ) override;

    void Update( HamJet::Types::HJTypes::GearboxState gearboxOutputState,
                 bool propulsionLineNotUnderControl ) override;

    void Update( HamJet::Types::HJTypes::GearboxState gearboxDemandState ) override;

    void Command( HamJet::Types::HJTypes::GearboxState gearboxCommandState,
                  HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

    bool AutoEngageEnabled() const override { return !_autoEngageIsDisabled; }

    void SetAutoEngage( bool engage, bool disableAutoEngage ) override;
    void SetDisengageDelayTime( HamJet::Types::HJTypes::TimeInterval delayTime ) override;
    void SetGearChangeWaitTime( HamJet::Types::HJTypes::TimeInterval waitTime ) override;

    /// Provide Unit Test access to the 'protected' GetState() function
    ///
    BaseAutomaticGearboxDemandSTM::State GetState() { return BaseAutomaticGearboxDemandSTM::GetState(); }

    // Overridden as Automatic Gearboxes are only ever available
    // when auto-engage is not being force-disabled
    void SetGearboxButtonAvailable( bool available ) override { _gearboxButtonAvailable = available && !_autoEngageIsDisabled; }

protected:
    // STM Activity Functions
    void StartWaitForGearChangeTimer() override
    {
        // NOTE that Expiry Timers are limited to INT32_MAX ms (approx. 24.855 days) BUT the TimeInterval type that we set the
        // values from is limited to 65.5 s (or 65.535 if 'NotFitted')...
        if ( InDemandNeutralAuto() )
        {
            _waitForGearChangeTimer.Start( _waitTime + _disengageDelayTime );
        }
        else
        {
            _waitForGearChangeTimer.Start( _waitTime );
        }
        // NOTE that for this Demand STM there is no wait time applied when going to N (i.e. *proper* N).
        // It will not time-out and will demand it FOREVER!
    }
    void StopWaitForGearChangeTimer() override { _waitForGearChangeTimer.Stop(); }

    // STM Guard Conditions
    bool GearboxButtonIsAvailable() override { return _gearboxButtonAvailable; }
    bool BackflushIsAvailable() override { return _backflushAvailable; }
    bool IsStoppedOrNotOverridden() override;

private:
    /// Passes on state changes actioned by the Base state machine to any handlers.
    ///
    /// @attribute Trigger(AutomaticGearboxDemandSTMStateChanged, Function)
    ///
    static void StateChanged( State previous, State current );

    /// Passes on signals emitted by the Base state machine to any handlers.
    ///
    /// @attribute Trigger(AutomaticGearboxDemandSTMSignal, Function)
    ///
    static void SignalEmitted( HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal );

    uint32_t _disengageDelayTime;

    bool _autoEngageIsDisabled;

};

}
// namespace AVX3
