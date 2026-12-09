/// The Cumulative Registration Update Data (CRUD) that can be stored and retrieved.
/// Contains the cumulation of Unit Additions and Removals (Registration Update Data).
///
/// NOTE: The i'th element in the Removed Unit list does not necessarily correspond to
///       the i'th element in the Added Unit list.
///

#pragma once

#include <stdint.h>
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{
    // IMPORTANT: This structure is saved in non-volatile memory.
    //            Modifications to this can break backward compatibility!

    class CumulativeRegistrationUpdateData
    {
    public:
        /// Default constructor
        ///
        CumulativeRegistrationUpdateData();

        /// Load this up from a received CRUD message
        void Load( const HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData& message );

        /// Merge a new Unit Replacement into this CRUD
        bool Merge( HamJet::Types::HJTypes::GUID28 removedUnit, HamJet::Types::HJTypes::GUID28 addedUnit );

        static const uint32_t Capacity = 20;
        bool CapacityOverflowed() const { return _capacityOverflowed; }

        using UnitGUIDArray = HamJet::Types::HJTypes::GUID28[Capacity];

        /// Removed Units
        const UnitGUIDArray& RemovedUnits() const { return _removedUnits; }
        uint32_t RemovedUnitsCount() const { return _removedUnitsCount; }

        /// Added Units
        const UnitGUIDArray& AddedUnits() const { return _addedUnits; }
        uint32_t AddedUnitsCount() const { return _addedUnitsCount; }

        HamJet::Types::HJTypes::Discrete Availability() const
        {
            return ((_removedUnitsCount != 0) || (_addedUnitsCount != 0)) ? HamJet::Types::HJTypes::Discrete::On
                                                                          : HamJet::Types::HJTypes::Discrete::Off;
        }

    private:
        UnitGUIDArray _removedUnits;
        uint32_t _removedUnitsCount;

        UnitGUIDArray _addedUnits;
        uint32_t _addedUnitsCount;

        bool _capacityOverflowed;
    };

}
}
}
}
