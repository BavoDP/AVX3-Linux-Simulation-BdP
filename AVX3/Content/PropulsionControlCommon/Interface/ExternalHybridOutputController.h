/// Interface to the Output Controller implementation for Externally-controlled Hybrids (where the
/// Electric Machine is controlled by an external provider).
/// This is much simpler than having to co-ordinate full control of a Parallel Hybrid system and is largely a pass-through.
///

#pragma once

#include "OutputController.h"
#include "ExternalHybridPowerModeSTM.h"

#include "AVX3SystemModel/Layout/PropulsionLine/ExternalHybridControlInterface.h"


namespace AVX3
{
    class ExternalHybridOutputController : public OutputController
    {
    public:
        ExternalHybridOutputController();

        // Handle the System Model being updated.
        // We use this to update the pointer to THIS Propulsion-Line's External Hybrid Control Interface.
        //
        // @see OutputController::HandleSystemModelUpdated()
        void HandleSystemModelUpdated() override;

        // @see OutputController::Update()
        void Update( Protected<LinearThrottle> throttleOutput,
                     Protected<JetShaftRPM> shaftSpeedOutput,
                     HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                     HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                     ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                     bool isExpectedUpdate ) override;

        // @see OutputController::ThrottleOutputToShaftRPM()
        JetShaftRPM ThrottleOutputToShaftRPM( LinearThrottle throttle ) const override;

        // @see OutputController::ThrottleOutput()
        LinearThrottle ThrottleOutput() const override { return _throttleOutput; }

        // @see OutputController::EngineThrottleOutput()
        PhysicalThrottle EngineThrottleOutput() const override;

        // NOTE: For our ONE example thus far of an External Hybrid (Transfluid), we want to just pass back the Throttle Output.
        // This is 'cos our Hardware doesn't actually drive the Throttle, so we remove any chance of a fault in that messing
        // with the feedback - we just assume it's all hunky-dory as we have no way of knowing otherwise.
        //
        // @see OutputController::ThrottleFeedback()
        HamJet::Types::HJTypes::Signal ThrottleFeedback() const override;

        // @see OutputController::PhysicalGearboxOutput()
        HamJet::Types::HJTypes::GearboxState PhysicalGearboxOutput() const override { return _gearboxOutput; }

        // NOTE: For our ONE example thus far of an External Hybrid (Transfluid), the Gearbox is AFTER both the Diesel and Electric motors.
        // So it sits between them and the Jet Shaft.
        // So for the External Hybrid - Shaft Engagement == Physical Gear
        //
        // @see OutputController::ShaftEngagementFeedback()
        HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const override;

        // @see OutputController::ExpectJetShaftRotation()
        bool ExpectJetShaftRotation() const override;

        bool ExpectForwardJetShaftRotation() const override;

        // @see OutputController::HasShaftEngagementControl()
        bool HasShaftEngagementControl() const override { return true; }

        // @see OutputController::IsForcingNeutral()
        bool IsForcingNeutral() override;

        // @see OutputController::IsRequestingThrottleShutdown()
        bool IsRequestingThrottleShutdown() override;

        // @see OutputController::PropulsionRPMFeedback()
        HamJet::Types::HJTypes::RPM PropulsionRPMFeedback() const override;

        // @see OutputController::PowerMode()
        HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerMode() const override { return _powerModeSTM.Mode(); }
        // @see OutputController::PowerModeSequence()
        uint8_t PowerModeSequence() const override { return _powerModeSTM.ModeSequence(); }

        // @see OutputController::PowerModeIsLocked()
        bool PowerModeIsLocked() const override;
        // @see OutputController::IsInElectric()
        bool IsInElectric() const override { return ( _powerModeSTM.Mode() == HamJet::Types::AVX3Types::PropulsionLinePowerMode::Electric ); }

        // @see OutputController::DieselIsAvailable()
        bool DieselIsAvailable() const override;
        // @see OutputController::ElectricIsAvailable()
        bool ElectricIsAvailable() const override;
        // @see OutputController::GenerationIsAvailable()
        bool GenerationIsAvailable() const override;
        // @see OutputController::BoostIsAvailable()
        bool BoostIsAvailable() const override;

        /// @see OutputController::ElectricThrottleContribution()
        HamJet::Types::HJTypes::PercentageShort ElectricThrottleContribution() override;

        /// @see OutputController::ShiftWouldBeInhibited()
        bool ShiftWouldBeInhibited() const override
        {
            /* PENDING: need to be implemented in http://hamctl/trac/ticket/9803 */
            return false;
        }

    private:
        // Pointer to the External Hybrid Control Interface for THIS Propulsion-Line
        HamJet::Models::SystemModels::AVX3::ExternalHybridControlInterface* _pmyExternalHybridControlInterface;

        ExternalHybridPowerModeSTM _powerModeSTM;

        /// The current linear throttle output, expressed as a percentage from Diesel Idle to Maximum.
        LinearThrottle _throttleOutput;

        HamJet::Types::HJTypes::GearboxState _gearboxOutput;

        // For ExternalHybrid we are unsure of the amount of Boost RPM (unlike ParallelHybrid) hence we are fixing at 15% just to give some rough indication that Boost is occuring to the user.
        static constexpr uint32_t _BoostElectricThrottleContribution = 20;

        HamJet::Types::HJTypes::PercentageShort _lastElectricThrottleContribution;
    };

}
