/// Interface to the Output Controller implementation for pure electric vessels
///

#pragma once

#include "OutputController.h"
#include "ElectricOnlyPowertrain.h"
#include "ElectricOnlyPowerModeSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Hermit.h"

namespace AVX3
{
    // NOTE that this is 'Hermit' purely for access between static functions and the one true instance - NOT for outside consumption.
    // It's true there will only ever be ONE instance, but that's already managed by the ElectricOnlyOutputController's Builder.
    // The thing is, this was originally written as a static class, and some of the implementation is much easier like that...
    class ElectricOnlyOutputController : public OutputController
    {
    public:
        ElectricOnlyOutputController();

        /// If an InRange ShaftSpeedOutput is given, it will use that for the RPM Output.
        /// Otherwise, it will use the Throttle Output and convert it to RPM based on the JetMechanics.
        ///
        void Update( Protected<LinearThrottle> throttleOutput,
                     Protected<JetShaftRPM> shaftSpeedOutput,
                     HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                     HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                     ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                     bool isExpectedUpdate ) override;

        /// Handle Updates from the Electric Machine via the System Model.
        ///
        void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags ) override;

        HamJet::Types::HJTypes::GearboxState PhysicalGearboxOutput() const override;

        /// The current effective Shaft Engagement feedback to report.
        ///
        HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const override;

        bool ExpectJetShaftRotation() const override;

        bool ExpectForwardJetShaftRotation() const override;

        bool HasShaftEngagementControl() const override { return true; }

        bool IsForcingNeutral() override;

        bool IsRequestingThrottleShutdown() override;

        bool IsInElectric() const override { return true; }

        bool ElectricMachineIsInLocal() const override { return _electricMachineIsInLocal; }

        HamJet::Types::AVX3Types::GearboxControlStatus ShaftEngagementControlStatus( HamJet::Types::AVX3Types::PropulsionLineMode mode ) const override;

        JetShaftRPM ThrottleOutputToShaftRPM( LinearThrottle throttle ) const override;

        bool UsesEngineThrottle() const override
        {
            return false;
        }

        /// The current linear throttle output, after applying any limits.
        /// For electric, this will be the same as the input throttle output.
        ///
        LinearThrottle ThrottleOutput() const override { return _powertrain.ThrottleOutput(); }

        JetShaftRPM JetShaftSpeedOutput() const override { return _powertrain.JetShaftSpeedOutput(); }

        HamJet::Types::HJTypes::Signal ThrottleFeedback() const override;

        /// Electric Machine Power
        ///
        HamJet::Types::HJTypes::PowerUltraHighBipolar ElectricMachinePower() const override { return _powertrain.ElectricMachine().Power; }

        /// Electric Machine RPM
        /// Depending on the coupling and gear, this may be a different value and sign to the shaft RPM
        ///
        HamJet::Types::HJTypes::RPMBipolar ElectricMachineRPM() const override { return _powertrain.ElectricMachine().RPM; }

        /// Electric Machine Mode
        ///
        HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineMode() const override { return _powertrain.ElectricMachine().Mode; }

        /// Always Electric, Engaging Electric, or Failsafe
        ///
        HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerMode() const override { return _powerModeSTM.Mode(); }

        /// This is always the Electric Machine RPM, scaled to a jet-shaft equivalent
        ///
        HamJet::Types::HJTypes::RPM PropulsionRPMFeedback() const override;

        bool ZeroThrustElectricStopIsActive() const override { return _zeroThrustElectricStop.IsActive() && !_electricMachineIsInLocal; }

        struct UpcomingEvent UpcomingEvent() const override;

        // PENDING - Electric won't always be available due to faults
        //           But for Electric Only, there isn't much we can do if it isn't
        //           Should we return the truth here?
        bool ElectricIsAvailable() const override { return true; }

        /// Always True!
        ///
        bool ThrottleIsUnderElectricControl() const override { return true; }

        /// Always 100% for electric!
        ///
        HamJet::Types::HJTypes::PercentageShort ElectricThrottleContribution() override { return HamJet::Types::HJTypes::PercentageShort::NominalMaximum; }

        bool ShouldForceIncDecIdle() const override;

        /// No of times shift inhibited
        ///
        uint32_t ElectricEmulatedGearboxShiftInhibitCount() override { return _powertrain.ElectricOnlyGearboxShiftInhibitCount(); }

        void UpdateHybridPowerModeLimits( HamJet::Types::HJTypes::RPM& maxElectricRPM,
                                          HamJet::Types::HJTypes::RPM& maxDieselRPM,
                                          HamJet::Types::HJTypes::RPM& maxGenerationRPM,
                                          HamJet::Types::HJTypes::RPM& maxBoostRPM,
                                          HamJet::Types::HJTypes::RPMUnipolarCoarse& maximumGenerationPowerRPM ) const override;

        /// @see OutputController::IdleRPM
        ///
        JetShaftRPM IdleRPM( const LinearThrottle& minimumThrottle ) const override;

        bool ShiftWouldBeInhibited() const override { return _powertrain.ShiftWouldBeInhibited(); }

        /// @see OutputController::PowerLimitIsActive
        ///
        bool PowerLimitIsActive() const override { return _powerLimitIsActive; }

    private:
        void UpdateOutputsElectric( JetShaftRPM shaftSpeed, LinearThrottle throttle, HamJet::Types::HJTypes::GearboxState shaftEngagement );

        PropulsionControl::ElectricOnlyPowertrain _powertrain;
        ElectricOnlyPowerModeSTM _powerModeSTM;
        bool _electricMachineIsInLocal;
        bool _rpmControlIsAvailable;
        bool _jetShaftIsStopped;
        bool _isForcingNeutral;
        bool _wasInFailsafe;
        bool _signalFailsafe;
        bool _emWasStoppedInLocal;
        bool _powerLimitIsActive;
        ZeroThrustElectricStop _zeroThrustElectricStop;

        HamJet::Models::SystemModels::AVX3::ElectricMachineInterface* _pelectricMachineInterface = nullptr;
    };

}
