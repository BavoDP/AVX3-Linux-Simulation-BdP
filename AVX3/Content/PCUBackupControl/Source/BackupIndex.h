/// Backup Index
///
/// Static class to index all the Backup Control Sets in the Backup System of one PropulsionLine
/// This gives every Backup Control Set a unique and constant index, which may be used by other classes
/// to store their own variables.
///

#pragma once

//Includes
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Collections/Vector.h"

namespace AVX3
{
    class BackupIndex
    {
    public:
        /// Initialise the Backup System. Must be done every time the SystemModel is updated,
        /// but is done by hand not using a trigger because we need to make sure it happens before
        /// any of the other SystemModelUpdated handlers.
        ///
        static void Init( HamJet::Models::SystemModels::AVX3::SystemModel& model );

        /// Clears the backup control set pointers
        /// Resets backup control set count to 0
        ///
        static void Clear();

        /// Find the index of the Backup Control Set belonging to the given Area and ControlStation
        /// Returns MaximumBackupControlSetCount on failure
        ///
        static uint32_t FindIndex( HamJet::Types::HJTypes::AreaIndex areaIndex, HamJet::Types::HJTypes::ControlStationIndex controlStationIndex );

        /// Get the Backup Control Set at a given index
        /// Returns nullptr on failure
        ///
        static HamJet::Models::SystemModels::AVX3::BackupControlSet* GetBackupControlSet( uint32_t index );

        /// Get a count of how many Backup Control Sets are in the BackupControlSystem
        ///
        static uint32_t BackupControlSetCount() { return _backupControlSets.Count(); }

        /// For consistency, use SystemConstraints to limit the maximum number of BackupControlSets
        ///
        static const uint32_t MaximumBackupControlSetCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBackupControlSetsPerPropulsionLine;

    private:
        /// Private constructor as this is a static class
        BackupIndex() = delete;

        static HamJet::RTE::Collections::ReferenceVector<HamJet::Models::SystemModels::AVX3::BackupControlSet,
                                                         MaximumBackupControlSetCount> _backupControlSets;
    };

}
