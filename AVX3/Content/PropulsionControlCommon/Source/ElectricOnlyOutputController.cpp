/// Interface to the Output Controller implementation for Electric-Only vessels
///

#include "HJTypes/Types.h"
#include "ElectricOnlyOutputController.h"

#include "FeedbackManager.h"
#include "PropulsionControlParameters.h"

#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using HamJet::Protocols::AVX3Protocol::PROVISIONALThrottleControllerDetails;


ElectricOnlyOutputController::ElectricOnlyOutputController() :
    _powertrain{},
    _electricMachineIsInLocal{ false },
    _rpmControlIsAvailable{ false },
    _jetShaftIsStopped{ false },
    _isForcingNeutral{ false },
    _wasInFailsafe{ false },
    _signalFailsafe{ false },
    _emWasStoppedInLocal{ false },
    _powerLimitIsActive{ false }
{
}

void ElectricOnlyOutputController::Update( Protected<LinearThrottle> throttleOutput,
                                           Protected<JetShaftRPM> shaftSpeedOutput,
                                           PropulsionLineMode mode,
                                           GearboxState shaftEngagementOutput,
                                           ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                                           bool isExpectedUpdate ) /*override*/
{
    // No need to check `isExpectedUpdate`. None of the code called by this function has any dependence on an expected
    // update period: this implementation of Update will result in the latest, correct Output each time it is called.
    // There are no extra time-dependent ramps or controllers involved (note that _zeroThrustElectricStop has its own independent
    // timer).
    (void)isExpectedUpdate;

    _zeroThrustElectricStop.Update( atZeroThrust,
                                    PropulsionControlParameters::ZeroThrustElectricStopDelay(),
                                    PropulsionControlParameters::CheckEngineStateDelay() );

    _powertrain.UpdateJetShaftFeedback( FeedbackManager::IndicationJetShaftSpeed() );

    // If we are in Failsafe, only exit once the Jet Shaft has stopped. If we do not have a Gearbox, this means that
    // the Electric Machine must have stopped. If we do have a Gearbox, it means that we have successfully disengaged it.
    // PENDING: Do we need to implement the shift inhibit on Electric Machine Feedback to prevent re-engagement on a high-rpm
    // failed-set scenario?
    if ( const auto jetShaftRPM = _powertrain.JetShaftRPMFeedback();
         IsInRange( jetShaftRPM ) )
    {
        // We want to use the jet shaft RPM directly, as we may not have or be able to trust the Electric Machine Feedback in this failure mode.
        _jetShaftIsStopped = PropulsionControl::IsNearZero( Convert::TypeTo<RPMBipolar>( jetShaftRPM.Value ),
                                                            PropulsionControlParameters::ElectricMachineIsStoppedThreshold() );
    }
    else
    {
        _jetShaftIsStopped = false;
    }

    // The order of these updates is important to allow multiple state changes in one step. See the ElectricOnlyPowerModeSTM documentation.
    if ( _powertrain.ElectricMachine().Mode == ElectricMachineMode::RPM )
    {
        _powerModeSTM.ModeOutputIsRPM();
    }
    else
    {
        _powerModeSTM.ModeOutputIsNotRPM();
    }
    if ( _powertrain.ElectricMachineModeFeedback() == ElectricMachineMode::RPM )
    {
        _powerModeSTM.ModeFeedbackIsRPM( _electricMachineIsInLocal );
    }
    else
    {
        _powerModeSTM.ModeFeedbackIsNotRPM( _electricMachineIsInLocal );
    }

    // Check for a condition that requires us to force neutral or throttle shutdown.
    // It's important to do this between checking the mode feedback and checking for
    // jet shaft stopped, as otherwise we can miss doing a force neutral / throttle shutdown if the EM goes to Off
    // unexpectedly and the jet spins down immediately (which can happens in simulation at least).
    bool emStoppedInLocal = _jetShaftIsStopped && _electricMachineIsInLocal;
    bool inFailsafe = _powerModeSTM.Mode() == PropulsionLinePowerMode::Failsafe;
    if ( inFailsafe && !_wasInFailsafe )
    {
        _signalFailsafe = true;
        _isForcingNeutral = true;
    }
    if ( emStoppedInLocal && !_emWasStoppedInLocal )
    {
        _isForcingNeutral = true;
    }
    // else no updates needed
    _emWasStoppedInLocal = emStoppedInLocal;
    _wasInFailsafe = inFailsafe;

    if ( _jetShaftIsStopped )
    {
        _powerModeSTM.JetShaftIsStopped();
    }

    if ( _powerModeSTM.CanDriveElectricMachine() )
    {
        // Just drive like normal:
        UpdateOutputsElectric( shaftSpeedOutput.Limited(), throttleOutput.Limited(), shaftEngagementOutput );
    }
    else
    {
        _powertrain.Disengage();
    }
}

void ElectricOnlyOutputController::UpdateOutputsElectric( JetShaftRPM shaftSpeed, LinearThrottle throttle, GearboxState shaftEngagement )
{
    auto electricMachineRPM = JetShaftRPM{ Zero<RPM> };
    // Leave the Electric Machine output at zero when we're told the output is at zero thrust (Zero Speed, Dead Ahead, Idle) to save power.
    // We don't need to check for Neutral here - that is handled by the Electric Transmission
    if ( !_zeroThrustElectricStop.IsActive() )
    {
        if ( _electricMachineIsInLocal )
        {
            // When in Local: Set RPM Output to Idle (or 0 if in Neutral, but the Powertrain will take care of that).
            electricMachineRPM = JetMechanics::ThrottleOutputToShaftRPMLinear( LinearThrottle{ Zero<PercentageUnipolar> } );
            // Additionally, if the Jet Shaft is stopped while in Local, intercept the shaft engagement and set it to Neutral.
            // This will be followed up eventually by the Demand Controller via IsForcingNeutral.
            if ( _jetShaftIsStopped )
            {
                shaftEngagement = GearboxState::Neutral;
            }
        }
        else
        {
            if ( ( shaftEngagement == GearboxState::Unknown ) &&
                 ( _powertrain.ShaftEngagementFeedback() == GearboxState::Drive ) )
            {
                // Shaft Engagement demand is Unknown.
                // This can happen on loss of the remote system
                // To maintain equivalent behaviour to Diesel vessels, if the shaft was engaged we "fail-set" the shaft-engagement here.
                // We do drop back to Neutral from Backflush though, which Diesel vessels don't do, but a PENDING in
                // GearboxManager suggests they should!
                shaftEngagement = GearboxState::Drive;
            }
            if ( IsInRange( shaftSpeed.Value ) )
            {
                electricMachineRPM = shaftSpeed;
            }
            else if ( IsInRange( throttle.Value ) )
            {
                electricMachineRPM = JetMechanics::ThrottleOutputToShaftRPMLinear( throttle );
            }
            else
            {
                // Throttle output is invalid so we force the throttle to idle,
                // to maintain similar behaviour to a Diesel vessel.
                electricMachineRPM = JetMechanics::ThrottleOutputToShaftRPMLinear( LinearThrottle{ Zero<PercentageUnipolar> } );
            }
        }
    }

    const auto inGearRPM = PropulsionControlParameters::JetShaftSpeedThreshold();

    // If we are in Zero Speed Electric Stop, or have recently re-started, tell the powertrain to
    // report Drive if that's what we're demanding, with no check on RPM.
    // We need to do this because if we report the Shaft Engagement feedback as Neutral we will drop out of ZTES,
    // and also incorrectly flash D->N indicators.
    _powertrain.Update( electricMachineRPM, shaftEngagement, inGearRPM, _zeroThrustElectricStop.HasBeenActiveRecently() );
}

void ElectricOnlyOutputController::HandleElectricMachineFeedbackUpdated( ElectricMachineInterface& owner, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries) - LATCH to the first 'Updated' one we see
    if ( eventFlags.LatchedSourceUpdated )
    {
        _pelectricMachineInterface = &owner;
    }

    // Note: we update feedback even when stopped so that we can command ShaftEngagement for JetSetup.

    const bool electricMachineWasInLocal = _electricMachineIsInLocal;
    // Handle updates and expiries from the latched interface:
    if ( _pelectricMachineInterface != nullptr )
    {
        _powertrain.UpdateElectricMachineFeedback( _pelectricMachineInterface->ModeFeedback().Value( ElectricMachineMode::Unknown ),
                                                   _pelectricMachineInterface->RPMFeedback().Value( RPMBipolar::Error ),
                                                   _pelectricMachineInterface->PowerFeedback().Value( PowerUltraHighBipolar::Error ) );

        _electricMachineIsInLocal = _pelectricMachineInterface->InLocal().Value( false );
        _rpmControlIsAvailable = _pelectricMachineInterface->RPMModeIsAvailable().Value( false );
        _powerLimitIsActive = _pelectricMachineInterface->PowerLimitIsActive().Value( false );
    }
    else
    {
        _powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Unknown, RPMBipolar::Error, PowerUltraHighBipolar::Error );
        _electricMachineIsInLocal = false;
        _rpmControlIsAvailable = false;
        _powerLimitIsActive = false;
    }

    if ( electricMachineWasInLocal != _electricMachineIsInLocal )
    {
        ElectricMachineIsInLocalChanged();
    }
}

GearboxState ElectricOnlyOutputController::PhysicalGearboxOutput() const
{
    return _powertrain.PhysicalGearboxOutput();
}


UpcomingEvent ElectricOnlyOutputController::UpcomingEvent() const /*override*/
{
    auto ConvertMillisecondsToTimeIntervalCoarse = []( uint32_t milliseconds ) -> TimeIntervalShorter
    {
        static_assert( TimeIntervalShorter::Minimum == TimeIntervalShorter::FromConstant( 0 ),
                       "The below code assumes an unsigned type" );
        // If it fails to convert then it must be OutOfRangeHigh, as there is no possibility of OutOfRangeLow, and no other
        // special values encoded in a uint32_t. This depends on it not being clamped to range.
        const auto result = Convert::FractionTo<TimeIntervalShorter>( milliseconds, 1000, false );
        if ( !IsInRange( result ) )
        {
            return TimeIntervalShorter::OutOfRangeHigh;
        }
        else
        {
            return result;
        }
    };

    // Cases where one event is shadowed by another will hopefully be rare, but order these by priority.
    // PENDING: What should be the priority?
    if ( const auto timeRemaining = _zeroThrustElectricStop.TimeRemaining();
         timeRemaining.has_value() )
    {
        // Waiting for ZTES
        return { PropulsionLineEvent::ZeroThrustElectricStop, ConvertMillisecondsToTimeIntervalCoarse( timeRemaining.value() ) };
    }
    // PENDING: Some sensible RPM constant:
    else if ( _zeroThrustElectricStop.IsActive() &&
              ( _powertrain.JetShaftEquivalentElectricMachineRPMFeedback().Value > RPMBipolar::FromConstant( 10 ) ) )
    {
        // Actually spinning down
        return { PropulsionLineEvent::ZeroThrustElectricStop, TimeIntervalShorter::FromConstant( 0 ) };
    }
    else
    {
        // No Event
        return {};
    }
}

JetShaftRPM ElectricOnlyOutputController::ThrottleOutputToShaftRPM( LinearThrottle throttle ) const
{
    // PENDING: Ticket:8699
    //          This was moved from PropulsionOutputController and kept functionally identical in order to avoid regression.
    //          It is very likley this could be rewritten specific to the ElectricOnlyOutputController.
    return ( IsInElectric() &&
             IsInRange( PropulsionControlParameters::IdleElectricRPM() ) &&
             IsInRange( PropulsionControlParameters::MaximumElectricOnlyRPM() ) )
               ? JetMechanics::ThrottleOutputToElectricModeShaftRPM( throttle )
               : JetMechanics::ThrottleOutputToShaftRPMLinear( throttle );
}

// PENDING: Ticket:9907
//LinearThrottle ElectricOnlyOutputController::ShaftRPMToThrottleOutput( JetShaftRPM shaftSpeed ) const

Signal ElectricOnlyOutputController::ThrottleFeedback() const /*override*/
{
    return JetMechanics::ShaftRPMToFeedbackLinear( _powertrain.JetShaftEquivalentElectricMachineRPMFeedback().AbsoluteValue() );
}

HJTypes::RPM ElectricOnlyOutputController::PropulsionRPMFeedback() const
{
    return _powertrain.JetShaftEquivalentElectricMachineRPMFeedback().AbsoluteValue().Value;
}

GearboxState ElectricOnlyOutputController::ShaftEngagementFeedback() const /*override*/
{
    return _powertrain.ShaftEngagementFeedback();
}

bool ElectricOnlyOutputController::ExpectJetShaftRotation() const /*override*/
{
    auto shaftEngagement = ShaftEngagementFeedback();
    bool shaftIsEngaged = ( shaftEngagement == GearboxState::Drive ) ||
        ( shaftEngagement == GearboxState::Backflush );

    // Note we don't check _zeroThrustElectricStop.HasBeenActiveRecently here,
    // the same as we don't apply a timer on the shaft engagement changing to Drive -
    // we expect that callers will apply their own timer based on the appropriate parameter
    return shaftIsEngaged && !_zeroThrustElectricStop.IsActive();
}

bool ElectricOnlyOutputController::ExpectForwardJetShaftRotation() const /*override*/
{
    // Note we don't check _zeroThrustElectricStop.HasBeenActiveRecently here,
    // the same as we don't apply a timer on the shaft engagement changing to Drive -
    // we expect that callers will apply their own timer based on the appropriate parameter
    return ( ShaftEngagementFeedback() == GearboxState::Drive ) && !_zeroThrustElectricStop.IsActive();
}

bool ElectricOnlyOutputController::IsForcingNeutral()
{
    // Force neutral is one-shot. Once we've told someone they need to do it
    // we assume they'll keep trying until it is achieved
    bool forceNeutral = _isForcingNeutral;
    _isForcingNeutral = false;
    return forceNeutral;
}

bool ElectricOnlyOutputController::IsRequestingThrottleShutdown()
{
    // We need to signal a throttle shutdown whenever we are in failsafe,
    // and we need to make sure it is signalled (by someone calling this method) at least once
    bool signalFailsafe = _signalFailsafe;
    _signalFailsafe = false;
    return signalFailsafe || ( _powerModeSTM.Mode() == PropulsionLinePowerMode::Failsafe );
}

GearboxControlStatus ElectricOnlyOutputController::ShaftEngagementControlStatus( PropulsionLineMode mode ) const /*override*/
{
    const bool electricMachineInLocalOK = [=, this]()
    {
        // Deal with the easy case first:
        if ( !ElectricMachineIsInLocal() )
        {
            return true;
        }
        else if ( PropulsionControlParameters::ElectricMachineCoupling() == ElectricMachineCoupling::Gearbox )
        {
            // If an Electric Machine is in Local, we only have Shaft Engagement Control if we can independently control a physical gearbox.
            // It is assumed in this case that the operator is using Electric Machine Local to spin the Electric Machine up properly.
            // PENDING: Parameters. For now, Remote and Backup always disallow control, while Local is hard-coded to allow control in this case.
            // http://hamctl/trac/ticket/9018
            return ( mode == PropulsionLineMode::Local );
        }
        else
        {
            // If the coupling is Direct, we can't do anything with shaft engagement control even if the Parameter would be set to allow us.
            return false;
        }
    }( );

    if ( !electricMachineInLocalOK )
    {
        return GearboxControlStatus::ElectricMachineInLocal;
    }
    else if ( !_rpmControlIsAvailable )
    {
        // This will go false when the Interface has lost comms with the ECS,
        // when we have lost comms with the Interface, and when the ECS reports an inability to control.
        // In all three scenarios, we have no shaft engagement control.
        // This is already factored in to our PowerModeSTM: If we have no RPM control we will remain disengaged no matter what.
        // All this Status does is give some better feedback to the operator, by shifting the denial up to the Demand Controller
        // and allowing a Warning to be triggered.
        return GearboxControlStatus::NoElectricMachineControl;
    }
    else
    {
        return GearboxControlStatus::Available;
    }
}

bool ElectricOnlyOutputController::ShouldForceIncDecIdle() const
{
    // Vessels operating under electric should not alter the RPM until the shaft is engaged, because
    // there will be no indication to the operator what the setpoint is.
    return ( FeedbackManager::ShaftEngagement() == GearboxState::Neutral );
}

void ElectricOnlyOutputController::UpdateHybridPowerModeLimits( RPM& maxElectricRPM,
                                                                RPM& maxDieselRPM,
                                                                RPM& maxGenerationRPM,
                                                                RPM& maxBoostRPM,
                                                                RPMUnipolarCoarse& maximumGenerationPowerRPM ) const
{
    maxElectricRPM = PropulsionControlParameters::MaximumRPM().Value;
}

JetShaftRPM ElectricOnlyOutputController::IdleRPM( const LinearThrottle& minimumThrottle ) const
{
    return JetMechanics::ThrottleOutputToShaftRPMLinear( minimumThrottle );
}
