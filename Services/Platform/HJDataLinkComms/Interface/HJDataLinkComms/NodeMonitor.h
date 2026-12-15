///
/// NodeMonitor: A static class that manages all AddressRecorders
///

#pragma once

// Includes
#include "HamRTime/Compatibility.h"
#include "AddressRecorder.h"

// Defines
class TestNodeMonitor;

namespace HamJet {
namespace Comms {
namespace DataLink
{

    // Types
    /// Defines a static class to which network ports can add their AddressRecorders for management
    ///
    class NodeMonitor
    {
    public:
        /// Add a recorder to the NodeMonitor
        /// @param precorder        A pointer to the AddressRecorder to add
        ///
        static void AddRecorder(AddressRecorder* precorder);

        /// Add a record of an address seen on a port. This should be called by a network port any time it fetches.
        /// @param address           The ISO11783 address to add or update
        /// @param port              The port on which the address was seen
        /// @param receivedPortIndex The port index which received the active address
        ///
        static void Update(HamJet::Protocols::ISO11783Protocol::Address address, HamJet::Drivers::HWMap::CANPort port, uint_fast8_t receivedPortIndex );

        /// Flush the records of the AddressRecorder for a given port
        /// @param port         The port the AddressRecorder to flush is recording for
        ///
        static void Clear(HamJet::Drivers::HWMap::CANPort port);

        /// Advance the age counters of all records in all AddressRecorders.
        ///
        /// @attribute Handler(CommandTick, 500)
        static void Tick();

        /// Fills an array with the active addresses, up to size. If size is smaller than the number of active addresses
        /// only the lowest size addresses will be placed into the array.
        /// An address is active if it has been seen more recently than the _expiryThreshold number of ticks
        ///
        /// @param pinto                Pointer to an array to be filled with the active addresses
        /// @param size                 Size of the array
        /// @param port                 The port on which to update the active addresses
        /// @param receivedPortIndex    The port index which received the active addresses
        /// @return  The number of active addresses on the port. May be greater than size.
        ///
        static uint_fast8_t GetActiveAddresses( HamJet::Protocols::ISO11783Protocol::Address* pinto, uint_fast8_t size,
                                                HamJet::Drivers::HWMap::CANPort port,
                                                uint_fast8_t receivedPortIndex = 0 );

        /// Get whether there is a Recorder available for the given port.
        ///
        static bool RecorderIsAvailableForPort( HamJet::Drivers::HWMap::CANPort port );

    private:
        static const uint32_t _MaxNumPorts = 8;
        static const bool _Trace = false;
        static AddressRecorder* _precorders[_MaxNumPorts];

        friend class ::TestNodeMonitor;
    };

}
}
}
