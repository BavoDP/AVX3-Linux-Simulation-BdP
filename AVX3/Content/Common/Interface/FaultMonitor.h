/// Monitors all the faults within a node.
///

#pragma once

// Includes
#include <stdint.h>

#include "RateLimitedSender.h"
#include "HJDataUtilities/Enum.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Collections/Flags.h"
#include "AVX3Types/Types.h"

#include "HJNetworkComms/NetworkService.h"


// Defines & Macros

// Types

namespace AVX3
{
class FaultMonitor
{
public:
    using GenericFaultFlags = HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID>;

    static void Init( bool trackMuxSwitchingFaults =false );

    /// @attribute Handler(AllInternalNetworksEstablished, Function)
    ///
    static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Poll(bool criticalOnly = false);

    /// @return True if a critical fault has been detected and is still active, False otherwise.
    ///
    static bool HaveCriticalFault() { return !_criticalFaults.IsEmpty(); }

    /// Indicates, to any handlers, that a critical fault has been detected.
    ///
    /// @attribute Trigger(CriticalFault, Function)
    ///
    static void CriticalFault();

    /// Indicates, to any handlers, that all previously detected critical faults have been healed.
    ///
    /// @attribute Trigger(CriticalFaultsHealed, Function)
    ///
    static void CriticalFaultsHealed();

    /// @return True if a non-critical fault has been detected and is still active, False otherwise.
    ///
    static bool HaveNonCriticalFault() { return !_nonCriticalFaults.IsEmpty(); }

    /// Indicates, to any handlers, that a non-critical fault has been detected.
    ///
    /// @attribute Trigger(NonCriticalFault, Function)
    ///
    static void NonCriticalFault();

    /// Indicates, to any handlers, that all previously detected non-critical faults have been healed.
    ///
    /// @attribute Trigger(NonCriticalFaultsHealed, Function)
    ///
    static void NonCriticalFaultsHealed();

    /// Returns true if we previously had a leader and have lost communication with it,
    /// false otherwise.
    ///
    static bool LeaderIsMissing() { return _leaderMissing; }

    /// @attribute Handler(LeaderFound, Function)
    ///
    static void HandleLeaderFound();

    /// @attribute Handler(LeaderMissing, Function)
    ///
    static void HandleLeaderMissing();

    // The StandardFaultCount is the number of Faults that can fit in uint64_t (1 bit per fault).
    //  A unit (AVX3Types::xxxxFaultFlagID::Number) that exceeds this count adds the fault in extended fault.
    static constexpr uint8_t StandardFaultCount = sizeof(uint64_t) * 8;

    // 1 bit per fault:
    static constexpr auto MaximumFaultCount = HamJet::Data::Utilities::Enum::Value( HamJet::Types::AVX3Types::GenericFaultFlagID::Count );

    static GenericFaultFlags Faults()
    {
        GenericFaultFlags combinedFaults( _criticalFaults );
        combinedFaults.Add( _nonCriticalFaults );

        return combinedFaults;
    }

    /// Returns the TOTAL number of Faults currently active
    ///
    static uint_fast8_t FaultCount()
    {
        return _criticalFaults.Count() + _nonCriticalFaults.Count();
    }

    /// Returns the number of Faults that would cause a Mux to switch that are currently active.
    /// Returns Zero if not supported.
    ///
    static uint_fast8_t MuxSwitchingFaultCount()
    {
        return _pmuxSwitchingFaults == nullptr ? 0u : _pmuxSwitchingFaults->Count();
    }


    static ErrorNo Status;

private:
    /// Private / Deleted constructor as this is a static class
    FaultMonitor() = delete;

    /// Implemented per-Node-App.
    static bool FaultIsCritical( uint_fast8_t flag );
    /// Implemented per-Node-App.
    static bool CheckFault( uint_fast8_t flag );

    static bool CheckCriticalFault( uint_fast8_t flag )
    {
        return FaultIsCritical( flag ) && CheckFault( flag );
    }

    static bool CheckNonCriticalFault( uint_fast8_t flag )
    {
        return !FaultIsCritical( flag ) && CheckFault( flag );
    }

    static void SetMuxSwitchingFault( uint8_t flag, bool faultIsActive );

    static void Send( bool changed =false );

    static GenericFaultFlags _criticalFaults;
    static GenericFaultFlags _nonCriticalFaults;
    static GenericFaultFlags* _pmuxSwitchingFaults;

    static RateLimitedSender _faultSender;
    static RateLimitedSender _extendedFaultSender;
    static HamJet::Comms::Network::NetworkPortReference _networkReference;
    static const uint8_t _TotalNumberOfFaults;

    static bool _leaderMissing;
};

}
