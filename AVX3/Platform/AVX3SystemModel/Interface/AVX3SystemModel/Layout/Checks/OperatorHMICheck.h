/// A Check for the OperatorHMIs in the System Model.
///

#pragma once

// Includes
#include "Check.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Patterns/Functor.h"

namespace HamJet::Models::SystemModels::AVX3
{
    class OperatorHMICheck : public Check
    {
    public:
        using OperatorHMIToBool = HamJet::RTE::Patterns::IFunctor<bool,
            HamJet::Models::SystemModels::AVX3::OperatorHMI&>;
        /// Go and perform the given check on the Operator HMI at the given index.
        /// Automatically increments or resets the index as appropriate, so that
        /// repeated checking will iterate through all Operator HMIs.
        /// Should be called with operatorHMIIndex=0 on the first instance.
        ///
        /// Operator HMI Checks are subcoded on Area/ControlStation/OperatingPosition Indices.
        /// This means that where multiple Operator HMIs are at the same Operating Position,
        /// even though they are performing different Roles, they will alias.
        /// In short, without adding Role to the Alarm subcode, Alarms must be limited to specific sets of non-aliasing Operator HMI Roles.
        /// Therefore it is mandatory to provide a filter function to ensure aliasing cannot happen.
        ///
        OperatorHMICheck( SystemModel& systemModel,
                          uint32_t& operatorHMIIndex,
                          OperatorHMIToBool& checkFunctor,
                          OperatorHMIToBool& filterFunctor );

        HamJet::Types::HJTypes::AreaIndex AreaIndex;
        HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
        HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex;

    private:
        /// Perform a check on an Operator HMI
        ///
        void Check( const HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                    bool result );

    };

}
