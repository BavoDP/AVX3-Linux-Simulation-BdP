/// Fire Fighting Index
///
/// Static class to index all the Fire Fighting Control Sets.
/// This gives every Fire Fighting Control Set a unique and constant index, which may be used by other classes
/// to store their own variables.
///

#pragma once

//Includes
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/Area/FireFightingControlSet.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Collections/Vector.h"

namespace AVX3
{
    class FireFightingIndex
    {
    public:
        /// Initialise the global collection of Fire Fighting Control Sets.
        /// Must be done every time the SystemModel is updated,
        /// but is done by hand not using a trigger because we need to make sure it happens before
        /// any of the other SystemModelUpdated handlers.
        ///
        static void Init( HamJet::Models::SystemModels::AVX3::SystemModel& model );

        /// Clears the Fire Fighting control set pointers
        /// Resets fire fighting control set count to 0
        ///
        static void Clear();

        /// Find the index of the FiFi Control Set belonging to the given Area, ControlStation and Location
        /// Returns MaximumFireFightingControlSets on failure
        ///
        static uint32_t FindIndex( HamJet::Types::HJTypes::AreaIndex areaIndex,
                                   HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                                   HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Get the Fire Fighting Control Set at a given index
        /// Returns nullptr on failure
        ///
        static HamJet::Models::SystemModels::AVX3::FireFightingControlSet* ItemIfExists( uint32_t index );

        /// Get a count of how many Fire Fighting Control Sets are in the System
        ///
        static uint32_t Count() { return _fifiControlSets.Count(); }

        /// For consistency, use SystemConstraints to limit the maximum number of FireFightingControlSet
        ///
        static constexpr uint32_t MaximumFireFightingControlSetCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFireFightingControlSets;

    private:
        /// Private constructor as this is a static class
        FireFightingIndex() = delete;
        ~FireFightingIndex() = delete;

        static HamJet::RTE::Collections::ReferenceVector<HamJet::Models::SystemModels::AVX3::FireFightingControlSet,
                                                         MaximumFireFightingControlSetCount> _fifiControlSets;
    };

}
