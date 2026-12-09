/// A Check for the RemoteControlSets in the System Model.
/// Handles both Standard and Three Axis Control Sets
///

#pragma once

// Includes
#include "Check.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Patterns/Functor.h"

namespace HamJet::Models::SystemModels::AVX3
{
    class RemoteControlSetCheck : public Check
    {
    public:
        /// Go and perform the given check on the Remote Control Set at the given index.
        /// Automatically increments or resets the index as appropriate, so that
        /// repeated checking will iterate through all Remote Control Sets.
        /// Should be called with controlSetIndex=0 and controlSetType=Standard on the first instance.
        ///
        RemoteControlSetCheck( SystemModel& systemModel,
                               uint32_t& controlSetIndex,
                               HamJet::Types::HJTypes::ControlSetType& controlSetType,
                               HamJet::RTE::Patterns::IFunctor<bool,
                               HamJet::Models::SystemModels::AVX3::RemoteControlSet&>& checkFunctor );

        /// Go and perform the given check on the Standard Control Set at the given index.
        /// Automatically increments or resets the index as appropriate, so that
        /// repeated checking will iterate through all Standard Control Sets.
        /// Should be called with controlSetIndex=0 on the first instance.
        ///
        RemoteControlSetCheck( SystemModel& systemModel,
                               uint32_t& controlSetIndex,
                               HamJet::RTE::Patterns::IFunctor<bool,
                               HamJet::Models::SystemModels::AVX3::StandardControlSet&>& checkFunctor );

        /// Go and perform the given check on the Three Axis Control Set at the given index.
        /// Automatically increments or resets the index as appropriate, so that
        /// repeated checking will iterate through all hree Axis Control Sets.
        /// Should be called with controlSetIndex=0 on the first instance.
        ///
        RemoteControlSetCheck( SystemModel& systemModel,
                               uint32_t& controlSetIndex,
                               HamJet::RTE::Patterns::IFunctor<bool,
                               HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet&>& checkFunctor );

        HamJet::Types::HJTypes::AreaIndex AreaIndex;
        HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
        HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex;
        HamJet::Types::HJTypes::ControlSetType ControlSetType;
        HamJet::Types::HJTypes::ControlSetIndex ControlSetIndex;

    private:
        /// Set up the correct initial state for all cases.
        ///
        void Init();

        /// A check on a Standard Control Set
        ///
        void Check( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet,
                    bool result );

        /// A check on a Three Axis Control Set
        ///
        void Check( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                    bool result );

        /// The common Check for all RemoteControlSets.
        /// Must also specify the Control Set Type manually.
        ///
        void Check( HamJet::Models::SystemModels::AVX3::RemoteControlSet& controlSet,
                    HamJet::Types::HJTypes::ControlSetType controlSetType,
                    bool result );
    };

}
// namespace HamJet::Models::SystemModels::AVX3
