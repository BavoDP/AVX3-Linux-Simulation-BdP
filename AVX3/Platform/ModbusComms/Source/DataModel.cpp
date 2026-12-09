/// The Data Model for a Modbus Server and Client is the same: A set of the four Primary Tables.
///

#include <stdint.h>
#include <algorithm>
#include "ModbusComms/DataModel.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/PrimaryTable.h"
#include "HamRTime/Math/Arithmetic.h"

using namespace HamJet::Comms::Modbus;
using namespace HamJet::RTE::Math;

namespace
{
    using ClientDataItemFunction = void( ClientDataItem& );
    void ForEach( ClientDataItem& firstItem, uint16_t count, ClientDataItemFunction* pfunction )
    {
        ClientDataItem* pitem = &firstItem;
        while ( ( count > 0 ) && ( pitem != nullptr ) )
        {
            ( *pfunction )( *pitem );
            count = SubtractOnlyToZero( count, pitem->LocationCount() );
            pitem = pitem->Next();
        }
    }
}

ClientDataItem* ClientDataModel::FirstItem( PrimaryTable table )
{
    return static_cast<ClientDataItem*>( _tables[table].First() );
}

void ServerDataModel::Clear()
{
    ClearTables();
    for ( auto& index : _indices )
    {
        index.Clear();
    }
}

DataItem* ServerDataModel::Find( PrimaryTable table, DataItemAddress address )
{
    auto* pdataItem = FindStartingPoint( table, address );
    while ( pdataItem != nullptr )
    {
        const auto start = pdataItem->Address();
        // Use uint32_t here to avoid overflowing a uint16_t based check.
        // Note this is one past the last address of interest, a bit like an end iterator.
        const uint32_t end = start + pdataItem->LocationCount();
        if ( address < end )
        {
            // If the address we're looking for is also < start, it means it is before the item we're
            // currently inspecting, i.e. it hits either a leading or internal gap in the table.
            // In that case, we are returning the first data item past the gap.
            // Otherwise, we are returning an item that is an overlap or exact match.
            break;
        }
        pdataItem = pdataItem->Next();
    }

    return pdataItem;
}

ClientDataModel::AddressCount ClientDataModel::CountAddresses( ClientDataItem& firstItem, uint16_t maximumCount, uint16_t maximumGap, bool stopIfWriteNotNeeded )
{
    if ( stopIfWriteNotNeeded && !firstItem.WriteNeeded() )
    {
        // This item doesn't need writing.
        // We stop and return a count of 0, but we do advance the pointer to the next item.
        return { 0, firstItem.Next() };
    }

    uint16_t count = firstItem.LocationCount();
    if ( count > maximumCount )
    {
        // The first item by itself can't fit in the maximum count.
        // In real code, this is not going to happen because maximumCount is determined by the maximumRequestCount of the Function.
        // However unit tests also use this function, and they can sometimes do some strange things.
        // We stop and return a count of 0, but we do advance the pointer to the next item.
        _DEBUG_ASSERT_( false );
        return { 0, firstItem.Next() };
    }

    DataItemAddress lastAddressOfInterest = firstItem.Address() + ( firstItem.LocationCount() - 1 );
    ClientDataItem* pnext = firstItem.Next();
    while ( pnext != nullptr )
    {
        uint16_t addressGap = pnext->Address() - lastAddressOfInterest - 1;
        uint32_t increment = addressGap + pnext->LocationCount();
        if ( ( ( count + increment ) > maximumCount ) ||
             ( addressGap > maximumGap ) ||
             ( stopIfWriteNotNeeded && !pnext->WriteNeeded() ) )
        {
            // Stop!
            break;
        }
        else
        {
            count += increment;
            lastAddressOfInterest = pnext->Address() + ( pnext->LocationCount() - 1 );
            pnext = pnext->Next();
        }
    }
    return { count, pnext };
}

DataItem* ServerDataModel::FindSpan( PrimaryTable table, DataItemAddress startingAddress, uint16_t requestedCount,
                                     bool allowAllGaps, bool allowInternalGaps, bool allowLeadingAndTrailingGaps )
{
    if ( allowAllGaps )
    {
        // "All" should mean "All"
        _DEBUG_ASSERT_( allowInternalGaps );
        allowInternalGaps = true;

        _DEBUG_ASSERT_( allowLeadingAndTrailingGaps );
        allowLeadingAndTrailingGaps = true;
    }

    // We can very efficiently check for trailing gaps, so do that first.
    // Use uint32_t here to avoid overflowing a uint16_t based check.
    // It's unexpected, but valid, for a request to attempt to read 65535.
    // Even though we use that as a sentinel for an Invalid Data Addess, a DataItem
    // with a LocationCount of 2 or more could still occupy it.
    // Note this is one past the last address of interest, a bit like an end iterator.
    const uint32_t endAddress = startingAddress + requestedCount;

    if ( const auto* plastItem = _tables[table].Last();
         plastItem != nullptr )
    {
        const uint32_t endOfTable = ( plastItem->Address() + plastItem->LocationCount() );
        if ( endAddress > endOfTable )
        {
            // The last address is past the end of the table.
            return nullptr;
        }
    }
    else
    {
        // It's an empty table, all addresses will be gaps
        return nullptr;
    }

    auto* pfirstItem = Find( table, startingAddress );

    // The Starting Address being past the end of the table should have been detected by the check above.
    _DEBUG_ASSERT_( pfirstItem != nullptr );
    if ( pfirstItem == nullptr )
    {
        // Should never happen, but bung out now to protect the code below
        return nullptr;
    }
    else if ( pfirstItem->Address() >= endAddress )
    {
        // Forget about leading/trailing/internal distinctions, the entire span is a gap!
        // This is the maximal level of permissiveness, and is only allowed if all gaps are allowed.
        if ( allowAllGaps )
        {
            // No need to check further:
            return pfirstItem;
        }
        else
        {
            // Disallowed:
            return nullptr;
        }
    }
    else if ( allowLeadingAndTrailingGaps && allowInternalGaps )
    {
        // No need to check further:
        return pfirstItem;
    }
    else if ( !allowLeadingAndTrailingGaps &&
              ( startingAddress < pfirstItem->Address() ) )
    {
        // Disallowed:
        return nullptr;
    }
    // else: We need to run through the span and check for gaps.

    // First, make sure we align our loop to work in terms of entire data items.
    // If the starting address is less than or equal to the first item's address,
    // it's either an exact match or an allowed leading gap.
    // Otherwise, the span starts inside the boundary of a multi-register data item.
    // Whether this is valid may depend on the type of DataItem.
    // PENDING: We may want an extra check here. For now, we allow this.
    // In that case we skip forward to start checking from the next whole item
    auto* pitem = ( startingAddress <= pfirstItem->Address() ) ? pfirstItem : pfirstItem->Next();
    if ( pitem == nullptr )
    {
        // The request is partway through the last item in the table.
        // We've checked that the span doesn't run off the end of the table,
        // so this is a valid (but very niche) request and there's nothing more to check.
        return pfirstItem;
    }

    // Use uint32_t here as well to avoid the chance of an infinite loop:
    uint32_t address = pitem->Address();
    // Check for internal and/or trailing gaps.
    // We can only tell whether the gap was internal or trailing once we get to the end address.
    bool lastAddressWasGap = false;
    while ( address < endAddress )
    {
        if ( pitem == nullptr )
        {
            // We should never run off the end of the table, because we checked this earlier.
            _DEBUG_ASSERT_( pitem != nullptr );
            return nullptr;
        }
        else if ( address != pitem->Address() )
        {
            // Hit a gap
            if ( allowInternalGaps )
            {
                // Record that we hit a gap, and skip ahead over the gap to the next item:
                lastAddressWasGap = true;
                address = pitem->Address();
            }
            else
            {
                // Disallowed:
                return nullptr;
            }
        }
        else
        {
            // Keep going
            lastAddressWasGap = false;
            address += pitem->LocationCount();
            pitem = pitem->Next();
        }
    }

    if ( lastAddressWasGap && !allowLeadingAndTrailingGaps )
    {
        // Ended with a disallowed trailing gap:
        return nullptr;
    }

    if ( !lastAddressWasGap && ( address > endAddress ) )
    {
        // The final `address += pitem->LocationCount()` didn't land us exactly on the endAddress,
        // meaning the Span ends inside the boundary of a multi-register data item.
        // Whether this is valid may depend on the type of DataItem.
        // PENDING: We may want an extra check here. For now, we allow this.
        // This branch is just here for exposition.
    }

    // No gap detected:
    return pfirstItem;
}

void ClientDataModel::SignalWriteStarted( ClientDataItem& firstItem, uint16_t count )
{
    ForEach( firstItem, count, []( ClientDataItem& item ) { item.WriteStarted(); } );
}

void ClientDataModel::SignalWriteSucceeded( ClientDataItem& firstItem, uint16_t count )
{
    ForEach( firstItem, count, []( ClientDataItem& item ) { item.WriteSucceeded(); } );
}

void ClientDataModel::SignalWriteFailed( ClientDataItem& firstItem, uint16_t count )
{
    ForEach( firstItem, count, []( ClientDataItem& item ) { item.WriteFailed(); } );
}

bool ClientDataModel::AddDataItem( ClientDataItem& dataItem )
{
    if ( !dataItem.IsFitted() )
    {
        return false;
    }
    if ( dataItem.Table() > PrimaryTable::Last )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    AddToTable( dataItem, _tables[dataItem.Table()] );
    return true;
}

bool ServerDataModel::AddDataItem( DataItem& dataItem )
{
    if ( !dataItem.IsFitted() )
    {
        return false;
    }
    if ( dataItem.Table() > PrimaryTable::Last )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    AddToTable( dataItem, _tables[dataItem.Table()] );
    return true;
}

void DataModel::ClearTables()
{
    for ( auto& table : _tables )
    {
        table.Clear();
    }
}

void DataModel::AddToTable( DataItem& item, Table& table )
{
    if ( table.IsEmpty() )
    {
        table.AddFirst( item );
    }
    else if ( table.Last()->Address() < item.Address() )
    {
        table.AddLast( item );
    }
    else if ( table.First()->Address() > item.Address() )
    {
        table.AddFirst( item );
    }
    else
    {
        // Out of order add
        DataItem* plast = table.First();
        bool stop = false;
        while ( ( plast->Next() != nullptr ) && !stop )
        {
            if ( plast->Next()->Address() == item.Address() )
            {
                // Already something with that address!
                _DEBUG_ASSERT_( false );
                stop = true;
            }
            if ( plast->Next()->Address() > item.Address() )
            {
                table.AddAfter( plast, item );
                stop = true;
            }
            plast = plast->Next();
        }
    }
}

void ServerDataModel::BuildIndices()
{
    for ( auto& primaryTable : { PrimaryTable::DiscreteInput, PrimaryTable::Coil, PrimaryTable::InputRegister, PrimaryTable::HoldingRegister } )
    {
        const auto& table = _tables[primaryTable];
        auto& index = _indices[primaryTable];
        index.Clear();

        // We don't need to store the first item: we already store .First() in the table.
        // This lets us have a shorter stride for the same Index capacity.
        // The first item in the index will be the `stride`'th item in the table.
        // The worst case "walk" (including the starting item) will be equal to the stride.
        // Subtract one from the itemCount to account for skipping the first item.
        //
        // We want the smallest stride that doesn't overflow the index capacity.
        // .First() plus `capacity` index entries divide the table into
        // `capacity + 1` walks. Choose the smallest stride for which each
        // walk contains at most `stride` items.
        const uint32_t stride = Ceil( table.Count(), Index::Capacity() + 1 );

        if ( stride <= 1 )
        {
            // No real point storing an index, we can iterate quickly enough
            // starting from .First() anyway.
            continue;
        }

        uint32_t i = 0;
        for ( auto& dataItem : table )
        {
            if ( ( i > 0 ) &&
                 ( ( i % stride ) == 0 ) )
            {
                index.Add( &dataItem );
            }
            i++;
        }
    }
}

DataItem* ServerDataModel::FindStartingPoint( PrimaryTable table, DataItemAddress address )
{
    // If the index is empty, we'll just return the first item in the table.
    // If the table is empty, this will be nullptr.
    DataItem* presult = _tables[table].First();
    const auto& index = _indices[table];

    // Binary search for the first indexed item with address > target
    // This is a performance optimisation: might as well make it optimal!
    auto* piter = std::upper_bound( index.begin(), index.end(), address,
                                    []( DataItemAddress addr, const DataItem* pitem )
                                    {
                                        return addr < pitem->Address();
                                    } );

    if ( piter != index.begin() )
    {
        // Rewind to get the item before the upper_bound result (last item with address <= target)
        --piter;
        presult = *piter;
    }
    // else: All indexed items are > address, so return First()

    return presult;
}
