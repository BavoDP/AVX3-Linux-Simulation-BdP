/// The Vessel Power Mode state-machine for a Parallel Hybrid.
/// Also applies to External Hybrid, as the Vessel Power Modes are identical.
///

#pragma once

//Includes
#include "Generated/BaseParallelHybridVesselPowerModeSTM.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJTypes/Types.h"
#include "BatteryStateOfCharge.h"

class TestPowerModeSTM;

namespace AVX3
{
class ParallelHybridVesselPowerModeSTM : public BaseParallelHybridVesselPowerModeSTM
{
public:
    // The set of criteria for Power Mode state changes.
    // Taken by reference, so that the owner of this State Machine can inject and modify these
    // variables as needed.
    struct Criteria
    {
        bool DieselIsAvailable;
        bool ElectricIsAvailable;
        bool GenerationIsAvailable;
        bool GenerationIsAvailableOnBatteryEmpty;
        bool BoostIsAvailable;
        bool BatteryIsEnabled;
        HamJet::Types::HJTypes::BatteryChargeLevel BatteryLevel;
    };

    ParallelHybridVesselPowerModeSTM( const Criteria& criteria, HamJet::RTE::Patterns::IFunctor0<void>& stateChanged );

    /// BasePowerModeSTM Guard implementations
    bool BoostAvailable() override { return _criteria.BoostIsAvailable; }
    bool ElectricAvailable() override { return _criteria.ElectricIsAvailable; }
    bool DieselAvailable() override { return _criteria.DieselIsAvailable; }
    bool GenerationAvailable() override { return _criteria.GenerationIsAvailable; }
    bool GenerationAvailableOnBatteryEmpty() override { return _criteria.GenerationIsAvailableOnBatteryEmpty; }
    bool BatteryIsEnabled() override { return _criteria.BatteryIsEnabled; }
    bool BatteryIsFullOrHigh() override;
    bool BatteryIsMediumOrLow() override;
    bool IsAutomaticHybrid() override;

    /// IStateMachine implementations

    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function.
    ///
    void Emit( Signal signal ) const override;

private:
    const Criteria& _criteria;
    HamJet::RTE::Patterns::IFunctor0<void>& _stateChanged;
};

}
