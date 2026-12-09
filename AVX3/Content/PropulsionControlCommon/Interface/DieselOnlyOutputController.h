/// Interface to the Output Controller implementation for Internal Combustion (i.e. Diesel) ONLY vessels.
///

#pragma once

#include "OutputController.h"
#include "EngineStateManager.h"
#include "GearboxManager.h"
#include "FFSController.h"


namespace AVX3
{
class DieselOnlyOutputController : public OutputController
{
public:
    DieselOnlyOutputController();

    PhysicalThrottle EngineThrottleOutput() const override;

    bool ExpectJetShaftRotation() const override;

    bool ExpectForwardJetShaftRotation() const override;

    bool HasShaftEngagementControl() const override
    {
        return GearboxManager::Gear() != HamJet::Types::HJTypes::GearboxState::NotFitted;
    }

    HamJet::Types::HJTypes::GearboxState PhysicalGearboxOutput() const override { return _gearboxOutput; }

    bool GearboxShiftInhibit( HamJet::Types::HJTypes::GearboxState toState ) const override
    {
        // The FFS may need to inhibit some shifts - E.g. prevent shifting into Backflush when JETfightering
        return FFSController::InhibitGearboxShift( toState );
    }

    bool IsForcingNeutral() override
    {
        // The FFS may need to force the Gearbox Demand to Neutral - usually to force an exit of 'Auto-Neutral'
        return FFSController::IsForcingGearboxNeutral();
    }

    HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerMode() const override
    {
        return HamJet::Types::AVX3Types::PropulsionLinePowerMode::Diesel;
    }

    HamJet::Types::HJTypes::RPM PropulsionRPMFeedback() const override { return EngineStateManager::ECUBasedEngineRPM(); }

    /// Note: the Demand Controllers follow this Feedback when inactive, which means that when the Propulsion-Line switches Mode
    /// (e.g. to Backup) then the Demand will be set up such that the Physical Gearbox will always remain in the same state,
    /// which is in general what we want to happen.
    /// Output Controllers where this is *not* the case need to intervene to maintain that requirement.
    ///
    HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const override { return GearboxManager::Gear(); }

    HamJet::Types::HJTypes::Signal ThrottleFeedback() const override { return ThrottleManager::ThrottleFeedback(); }

    bool ShiftWouldBeInhibited() const override { return GearboxManager::ShiftInhibited( HamJet::Types::HJTypes::GearboxState::Unknown );  }

    JetShaftRPM ThrottleOutputToShaftRPM( LinearThrottle throttle ) const override;

    LinearThrottle ShaftRPMToThrottleOutput( JetShaftRPM shaftSpeed ) const override;

    LinearThrottle ThrottleOutput() const override;

    void Update( Protected<LinearThrottle> throttleOutput,
                 Protected<JetShaftRPM> shaftSpeedOutput,
                 HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                 HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                 ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                 bool isExpectedUpdate ) override;
private:
    HamJet::Types::HJTypes::GearboxState _gearboxOutput;
    Protected<JetShaftRPM> _shaftSpeedOutput;
    Protected<LinearThrottle> _throttleOutput;
};
}

