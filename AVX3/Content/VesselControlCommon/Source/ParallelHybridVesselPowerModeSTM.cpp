#include "ParallelHybridVesselPowerModeSTM.h"
#include "Utilities.h"
#include "VesselControlParameters.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::RTE::Patterns;

ParallelHybridVesselPowerModeSTM::ParallelHybridVesselPowerModeSTM( const Criteria& criteria, IFunctor0<void>& stateChanged ) :
    _criteria( criteria ),
    _stateChanged( stateChanged )
{
    StartMachine();
}

bool ParallelHybridVesselPowerModeSTM::BatteryIsMediumOrLow()
{
    const HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel = _criteria.BatteryLevel;
    return ( ( batteryLevel == HamJet::Types::HJTypes::BatteryChargeLevel::Medium ) ||
             ( batteryLevel == HamJet::Types::HJTypes::BatteryChargeLevel::Low ) );
}

bool ParallelHybridVesselPowerModeSTM::BatteryIsFullOrHigh()
{
    const HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel = _criteria.BatteryLevel;
    return ( ( batteryLevel == HamJet::Types::HJTypes::BatteryChargeLevel::Full ) ||
             ( batteryLevel == HamJet::Types::HJTypes::BatteryChargeLevel::High ) );
}

bool ParallelHybridVesselPowerModeSTM::IsAutomaticHybrid()
{
    return DEPRECATEDVesselControlParameters::HybridAutomaticModeIsFitted();
}

void ParallelHybridVesselPowerModeSTM::Changed( State previous, State current ) const
{
    _stateChanged();
    // No global Change handler necessary
}

void ParallelHybridVesselPowerModeSTM::Emit( Signal signal ) const
{
    // No global Signal handler necessary
}
