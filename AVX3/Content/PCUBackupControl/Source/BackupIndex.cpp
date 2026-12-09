/// Backup Index
///
/// Static class to index all the Backup Control Sets in the Backup System of one PropulsionLine
/// This gives every Backup Control Set a unique and constant index, which may be used by other classes
/// to store their own variables.
///

// Includes
#include "BackupIndex.h"
#include "BackupModelManager.h"
#include "PCUBackupControl.h"

using namespace HamJet::Models;
using namespace HamJet::Types;

namespace AVX3
{

HamJet::RTE::Collections::ReferenceVector<SystemModels::AVX3::BackupControlSet,
                                          BackupIndex::MaximumBackupControlSetCount> BackupIndex::_backupControlSets;

void BackupIndex::Init( SystemModels::AVX3::SystemModel& model )
{
    Clear();

    // Go and find all our Backup Control Sets and put pointers to them in our list
    for ( const auto& areaIterator : model.Areas() )
    {
        for ( const auto& controlStationIterator: areaIterator.Item().ControlStations() )
        {
            for ( const auto& backupControlSetIterator : controlStationIterator.Item().BackupControlSets() )
            {
                if ( _backupControlSets.FreeSpace() >= 1 )
                {
                    SystemModels::AVX3::BackupControlSet& backupControlSet = backupControlSetIterator.Item();
                    if ( backupControlSet.TargetPropulsionLine() == PCUBackupControl::Context().Local.Location )
                    {
                        _backupControlSets.Add( backupControlSet );
                    }
                    else
                    {
                        // We have been bound to have a Backup Control set that isn't targetted at us?
                        _DEBUG_ASSERT_( false );
                    }
                }
            }
        }
    }
}

void BackupIndex::Clear()
{
    _backupControlSets.Clear();
}

uint32_t BackupIndex::FindIndex( HJTypes::AreaIndex areaIndex, HJTypes::ControlStationIndex controlStationIndex )
{
    for ( const auto& iterator : _backupControlSets )
    {
        if ( iterator.Item().ParentControlStation()->ParentArea()->Index() == areaIndex &&
             iterator.Item().ParentControlStation()->Index() == controlStationIndex )
        {
            return iterator.Index();
        }
    }
    // Got to the end without returning
    // Not found
    return MaximumBackupControlSetCount;
}

SystemModels::AVX3::BackupControlSet* BackupIndex::GetBackupControlSet( uint32_t index )
{
    return _backupControlSets.ItemIfExists(index);
}

}
