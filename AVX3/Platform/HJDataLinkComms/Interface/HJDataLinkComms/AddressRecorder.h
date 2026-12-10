///
/// An Address recorder
///
/// Tracks the age of an Address since its last Update
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Collections/BitArray.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJHAL/HAL.h"

// Defines
class TestNodeMonitor;

namespace HamJet {
namespace Comms {
namespace DataLink
{

// Types

class AddressRecorder
{
public:

    /// Create a new AddressRecorder
    ///
    /// @param  portNumber              The number of the port on which this AddressRecorder will be tracking addresses.
    AddressRecorder( HamJet::Drivers::HWMap::CANPort portNumber );

    /// Update an address to record
    /// @param address                  The ISO11783 address for the recorder to update.
    /// @param receivedPortIndex        The port index which received the active address
    /// @return true if the address was added, false if the address was only updated or if the address couldn't be added
    ///
    bool Update( HamJet::Protocols::ISO11783Protocol::Address address, uint_fast8_t receivedPortIndex );

    /// Remove the specified address
    /// @param address                  The ISO11783 address for the recorder to remove.
    /// @param receivedPortIndex        The port index which received the active address
    ///
    void Remove( HamJet::Protocols::ISO11783Protocol::Address address, uint_fast8_t receivedPortIndex );

    /// Fills an array with the active addresses, up to size. If size is smaller than the number of active addresses
    /// only the lowest size addresses will be placed into the array.
    /// An address is active if it has been seen more recently than the _ExpiryThreshold number of ticks
    ///
    /// @param pinto                Pointer to an array to be filled with the active addresses
    /// @param size                 Size of the array
    /// @param receivedPortIndex    The port index which received the active addresses
    /// @return  The number of active addresses on the port. May be greater than size.
    ///
    uint_fast8_t GetActiveAddresses( HamJet::Protocols::ISO11783Protocol::Address* pinto, uint_fast8_t size, uint_fast8_t receivedPortIndex );

    /// Reset to a blank state.
    ///
    void Clear();

    /// Advance the age counters of all recorded addresses and prune addresses older than _ExpiryThreshold.
    ///
    void Tick();

    /// @return The port number of this AddressRecorder .
    ///
    uint32_t PortNumber(){ return (uint32_t)_port; }

private:

    static const uint8_t _ExpiryThreshold = 10;
    static constexpr uint8_t _MaxNumRecords = HamJet::Protocols::ISO11783Protocol::AddressLast + 1;

    // Track address age from Port Index 0 and 1 individually.
    // PENDING: is there a better way of doing this? This is only required for CCU. Review#3890
    uint8_t _addressesAge0[_MaxNumRecords];
    uint8_t _addressesAge1[_MaxNumRecords];
    HamJet::Drivers::HWMap::CANPort _port;

    friend class ::TestNodeMonitor;
};

}
}
}
