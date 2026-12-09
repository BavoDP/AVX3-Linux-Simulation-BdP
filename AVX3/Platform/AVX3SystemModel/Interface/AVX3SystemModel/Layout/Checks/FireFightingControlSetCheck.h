/// A Check for the FireFightingControlSet in the System Model.
///

#pragma once

// Includes
#include "Check.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Patterns/Functor.h"

namespace HamJet::Models::SystemModels::AVX3
{
    class FireFightingControlSetCheck : public Check
    {
    public:
        /// Go and perform the given check on the Fire Fighting Control Set at the given index.
        /// Automatically increments or resets the index as appropriate, so that
        /// repeated checking will iterate through all Fire Fighting Control Sets.
        /// Should be called with controlSetIndex=0 on the first instance.
        ///
        FireFightingControlSetCheck( SystemModel& systemModel, uint32_t controlSetIndex, uint32_t& fificontrolSetIndex,
                                     HamJet::RTE::Patterns::IFunctor<bool, FireFightingControlSet&>& checkFunctor );

        HamJet::Types::HJTypes::AreaIndex AreaIndex;
        HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
        HamJet::Types::HJTypes::PropulsionLineLocation TargetLocation;

    private:
        /// Set up the correct initial state for all cases.
        ///
        void Init();

        /// A check on a Fire Fighting Control Set
        ///
        void Check( ControlStation& controlStation, FireFightingControlSet& fificontrolSet, bool result );
    };
}
