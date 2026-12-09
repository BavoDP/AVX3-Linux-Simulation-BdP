/// Vessel Power Mode STM for Series Hybrid.
/// This STM is simpler than its Parallel Hybrid counterpart, as it does not do much more than tracking the latest user input.
///

#include "SeriesHybridVesselPowerModeSTM.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;

VesselPowerMode SeriesHybridVesselPowerModeSTM::PowerMode() const
{
    switch ( _state )
    {
        case State::Electric:
            return VesselPowerMode::Electric;
        case State::GensetNominal:
            return VesselPowerMode::GensetNominal;
        case State::GensetMaximum:
            return VesselPowerMode::GensetMaximum;
        case State::Diesel:
            return VesselPowerMode::Diesel;
        default:
            _DEBUG_ASSERT_( false );
            return VesselPowerMode::Invalid;
    }
}

void SeriesHybridVesselPowerModeSTM::HandleButtonPressed( Button button )
{
    // Note: no change detection here. We want to trigger the State Changed event whenever the button is pressed.
    // This allows re-assertion of the Power Mode, the same as a Parallel Hybrid.
    switch ( button )
    {
        case Button::Electric:
            SetState( State::Electric, true );
            break;
        case Button::GensetNominal:
            SetState( State::GensetNominal, true );
            break;
        case Button::GensetMaximum:
            SetState( State::GensetMaximum, true );
            break;
        case Button::Diesel:
            SetState( State::Diesel, true );
            break;
        default:
            // Should never see anything else
            _DEBUG_ASSERT_( false );
            break;
    }
}

void SeriesHybridVesselPowerModeSTM::SynchroniseTo( VesselPowerMode powerMode )
{
    switch ( powerMode )
    {
        case VesselPowerMode::Electric:
            SetState( State::Electric, false );
            break;
        case VesselPowerMode::GensetNominal:
            SetState( State::GensetNominal, false );
            break;
        case VesselPowerMode::GensetMaximum:
            SetState( State::GensetMaximum, false );
            break;
        case VesselPowerMode::Diesel:
            SetState( State::Diesel, false );
            break;
        default:
            // Should never see anything else
            _DEBUG_ASSERT_( false );
            break;
    }
}

void SeriesHybridVesselPowerModeSTM::SetState( State state, bool forceStateChanged )
{
    State prior = _state;
    _state = state;
    if ( ( prior != state ) || forceStateChanged )
    {
        _stateChanged();
    }
}
