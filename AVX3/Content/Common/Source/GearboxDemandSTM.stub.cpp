/// Gearbox Demand state-machine stub
///
/// Based on various inputs this determines the gearbox demand a user is requesting
///
/// @file GearboxDemandSTM.h
/// @date 24/05/2016
///

//Includes
#include "GearboxDemandSTM.h"

using namespace HamJet::Types;

namespace AVX3
{
/// IStateMachine Changed() function implementation.
///
void GearboxDemandSTM::Changed( State previous, State current ) const
{
    // Shut gcc up
    (void)previous;
    (void)current;
}

/// IStateMachine Emit() function implementation.
///
void GearboxDemandSTM::Emit( Signal signal ) const
{
    (void)signal;
}

void GearboxDemandSTM::CheckExpiry()
{
}

void GearboxDemandSTM::SetGearboxButtonAvailable(bool)
{
}

void GearboxDemandSTM::StartWaitForGearChangeTimer()
{
}

void GearboxDemandSTM::StopWaitForGearChangeTimer()
{
}

void GearboxDemandSTM::SignalEmitted(uint8_t areaIndex, uint8_t controlStationIndex, Signal signal)
{
    (void)areaIndex;
    (void)controlStationIndex;
    (void)signal;
}

void GearboxDemandSTM::HandleGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive )
{
    (void)gearboxButtonEvent;
    (void)gearboxButtonInactive;

} // HandleGearboxButtonEvent

HJTypes::GearboxState GearboxDemandSTM::GearboxDemand( )
{
    return HJTypes::GearboxState::Unknown;
}

} // namespace AVX3
