/// Propulsion-Line Power Mode State Machine to implement state machine functions for Parallel Hybrid implementation.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Utilities/HysteresisFilter.h"
#include "HJDataUtilities/Convert.h"

#include "JetMechanics.h"
#include "OutputController.h"

#include "Generated/BaseParallelHybridPowerModeSTM.h"
#include "PropulsionLineModeSTM.h"


// Types

namespace AVX3
{
class ParallelHybridPowerModeSTM : public BaseParallelHybridPowerModeSTM
{
public:
    explicit ParallelHybridPowerModeSTM( OutputController& parentController );

    void Start();

    /// Calls Reset to transition either into Diesel, or Failsafe if Diesel isn't available.
    /// If this transition fails (even Gracefully), the call to EngagementFailed will then
    /// be escalated into a transition into Failsafe.
    ///
    void ResetToDiesel();

    HamJet::Types::AVX3Types::PropulsionLinePowerMode Mode() const;

    void Update( Unlimited<LinearThrottle> throttleDemand,
                 HamJet::Types::AVX3Types::VesselPowerMode vesselPowerMode,
                 uint8_t powerModeSequence,
                 HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                 bool transitionIsInProgress,
                 bool powerModeIsLocked,
                 bool inHybridAutomatic );

    /// IStateMachine Changed() function implementation.
    /// Calls the HandlePowerModeSTMStateChanged function on the parent controller.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function (if applicable).
    ///
    void Emit( Signal signal ) const override;

    // PENDING - IPA - These need to come from somewhere, and may be subject to change on the fly (e.g. adjustments)
    static constexpr auto DieselBoostTransition = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageUnipolar>( 90 );

private:
    /// True to enable extended Debug/Trace message output.
    static const bool _Trace = false;

    bool DieselIsAvailable() override { return _parentController.DieselIsAvailable(); }
    bool ElectricIsAvailable() override { return _parentController.ElectricIsAvailable(); }
    bool GenerationIsAvailable() override { return _parentController.GenerationIsAvailable(); }
    bool BoostIsAvailable() override { return _parentController.BoostIsAvailable(); }

    void DetermineMode( Unlimited<LinearThrottle> throttleDemand,
                        HamJet::Types::AVX3Types::VesselPowerMode vesselPowerMode,
                        HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                        bool powerModeIsLocked,
                        bool inHybridAutomatic );

    void DetermineAutoMode( Unlimited<LinearThrottle> throttleDemand,
                            bool generateIfPossible );

    /// Used to manage the AutomaticDieselToElectricDelay
    void SetInAutoWithDieselInvolved( bool value );

    HamJet::Types::AVX3Types::PropulsionLinePowerMode StateToPowerMode( State state ) const;

    HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::PercentageUnipolar> _throttleChangeDetector;
    HamJet::RTE::Utilities::ChangeDetector2<HamJet::Types::AVX3Types::VesselPowerMode, uint8_t> _vesselPowerModeChangeDetector;
    HamJet::RTE::Utilities::FalseToTrueChangeDetector3 _relevantModesBecameAvailable;
    HamJet::RTE::Utilities::FalseToTrueChangeDetector _delayTimerExpiredChangeDetector;

    // The owning OutputController - allows us to call 'DieselIsAvailable()' etc.
    OutputController& _parentController;

    // Don't instantly "down shift" into Electric when the RPM demand drops below the threshold.
    // Give the powertrain some time to follow up, and allow the operator some time to change their mind.
    bool _wasInAutoWithDieselInvolved;
    HamJet::RTE::Timing::ExpiryTimer _dieselToElectricDelayTimer;
    // Also add some hysteresis so that D->E occurs at a lower RPM than E->D
    HamJet::RTE::Utilities::HysteresisFilter<HamJet::Types::HJTypes::PercentageUnipolar> _autoElectricToDieselFilter;

};

}
