/// Fire Fighting Index
///
/// Static class to index all the Fire Fighting Control Sets.
/// This gives every Fire Fighting Control Set a unique and constant index, which may be used by other classes
/// to store their own variables.
///

// Includes
#include "FireFightingIndex.h"

using namespace HamJet::Models;
using namespace HamJet::Types;

namespace AVX3
{

HamJet::RTE::Collections::ReferenceVector<SystemModels::AVX3::FireFightingControlSet,
                                          FireFightingIndex::MaximumFireFightingControlSetCount> FireFightingIndex::_fifiControlSets;

void FireFightingIndex::Init( SystemModels::AVX3::SystemModel& model )
{
    Clear();

    // Go and find all our FiFi Control Sets and put pointers to them in our list
    for ( const auto& areaIterator : model.Areas() )
    {
        for ( const auto& controlStationIterator : areaIterator.Item().ControlStations() )
        {
            for ( const auto& fifiControlSetIterator : controlStationIterator.Item().FireFightingControlSets() )
            {
                if ( _fifiControlSets.FreeSpace() > 0 )
                {
                    _fifiControlSets.Add( fifiControlSetIterator.Item() );
                }
                else
                {
                    _DEBUG_ASSERT_INFO_( false, "_fifiControlSets is not big enough!" );
                }
            }
        }
    }
}

void FireFightingIndex::Clear()
{
    _fifiControlSets.Clear();
}

uint32_t FireFightingIndex::FindIndex( HJTypes::AreaIndex areaIndex, HJTypes::ControlStationIndex controlStationIndex,
                                       HJTypes::PropulsionLineLocation location )
{
    for ( const auto& iterator : _fifiControlSets )
    {
        if ( ( iterator.Item().TargetPropulsionLine() == location ) &&
             ( iterator.Item().ParentControlStation()->ParentArea()->Index() == areaIndex ) &&
             ( iterator.Item().ParentControlStation()->Index() == controlStationIndex ) )
        {
            return iterator.Index();
        }
    }
    // Got to the end without returning
    // Not found
    return MaximumFireFightingControlSetCount;
}

SystemModels::AVX3::FireFightingControlSet* FireFightingIndex::ItemIfExists( uint32_t index )
{
    return _fifiControlSets.ItemIfExists(index);
}

}
