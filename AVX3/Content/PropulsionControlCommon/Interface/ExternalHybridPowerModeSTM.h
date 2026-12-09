/// Propulsion-Line Power Mode State Machine to implement state machine functions for External Hybrid implementation.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Types/Types.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "OutputController.h"

#include "Generated/BaseExternalHybridPowerModeSTM.h"


// Types

namespace AVX3
{
class ExternalHybridPowerModeSTM : public BaseExternalHybridPowerModeSTM
{
public:
    explicit ExternalHybridPowerModeSTM( OutputController& parentController );

    void Start();

    HamJet::Types::AVX3Types::PropulsionLinePowerMode Mode() const;
    uint8_t ModeSequence() const { return _modeSequence.Value(); }

    void Update( HamJet::Types::AVX3Types::VesselPowerMode vesselPowerMode,
                 uint8_t vesselPowerModeSequence,
                 HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                 HamJet::Types::AVX3Types::PropulsionLinePowerMode externalSystemPowerMode,
                 bool powerModeIsLocked );

    /// IStateMachine Changed() function implementation.
    /// Calls the HandlePowerModeSTMStateChanged function on the parent controller.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function (if applicable).
    ///
    void Emit( Signal signal ) const override;

private:
    /// True to enable extended Debug/Trace message output.
    static const bool _Trace = true;

    void StartGiveUpTimer() override;

    bool DieselIsDisengaged() override
    {
        return (Mode() != HamJet::Types::AVX3Types::PropulsionLinePowerMode::Diesel);
    }
    bool DieselIsAvailable() override
    {
        return _parentController.DieselIsAvailable();
    }
    bool ElectricIsDisengaged() override
    {
        return (Mode() != HamJet::Types::AVX3Types::PropulsionLinePowerMode::Electric);
    }
    bool ElectricIsAvailable() override
    {
        return _parentController.ElectricIsAvailable();
    }
    bool GenerationIsDisengagedAndAvailable() override
    {
        return (Mode() != HamJet::Types::AVX3Types::PropulsionLinePowerMode::Generation) && _parentController.GenerationIsAvailable();
    }
    bool BoostIsDisengagedAndAvailable() override
    {
        return (Mode() != HamJet::Types::AVX3Types::PropulsionLinePowerMode::Boost) && _parentController.BoostIsAvailable();
    }


    void UpdateSTM( HamJet::Types::AVX3Types::VesselPowerMode vesselPowerMode, bool powerModeIsLocked );
    void UpdateSTM( HamJet::Types::AVX3Types::PropulsionLinePowerMode externalSystemPowerMode );

    HamJet::Types::AVX3Types::PropulsionLinePowerMode ToPowerMode( State state ) const;

    HamJet::RTE::Utilities::ChangeDetector3<HamJet::Types::AVX3Types::VesselPowerMode,
                                            uint8_t,
                                            HamJet::Types::AVX3Types::OperatingCondition> _stateChangeDetector;

    // The owning OutputController - allows us to call 'DieselIsAvailable()' etc.
    OutputController& _parentController;

    HamJet::RTE::Timing::ExpiryTimer _transitionGiveUpTimer;

    HamJet::RTE::Utilities::WrapCounter<uint8_t> _modeSequence;
};

}
