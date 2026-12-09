/// A class for tracking persistent counters related to the Electrical System.
///
/// Currently the only implemented counter is the number of times the shore-charging plug has been locked,
/// but more could be added in the future if needed.
/// These are stored in non-volatile memory and are only ever incremented (apart from via explicit command).
/// The counters are written to non-volatile memory on change, and are broadcast every second when operational
/// and we have the Ethernet Mux. Sending at this rate is almost
/// certainly overkill, but it is simple and minimal change.
/// The counter values are also broadcast to peers over UDP via the EthernetMux mechanism. A node will synchronise
/// to values sent by one of its peers if they are higher (above a dead-band to avoid ratcheting up on race conditions),
/// regardless of Mux ownership.
///
/// PENDING - This is a "minimal viable" implementation.
///           There is currently no support for unit replacement: if an ESIU is replaced
///           the counters will be reset to zero (or whatever the replacement ESIU has in its non-volatile),
///           and if a ESIU is swapped to a different boat it will carry it's counter values with it.
///           The counters _can_ be set/reset via command, but this is currently a manual operation
///           that would need to be done with factory guidance.
///
#pragma once

#include <cstdint>

#include "ChargeControllerManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "NMEA2000Protocol/Protocol.h"

namespace AVX3
{
    class ElectricalSystemCounters
    {
    public:

        /// Handle new node record are loaded
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        static constexpr uint32_t TickPeriod = 1000;
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();


        /// Handle a command. This will overwrite ANY existing counter measurements!
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemCounters)
        ///
        static bool HandleElectricalSystemCountersCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemCountersParameterPairs& fields,
                                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// The current value of the Shore Charging Plug Lock counter -
        /// how many times the plug has been through a lock-unlock cycle.
        /// Will return not fitted if `inlet` is out of range, or no inlets are fitted.
        ///
        static HamJet::Types::HJTypes::ValidatedUInt16 ShoreChargingPlugLockCount( uint32_t inlet );

    private:
        /// Deleted as this is a static class
        ElectricalSystemCounters() = delete;
        ~ElectricalSystemCounters() = delete;

        static constexpr bool _Trace = false;

        enum class LockCycleState : uint8_t
        {
            Unlocked,
            Locked,
            LockedAndCounted,
        };
        static inline LockCycleState _lockState[ChargeControllerManager::MaximumInletsPerChargeController] = { LockCycleState::Unlocked };

        static inline HamJet::Protocols::AVX3Protocol::ElectricalSystemCounters _counters = {};

    };
}
