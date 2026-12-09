/// Vessel Power Mode STM for Series Hybrid.
/// This STM is simpler than its Parallel Hybrid counterpart, as it does not do much more than tracking the latest user input.
///

#pragma once

#include "AVX3Types/Types.h"
#include "HamRTime/Patterns/Functor.h"

namespace AVX3
{
    class SeriesHybridVesselPowerModeSTM
    {
    public:
        enum class State
        {
            Electric,
            GensetNominal,
            GensetMaximum,
            Diesel,
        };

        enum class Button
        {
            Electric,
            GensetNominal,
            GensetMaximum,
            Diesel,
            Count
        };

        explicit SeriesHybridVesselPowerModeSTM( HamJet::RTE::Patterns::IFunctor0<void>& stateChanged ) :
            _state ( State::Electric ),
            _stateChanged( stateChanged )
        {}

        HamJet::Types::AVX3Types::VesselPowerMode PowerMode() const;

        /// Change state to match the pressed button.
        /// Will always trigger the StateChanged callback passed in.
        /// This allows re-assertion of the currently selected state, if any action is required.
        ///
        void HandleButtonPressed( Button button );

        /// Synchronise to the Leader's STM.
        /// Only triggers the StateChanged callback if the state does change.
        ///
        void SynchroniseTo( HamJet::Types::AVX3Types::VesselPowerMode powerMode );

    private:
        void SetState( State state, bool forceStateChanged );

        State _state;
        HamJet::RTE::Patterns::IFunctor0<void>& _stateChanged;
    };
}
