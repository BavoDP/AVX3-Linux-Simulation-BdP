/// Interface to the Output Controller implementation for Externally-controlled Hybrids (where the
/// Electric Machine is controlled by an external provider).
/// This is much simpler than having to co-ordinate full control of a Parallel Hybrid system and is largely a pass-through.
///

#include "ExternalHybridOutputController.h"
#include "GearboxManager.h"
#include "EngineStateManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlAdjustments.h"
#include "Context.h"
#include "OperatingConditionManager.h"
#include "SystemModelManager.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities::Convert;

ExternalHybridOutputController::ExternalHybridOutputController() :
    _pmyExternalHybridControlInterface( nullptr ),
    _powerModeSTM( *this ),
    _throttleOutput( PercentageUnipolar::Error ),
    _gearboxOutput( GearboxState::Unknown ),
    _lastElectricThrottleContribution( PercentageShort::Error )
{ }

void ExternalHybridOutputController::HandleSystemModelUpdated() /*override*/
{
    // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
    _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                    (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                    (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

    // Reset stored System Model pointers after the rebuild
    // NOTE that this may be nullptr if a System Model didn't get built...
    // PENDING: We access as non-const here as we store a pointer to a non-const.
    // The ExternalHybridControlInterface class is not const-correct, if it were we could store a pointer to const and express our intent better.
    // This class only views Sources from the interface, it does not actually want to modify it.
    if ( auto* pthisPropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
         pthisPropulsionLine != nullptr )
    {
        _pmyExternalHybridControlInterface = pthisPropulsionLine->ExternalHybridControlInterface();
    }
    else
    {
        _pmyExternalHybridControlInterface = nullptr;
    }
    // ALSO need to call the base implementation explicitly to reset stored System Model pointers...
    OutputController::HandleSystemModelUpdated();

    _powerModeSTM.Start();
}

void ExternalHybridOutputController::Update( Protected<LinearThrottle> throttleOutput,
                                             Protected<JetShaftRPM> shaftSpeedOutput,
                                             PropulsionLineMode propulsionLineMode,
                                             GearboxState shaftEngagementOutput,
                                             ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                                             bool isExpectedUpdate ) /*override*/
{
    // NOT USED in this type of Controller...
    (void)shaftSpeedOutput;
    (void)atZeroThrust;

    // No need to check `isExpectedUpdate`. None of the code called by this function has any dependence on an expected
    // update period: this implementation of Update will result in the latest, correct Output each time it is called.
    // There are no extra time-dependent ramps or controllers involved.
    (void)isExpectedUpdate;

    _gearboxOutput = shaftEngagementOutput;

    // Apply the attenuation before any limits - this means the limit that has been established will remain the maximum value,
    // or (equivalently) the limit is not attenuated.
    auto attenuation = _pmyExternalHybridControlInterface->ThrottleAttenuation().Value( PercentageUnipolar::Maximum );
    throttleOutput.Ideal.Value = ScaleToReducedRange( throttleOutput.Ideal.Value, PercentageUnipolar(PercentageUnipolar::Minimum), attenuation );

    // The throttle could be limited for different reasons. This is indicated by the ExternalHybridControlInterface ThrottleLimit field.
    throttleOutput.AddLimit( LinearThrottle( _pmyExternalHybridControlInterface->ThrottleLimit().Value( PercentageUnipolar::NotFitted ) ) );

    _throttleOutput = throttleOutput.Limited();

    const auto externalPowerMode = ( _pmyExternalHybridControlInterface != nullptr ) ? _pmyExternalHybridControlInterface->PowerMode().Value( PropulsionLinePowerMode::Failsafe )
                                                                                     : PropulsionLinePowerMode::Invalid ;
    // Update the mode STM. This may trigger a transition to start
    _powerModeSTM.Update( VesselPowerMode(), VesselPowerModeSequence(),
                          propulsionLineMode, externalPowerMode, PowerModeIsLocked() );

    // And th-th-that's all folks!!! Really!!!
}

JetShaftRPM ExternalHybridOutputController::ThrottleOutputToShaftRPM( LinearThrottle throttle ) const
{
    // PENDING: Ticket:8699
    //          This was moved from PropulsionOutputController and kept functionally identical in order to avoid regression.
    //          It is very likley this could be rewritten specific to the ExternalHybridOutputController.
    // 
    // PENDING: THIS PROBABLY WON'T WORK for External Hybrids (e.g. Transfluid)!!!
    // We will need to go from Shaft-Speed back to Linear Throttle as that's all they deal in - effectively they only ever take "Lever Position"
    return ( IsInElectric() &&
             IsInRange( PropulsionControlParameters::IdleElectricRPM() ) &&
             IsInRange( PropulsionControlParameters::MaximumElectricOnlyRPM() ) )
               ? JetMechanics::ThrottleOutputToElectricModeShaftRPM( throttle )
               : JetMechanics::ThrottleOutputToShaftRPMLinear( throttle );
}

// PENDING: Ticket:9907
//LinearThrottle ExternalHybridOutputController::ShaftRPMToThrottleOutput( JetShaftRPM shaftSpeed ) const

PhysicalThrottle ExternalHybridOutputController::EngineThrottleOutput() const
{
    auto finalThrottleOutput = ThrottleOutput();

    if ( IsInRange( finalThrottleOutput ) )
    {
        return JetMechanics::ToPhysicalThrottleWithoutCalibration( finalThrottleOutput );
    }
    else
    {
        return PhysicalThrottle { HJTypes::PercentageUnipolar::Error };
    }
}

bool ExternalHybridOutputController::IsForcingNeutral() /*override*/
{
    return ( ( _powerModeSTM.Mode() == PropulsionLinePowerMode::EngagingFailsafe ) ||
             ( _powerModeSTM.Mode() == PropulsionLinePowerMode::Failsafe ) );
}

bool ExternalHybridOutputController::IsRequestingThrottleShutdown()
{
    const auto mode = _powerModeSTM.Mode();
    // PENDING - This is equivalent to the behaviour when PropulsionOutputController checked PowerMode() directly.
    //           Do we need to set a flag whenever the STM transitions passes failsafe to avoid missing throttle shutdown
    //           like in the ElectricOnlyOutputController? If all Output Controllers require this behaviour,
    //           the mechanism could be built in to the base class.
    return ( mode == PropulsionLinePowerMode::Failsafe ) ||
           ( mode == PropulsionLinePowerMode::EngagingFailsafe );
}


bool ExternalHybridOutputController::PowerModeIsLocked() const /*override*/
{
    // PENDING - Power Mode Lock has been removed from the Engine Adjustments Screen as this feature isn't ready yet
    const auto mode = PowerMode();
    const auto powerModeLock = PropulsionControlAdjustments::PropulsionLinePowerModeLock();
    return ( ( powerModeLock == PropulsionLinePowerModeLock::Diesel && mode == PropulsionLinePowerMode::Diesel ) ||
             ( powerModeLock == PropulsionLinePowerModeLock::Electric && mode == PropulsionLinePowerMode::Electric ) ||
             ( powerModeLock == PropulsionLinePowerModeLock::Generation && mode == PropulsionLinePowerMode::Generation ) ||
             ( powerModeLock == PropulsionLinePowerModeLock::Boost && mode == PropulsionLinePowerMode::Boost ) );
}

RPM ExternalHybridOutputController::PropulsionRPMFeedback() const
{
    // The Transfluid Protocol Document provides 'RPM' in the CONTROL FEEDBACK messages (0x387 / 0x388).
    // Also in the Draft Manual:
    //   5: SPEED INDICATOR - If the system works in electric mode it shows electric motor RPM, while in diesel mode it shows diesel motor RPM.
    //
    // For ExternalHybridOutputController, the RPM provided by the CONTROL FEEDBACK message is returned by this function unless the RPM
    //  value is NotFitted or the system has Engine Speed Input sensor.
    auto externalFeedbackRPM = ( _pmyExternalHybridControlInterface != nullptr )
                                        ? _pmyExternalHybridControlInterface->PropulsionLineRPM().Value( RPM::Values::Error )
                                        : RPM::Values::NotFitted;

    if ( PropulsionControlParameters::EngineSpeedInputIsFitted() || ( externalFeedbackRPM == RPM::Values::NotFitted ) )
    {
        // Return ECUBasedEngineRPM() when as follows:
        //   1. RPM Sensor is fitted
        //   2. RPM from External Control Feedback is NotFitted
        //   3. There is no _pmyExternalHybridControlInterface ( i.e is null pointer )
        return EngineStateManager::ECUBasedEngineRPM();
    }

    // return the RPM value from ExternalHybrid interface
    return  externalFeedbackRPM;
}

bool ExternalHybridOutputController::DieselIsAvailable() const /*override*/
{
    return ( _pmyExternalHybridControlInterface != nullptr ) && _pmyExternalHybridControlInterface->DieselModeAvailable().Value( false );
}

bool ExternalHybridOutputController::ElectricIsAvailable() const /*override*/
{
    return ( _pmyExternalHybridControlInterface != nullptr ) && _pmyExternalHybridControlInterface->ElectricModeAvailable().Value( false );
}

bool ExternalHybridOutputController::GenerationIsAvailable() const /*override*/
{
    return ( _pmyExternalHybridControlInterface != nullptr ) && _pmyExternalHybridControlInterface->GenerationModeAvailable().Value( false );
}

bool ExternalHybridOutputController::BoostIsAvailable() const /*override*/
{
    return ( _pmyExternalHybridControlInterface != nullptr ) && _pmyExternalHybridControlInterface->BoostModeAvailable().Value( false );
}


Signal ExternalHybridOutputController::ThrottleFeedback() const /*override*/
{
    // NOTE: For our ONE example thus far of an External Hybrid (Transfluid), we want to just pass back the Throttle Output.
    // This is 'cos our Hardware doesn't actually drive the Throttle, so we remove any chance of a fault in that messing
    // with the feedback - we just assume it's all hunky-dory as we have no way of knowing otherwise.
    //
    // 'Signal' is slightly bipolar, but Percentage Unipolar will ALWAYS fit within the +ve bounds...
    // This is the exact same method as used in ThrottleActuator's that can't actually measure their
    // output well enough (e.g. Current and Duty-Cycle).
    return HamJet::Data::Utilities::Convert::TypeTo<Signal>( _throttleOutput.Value );
}

GearboxState ExternalHybridOutputController::ShaftEngagementFeedback() const /*override*/
{
    // NOTE: For our ONE example thus far of an External Hybrid (Transfluid), the Gearbox is AFTER both the Diesel and Electric motors.
    // So it sits between them and the Jet Shaft.
    // So for the ONE External Hybrid data point we have so far: Shaft Engagement == Physical Gear
    // Note: the Demand Controllers follow this Feedback when inactive, which means that when the Propulsion-Line switches Mode
    // (eg to Backup) then the Demand will be set up such that the Physical Gearbox will always remain in the same state,
    // which is in general what we want to happen.
    // Output Controllers where this is *not* the case need to intervene to maintain that requirement.
    return GearboxManager::Gear();
}

bool ExternalHybridOutputController::ExpectJetShaftRotation() const /*override*/
{
    auto shaftEngagement = ShaftEngagementFeedback();
    // NotFitted is not expected with an External Hybrid, unlike a Diesel Only
    return ( shaftEngagement == GearboxState::Drive ) ||
           ( shaftEngagement == GearboxState::Backflush );
}

bool ExternalHybridOutputController::ExpectForwardJetShaftRotation() const /*override*/
{
    auto shaftEngagement = ShaftEngagementFeedback();
    // NotFitted is not expected with an External Hybrid, unlike a Diesel Only
    return ( shaftEngagement == GearboxState::Drive );
}

PercentageShort ExternalHybridOutputController::ElectricThrottleContribution()
{
    PercentageShort contribution = PercentageShort::Error;
    if ( _pmyExternalHybridControlInterface == nullptr )
    {
        // Leave at error as there is no HybridControlInterface
        return contribution;
    }

    switch ( _pmyExternalHybridControlInterface->PowerMode().Value( PropulsionLinePowerMode::Invalid ) )
    {
    case PropulsionLinePowerMode::Diesel:
    case PropulsionLinePowerMode::Generation:
        contribution = PercentageShort::NominalMinimum;
        break;
    case PropulsionLinePowerMode::Electric:
        contribution = PercentageShort::NominalMaximum;
        break;
    case PropulsionLinePowerMode::Boost:
        contribution = _BoostElectricThrottleContribution;
        break;
    case PropulsionLinePowerMode::EngagingBoost:
    case PropulsionLinePowerMode::EngagingDiesel:
    case PropulsionLinePowerMode::EngagingElectric:
    case PropulsionLinePowerMode::EngagingFailsafe:
    case PropulsionLinePowerMode::EngagingGeneration:
        contribution = _lastElectricThrottleContribution;
        break;
    case PropulsionLinePowerMode::Invalid:
    case PropulsionLinePowerMode::Failsafe:
    default:
        contribution = Zero<PercentageShort>;
        break;
    }

    _lastElectricThrottleContribution = contribution;
    return contribution;
}
