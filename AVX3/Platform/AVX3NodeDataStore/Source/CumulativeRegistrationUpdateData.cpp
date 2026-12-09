/// The Cumulative Registration Update Data (CRUD) that can be stored and retrieved.
/// Contains the cumulation of Unit Additions and Removals (Registration Update Data).
///
/// NOTE: The i'th element in the Removed Unit list does not necessarily correspond to
///       the i'th element in the Added Unit list.
///

#include "AVX3NodeDataStore/CumulativeRegistrationUpdateData.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;

CumulativeRegistrationUpdateData::CumulativeRegistrationUpdateData()
{
    _removedUnitsCount = _addedUnitsCount = 0;
    _capacityOverflowed = false;

    for ( uint_fast8_t i = 0; i < Capacity; i++ )
    {
        _removedUnits[i] = _addedUnits[i] = GUID28::None;
    }
}

void CumulativeRegistrationUpdateData::Load( const AVX3Protocol::CumulativeRegistrationUpdateData& message )
{
    static_assert( (Capacity == AVX3Protocol::CumulativeRegistrationUpdateData::AddedUnitGUIDsCapacity) &&
                   (Capacity == AVX3Protocol::CumulativeRegistrationUpdateData::RemovedUnitGUIDsCapacity),
                   "Expect Cumulative Registration Update Data capacities in Protocol and Node Data Store to align" );

    CopyArray( _removedUnits, message.RemovedUnitGUIDs );
    CopyArray( _addedUnits, message.AddedUnitGUIDs );
    for ( _removedUnitsCount = 0;
         (_removedUnitsCount < Capacity) && IsInRange( _removedUnits[_removedUnitsCount] );
          _removedUnitsCount++ )
    { }
    for ( _addedUnitsCount = 0;
         (_addedUnitsCount < Capacity) && IsInRange( _addedUnits[_addedUnitsCount] );
          _addedUnitsCount++ )
    { }
    // We might be full, but by definition this can never overflow...
    _capacityOverflowed = false;
}

bool CumulativeRegistrationUpdateData::Merge( GUID28 removedUnit, GUID28 addedUnit )
{
    ErrorNo result = ErrorUnknown;

    if ( _capacityOverflowed )
    {
        // Already overflowed capacity and dropped data, registration update data is therefore invalid so bug out early.
        result = ErrorNoSpace;
    }
    else
    {
        uint32_t addedRemovedUnitIndex = IndexInArray( _removedUnits, addedUnit, _removedUnitsCount );
        uint32_t removedAddedUnitIndex = IndexInArray( _addedUnits, removedUnit, _addedUnitsCount );

        uint32_t removedUnitIndex = IndexInArray( _removedUnits, removedUnit, _removedUnitsCount );
        uint32_t addedUnitIndex = IndexInArray( _addedUnits, addedUnit, _addedUnitsCount );

        if ( ( addedRemovedUnitIndex < _removedUnitsCount ) &&
             ( removedAddedUnitIndex < _addedUnitsCount ) )
        {
            // Previously removed unit replaced a previously added unit
            (void)RemoveIndexFromArray( _removedUnits, addedRemovedUnitIndex, static_cast<GUID28>( GUID28::None ) );
            _removedUnitsCount--;
            (void)RemoveIndexFromArray( _addedUnits, removedAddedUnitIndex, static_cast<GUID28>( GUID28::None ) );
            _addedUnitsCount--;
            result = ErrorOK;
        }
        else if ( addedRemovedUnitIndex < _removedUnitsCount )
        {
            // Previously removed unit has now been added
            // Directly replace it with the new removed unit
            _removedUnits[addedRemovedUnitIndex] = removedUnit;
            result = ErrorOK;
        }
        else if ( removedAddedUnitIndex < _addedUnitsCount )
        {
            // Previously added unit has now been removed
            // Directly replace it with the new added unit
            _addedUnits[removedAddedUnitIndex] = addedUnit;
            result = ErrorOK;
        }
        else if ( ( removedUnitIndex == UINT32_MAX ) &&
                  ( addedUnitIndex == UINT32_MAX ) )
        {
            // Newly removed and newly added units
            if ( ( _removedUnitsCount < Capacity ) &&
                 ( _addedUnitsCount < Capacity ) )
            {
                _removedUnits[_removedUnitsCount++] = removedUnit;
                _addedUnits[_addedUnitsCount++] = addedUnit;
                result = ErrorOK;
            }
            else
            {
                _capacityOverflowed = true;
                result = ErrorNoSpace;
            }
        }
        else
        {
            //  Conflict, either:
            //  * newly removed unit was already removed
            //  * newly added unit was already added
            result = ErrorInvalid;
        }
    }

    return ErrorOK == result;
}
