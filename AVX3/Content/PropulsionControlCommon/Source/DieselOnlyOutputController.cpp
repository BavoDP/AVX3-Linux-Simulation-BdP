/// Interface to the Output Controller implementation for Internal Combustion (i.e. Diesel) ONLY vessels.
///

#include "DieselOnlyOutputController.h"
#include "JetModelManager.h"

using namespace AVX3;
using namespace HamJet::Types;

DieselOnlyOutputController::DieselOnlyOutputController() :
    _gearboxOutput( HJTypes::GearboxState::Unknown ),
    _shaftSpeedOutput( JetShaftRPM( HamJet::Data::Utilities::Zero<HamJet::Types::HJTypes::RPM> ) ),
    _throttleOutput( LinearThrottle( HamJet::Types::HJTypes::PercentageUnipolar::Minimum ) )
{ }

PhysicalThrottle DieselOnlyOutputController::EngineThrottleOutput() const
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

bool DieselOnlyOutputController::ExpectJetShaftRotation() const
{
    return ( GearboxManager::Gear() == HJTypes::GearboxState::Drive ) ||
           ( GearboxManager::Gear() == HJTypes::GearboxState::AutoDrive ) ||
           ( GearboxManager::Gear() == HJTypes::GearboxState::Backflush ) ||
           ( GearboxManager::Gear() == HJTypes::GearboxState::NotFitted );
}

bool DieselOnlyOutputController::ExpectForwardJetShaftRotation() const
{
    return ( GearboxManager::Gear() == HJTypes::GearboxState::Drive ) ||
           ( GearboxManager::Gear() == HJTypes::GearboxState::AutoDrive ) ||
           ( GearboxManager::Gear() == HJTypes::GearboxState::NotFitted );
}

JetShaftRPM DieselOnlyOutputController::ThrottleOutputToShaftRPM( LinearThrottle throttle ) const
{
    // Ticket:8699 - This was moved from PropulsionOutputController and was rewritten to suit the DieselOnlyOutputController.
    return JetModelManager::EngineThrottleToShaftRPM( JetMechanics::ToPhysicalThrottleWithoutCalibration( throttle ) );
}

LinearThrottle DieselOnlyOutputController::ShaftRPMToThrottleOutput( JetShaftRPM shaftSpeed ) const
{
    // Ticket:9907
    // Use the throttle calibration to determine the throttle output
    // Yes, we do assign a PhysicalThrottle to a LinearThrottle here, but for diesel only powertrains they are the same
    return LinearThrottle( JetModelManager::ShaftRPMToEngineThrottle( shaftSpeed ).Value );
}

LinearThrottle DieselOnlyOutputController::ThrottleOutput() const
{
    // It is only at this stage that the limits determined earlier are actually applied
    if ( IsInRange( _throttleOutput.Limited() ) )
    {
        // Non-EHX direct surface control: just use the ideal throttle output
        return _throttleOutput.Limited();
    }
    else if ( IsInRange( _shaftSpeedOutput.Limited() ) )
    {
        return ShaftRPMToThrottleOutput( _shaftSpeedOutput.Limited() );
    }
    else
    {
        // Should never happen! But it can if we get put into a Vectored Control Mode without having set up Vectored mode properly
        // (i.e. !JetModelManager::ThrustVectorControlMethodIsAvailable()). Although ideally this should be protected against...
        // *BUT* we can also deliberately set an out-of-range Output when entering Throttle Shutdown. For example if we lose
        // Throttle Demand (e.g. by losing a Lever) - so *DON'T* _DEBUG_ASSERT_() here...
        // Leave engineOutput at Error
        return LinearThrottle( LinearThrottle::NotFitted );
    }
}

void DieselOnlyOutputController::Update( Protected<LinearThrottle> throttleOutput,
                                         Protected<JetShaftRPM> shaftSpeedOutput,
                                         AVX3Types::PropulsionLineMode propulsionLineMode,
                                         HJTypes::GearboxState shaftEngagementOutput,
                                         ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                                         bool isExpectedUpdate )
{
    // No need to check `isExpectedUpdate`. None of the code called by this function has any dependence on an expected
    // update period: this implementation of Update will result in the latest, correct Output each time it is called.
    // There are no extra time-dependent ramps or controllers involved.
    (void)isExpectedUpdate;

    // If the Gearbox is NotFitted, then don't translate Shaft Engagement to Gearbox Output.
    // PENDING: The reason for this behaviour is not clear: when can the shaftEngagementOutput be Fitted
    // if there is no Gearbox, for a Diesel Only? Maybe a bad ForceNeutral?
    _gearboxOutput = HasShaftEngagementControl() ? shaftEngagementOutput : HJTypes::GearboxState::NotFitted;
    _shaftSpeedOutput = shaftSpeedOutput;
    _throttleOutput = throttleOutput;
}

