/// A Fault Cache represents the overall state of the system with respect to many different error conditions.
/// Iterating through the Node Table repeatedly is very slow, however mostly we only care about whether a Fault is present anywhere in the System.
/// In some cases it is Control Station or PropulsionLine specific, however it never requires resolution down to the Node level.
/// Therefore it represents a significant time optimisation to collate all Faults (and some other special conditions)
/// to the least-specific granularity as possible, by iterating over a View of Nodes only once, and then re-using the cached information.
/// This does have a space trade-off, however as long as the cache can fit on the stack for the short duration it is required each time,
/// there is no permanent space impact.
///
/// The Backup fault Cache collates faults in the Backup System by iterating over a View of Nodes.
/// Nodes that are not relevant to the Backup System are ignored, and querying is implemented largely by an overload set of
/// bool IsPresent(Flags<T>) const functions.
/// It is designed to be constructed from scratch, once at the start of each polling cycle, and passed by const reference for re-use.
///

#pragma once

#include "AVX3SystemTracking/FaultCache.h"
#include "HamRTime/Collections/Vector.h"

namespace HamJet::SystemAccess::AVX3
{
    class BackupFaultCache : private FaultCache
    {
    public:
        BackupFaultCache( NodeVectorView nodes, HamJet::Types::HJTypes::GUID28 localUnitGUID );

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::BIUConsoleFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _biuFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::BIUConsoleFaultFlagID> faults ) const
        {
            return _biuFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::PCUBackupControlFaultFlagID> faults ) const
        {
            return _pcuBackupFaults.ContainsAny( faults );
        }

        bool BackupControlSetIsPresentAtStation( uint_fast8_t controlStationIndex ) const
        {
            return _backupControlSetAtStation.IsPresent( controlStationIndex );
        }

        bool BackupControlSetIsPresent() const
        {
            return _backupControlSetAtStation.IsPresent();
        }

    private:
        FaultsAtStation<HamJet::Types::AVX3Types::BIUConsoleFaultFlagID> _biuFaultsAtStation;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::PCUBackupControlFaultFlagID> _pcuBackupFaults;
        IsPresentAtStation _backupControlSetAtStation;
    };
}
