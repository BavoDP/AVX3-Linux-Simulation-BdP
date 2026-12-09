/// Utilities for packing and unpack data items
///

#pragma once

#include "HJDataUtilities/BigEndianPacker.h"
#include "HJDataUtilities/BigEndianUnpacker.h"

#include "ModbusComms/DataItem.h"

namespace HamJet {
namespace Comms {
namespace Modbus
{
class DataItemUtilities
{
public:
    // Registers are Packed to create Write Requests and Read Responses.
    // Packing proceeds from the address of the first item, until the specified number of addresses have been packed.
    // The span of DataItems are automatically progressed through, with any gaps being filled with the GapFiller value.
    // If this is too permissive, it is the responsibility of the caller to detect and handle any gaps before packing.
    // The caller must ensure that the address of the first item matches the required starting address: these functions
    // cannot detect nor fill leading gaps.
    static void PackRegisters( HamJet::Data::Utilities::BigEndianPacker& packer, DataItem& firstItem, uint32_t count );

    static void PackDiscrete( HamJet::Data::Utilities::BigEndianPacker& packer, DataItem& firstItem, uint32_t count );

    // Registers are Unpacked to handle Write Requests and Read Responses.
    // Unpacking proceeds from the Address of the first item, until the specified number of addresses have been unpacked.
    // The span of DataItems are automatically progressed through, with any gaps having the unpacked value discarded.
    // If this is too permissive, it is the responsibility of the caller to detect and handle any gaps before unpacking.
    // The caller must ensure that the address of the first item matches the required starting address: these functions
    // cannot detect nor fill leading gaps.
    static void UnpackRegisters( HamJet::Data::Utilities::BigEndianUnpacker& unpacker, DataItem& firstItem, uint32_t count );

    static void UnpackDiscrete( HamJet::Data::Utilities::BigEndianUnpacker& unpacker, DataItem& firstItem, uint32_t count );
};

}
}
}

