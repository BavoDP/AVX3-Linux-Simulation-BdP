/// The Data Model for a Modbus Server and Client are broadly the same: A set of the four Primary Tables.
/// However the nature of the Data Items and the operations required are different, so there are two implementations here.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Collections/SinglyLinkedList.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/Collections/Vector.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/PrimaryTable.h"

namespace HamJet::Comms::Modbus
{
    class DataModel
    {
    public:
        static constexpr uint32_t TableCount = PrimaryTableCount;

    protected:
        // We don't need to template the Table on the type of DataItem, because it's only used here as a pointer
        // to a base class anyway. We instead depend on the inheriting implementations to provide a safe interface
        // using the correct type of Data Item for their usage.
        using Table = HamJet::RTE::Collections::SinglyLinkedList<DataItem>;

        /// Clear all Tables in this DataModel.
        /// This doesn't destroy the DataItems, it only stops the Tables from holding pointers to them.
        ///
        void ClearTables();

        /// Sorted insert, all Tables are sorted by Address.
        /// Assumes IsFitted has already been checked.
        /// Tables being sorted by address is required to be able to easily navigate spans of
        /// contiguous DataItems for batched Reads/Writes.
        ///
        void AddToTable( DataItem& item, Table& table );

        HamJet::RTE::Collections::EnumMap<PrimaryTable, Table, TableCount> _tables = {};

    };

    /// Caution: All functions that take a PrimaryTable argument will assert if the argument is out of range.
    /// It is the responsibility of the user to ensure only valid PrimaryTables are specified.
    class ClientDataModel : public DataModel
    {
    public:
        /// Clear all Tables in this DataModel.
        /// This doesn't destroy the DataItems, it only stops the Tables from holding pointers to them.
        ///
        void Clear() { ClearTables(); }

        /// Returns a pointer to the first DataItem in the given table.
        /// If the table is empty, returns nullptr.
        ///
        ClientDataItem* FirstItem( PrimaryTable table );

        /// The result for the CountAddresses function:
        /// The count of addresses (including the first item given),
        /// and a pointer to the next item in the same table that wasn't included in the Count.
        /// If the entire rest of the table was included, the pointer will be nullptr.
        ///
        struct AddressCount
        {
            uint16_t Count;
            ClientDataItem* pNext;
        };

        /// Starting from the given DataItem, look ahead through the table until:
        /// * The maximum count of addresses is reached, or would be exceeded by including the next item, or
        /// * A gap between the last address of interest and the next item is bigger than the maximum allowed, or
        /// * We are configured to stop if we hit an item that doesn't need writing and the current item doesn't need writing, or
        /// * The end of the table is reached.
        /// Returns a result containing the count of register addresses that were able to be spanned by this look ahead,
        /// and a pointer to the DataItem that caused the look ahead to stop before reaching the end of the table.
        ///
        AddressCount CountAddresses( ClientDataItem& firstItem, uint16_t maximumCount, uint16_t maximumGap, bool stopIfWriteNotNeeded );

        /// Signal that a Write has been started for the given batch of DataItems.
        ///
        void SignalWriteStarted( ClientDataItem& firstItem, uint16_t count );

        /// Signal that the Write has failed for the given batch of DataItems.
        ///
        void SignalWriteSucceeded( ClientDataItem& firstItem, uint16_t count );

        /// Signal that the Write has succeeded for the given batch of DataItems.
        ///
        void SignalWriteFailed( ClientDataItem& firstItem, uint16_t count );

        /// Add a Client Data Item to the Model.
        /// Returns false and does not add the item if it is NotFitted.
        /// Invalid Data Items (e.g. representing a Register value on a Discrete table)
        /// must report themselves as NotFitted.
        ///
        bool AddDataItem( ClientDataItem& dataItem );
    };

    /// Caution: All functions that take a PrimaryTable argument will assert if the argument is out of range.
    /// It is the responsibility of the user to ensure only valid PrimaryTables are specified.
    class ServerDataModel : public DataModel
    {
    public:
        /// Clear all Tables and Indices in this DataModel.
        /// This doesn't destroy the DataItems, it only stops the Tables/Indices from holding pointers to them.
        ///
        void Clear();

        /// Returns a pointer to the DataItem that contains the given address, or the first address that is after that address.
        /// If the address is not at the first Location of a DataItem, this still returns that DataItem.
        /// In that case, the starting Address of the DataItem will be less than the given address.
        /// If no such DataItem exists in the table, returns nullptr.
        ///
        DataItem* Find( PrimaryTable table, DataItemAddress address );

        /// Starting from the given table and starting address, look ahead through the table until:
        /// * The requested count of addresses is satisfied
        /// * A disallowed gap is detected
        ///
        /// Returns the first item for the requested span, but only if no disallowed gap is present.
        /// Returns nullptr if a disallowed gap is present, as the requested span is not valid.
        /// The gaps this is able to detect are:
        /// * Any addresses that are past the end of the table
        /// * Leading gaps: the span begins with a gap
        /// * Trailing gaps: the span ends in a gap
        /// * Internal gaps: there are gaps between the fitted data items covered by the span.
        /// * The entire span being a gap: there are no fitted data items covered by the span.
        ///
        /// Depending on configuration it is possible to separately allow Leading+Trailing gaps, and/or Internal gaps.
        /// Allowing the entire span to be a gap is only possible by allowing all gaps.
        /// It is not possible to attempt to disallow a specific kind of gap while also allowing all gaps:
        /// this function will ASSERT in Debug and the first argument will override the latter two.
        ///
        /// Addresses that are past the end of the table are always disallowed.
        ///
        /// PENDING: If the starting address is within the boundaries of a multi-location DataItem, this will currently not be rejected.
        /// PENDING: If the span ends partway through a multi-location DataItem, this will currently not be rejected (the span only partially accesses the last DataItem, but there's no gap).
        ///
        DataItem* FindSpan( PrimaryTable table, DataItemAddress startingAddress, uint16_t requestedCount,
                            bool allowAllGaps, bool allowInternalGaps, bool allowLeadingAndTrailingGaps );

        /// Add a Data Item to the Model.
        /// Returns false and does not add the item if it is NotFitted.
        /// Invalid Data Items (e.g. representing a Register value on a Discrete table)
        /// must report themselves as NotFitted.
        ///
        bool AddDataItem( DataItem& dataItem );

        /// Once all Data Items are added, this builds an index of the Data Items for faster lookup.
        ///
        void BuildIndices();

    private:
        /// Get the starting point for a search using the sparse index for the table.
        /// Returns a DataItem* to begin searching from, which is obtained by "fast forwarding" through the index
        /// until it finds the last DataItem that is before the required address.
        /// Falls back to table.First() if no index is available.
        ///
        DataItem* FindStartingPoint( PrimaryTable table, DataItemAddress address );

        // A linear search through a Singly-Linked list is quite slow on an embedded target.
        // The Client doesn't need to do this too often, as it's usually just walking its List as it goes.
        // A Server needs to be able to randomly access any Data Item upon request.
        // This can take almost 200us on target to reach the 700th item, which is a bit unnerving when done on the MainTask.
        // Using a sparse, sorted index limits the worst-case "walk" of the linked list to a fixed amount,
        // based on the capacity of the Index and how many Items are in the table.
        // That new worst-case can be determined as `Ceil( count / ( capacity + 1 ) )`.
        // The reduction is `( count ) / ( Ceil( count / ( capacity + 1 ) ) )`.
        // For most tables (except those with very small counts) this approximates to `1 / ( capacity + 1 )`.
        // i.e. with an IndexCapacity of 10, the worst case is limited to walking ~9.1% of the total table.
        // For 1000 items, the worst case walk is reduced from 1000 to 91, at a cost of 180 bytes and ~4 comparisons to look up the index.
        static constexpr uint32_t IndexCapacity = 10;
        using Index = HamJet::RTE::Collections::FixedSizeVector<DataItem*, IndexCapacity>;
        HamJet::RTE::Collections::EnumMap<PrimaryTable, Index, TableCount> _indices = {};
    };
}
