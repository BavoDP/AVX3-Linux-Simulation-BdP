/// Class to implement Fire-Fighting System (FFS) Interface state machine functions for a Propulsion-Line.
///

//Includes
#include "FFSInterfaceSTM.h"
#include "FFSController.h"

#include "LeadershipManager.h"
#include "PropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using OutputID = AVX3::FFSOutputController::OutputID;


namespace AVX3
{
    /// IStateMachine Changed() function implementation.
    ///
    void FFSInterfaceSTM::Changed( State previous, State current ) const
    {
        StateChanged( previous, current );
    }

    /// IStateMachine Emit() function implementation.
    ///
    void FFSInterfaceSTM::Emit( Signal signal ) const
    {
        SignalEmitted( signal );
    }

    JETfighterState FFSInterfaceSTM::FiFiState() const
    {
        if ( !IsRunning() )
        {
            return JETfighterState::NotFitted;
        }

        FFSInterfaceSTM::State state = GetState();
        switch ( state )
        {
        case FFSInterfaceSTM::State::Unavailable:
            return JETfighterState::Unavailable;
        case FFSInterfaceSTM::State::Available:
            return JETfighterState::Available;
        case FFSInterfaceSTM::State::Priming:
            return JETfighterState::Priming;
        default:
            break;
        }
        if ( SubstateOfPumpStationMode( state ) )
        {
            return JETfighterState::PumpStationMode;
        }
        if ( SubstateOfActive( state ) )
        {
            return JETfighterState::Active;
        }
        if ( SubstateOfThrottleShutdown( state ) )
        {
            return JETfighterState::ThrottleShutdown;
        }
        return JETfighterState::Unknown;
    }


    ///  Guard Function Implementations

    bool FFSInterfaceSTM::FiFiTypeIsShared()
    {
        return PropulsionControlParameters::FiFiTypeIsSharedEngine();
    }

    bool FFSInterfaceSTM::IsLeading()
    {
        return LeadershipManager::IsLeading( Group::PropulsionLine );
    }

    /// Action Function Implementations
    ///
    /// NOTE that most of the Digital Output Control is concentrated in `FFSController::Tick()`.
    /// Basically all of the pure "state-based" Outputs.
    /// That way it all gets refreshed regularly.
    ///

    void FFSInterfaceSTM::DisablePumpClutchInterlock()
    {
        FFSOutputController::SetOutput( OutputID::FFSPumpClutchInterlock, false );
    }

    void FFSInterfaceSTM::EnablePumpClutchInterlock()
    {
        FFSOutputController::SetOutput( OutputID::FFSPumpClutchInterlock, true );
    }

    void FFSInterfaceSTM::Start1sDelay()
    {
        _disengageDelay.StartOneShot( 1000 );
    }

}
// namespace AVX3
