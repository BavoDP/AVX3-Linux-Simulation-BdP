/// Time Server class.
///
/// Responsible for keeping this Nodes RTC valid and synchronised to any higher-Order Time Servers of the System, and/or for providing
/// the synchronising Time for other Time Servers if this is the highest-Order Server in the System.
/// The valid Time Server of the highest Order in a System will become the 'Active' Time Server (or "Time Lord" if you will).
/// Lower-Order Time Servers synchronise to the current Time Lord, and from then on act as a Time "Client".
/// If the Time Lord dies, a lower-Order Time Server will assume the role.
/// Time Servers of the Lowest Order cannot become the Time Lord.
/// Not all Time Servers will sync themselves to the Time Lord - only those that are regarded as 'Local' will sync themselves.
/// Other Time Servers are considered to be based on an 'External' Time Source (such as GPS, PC, etc) and expect their RTC to be set
/// by that ONLY. They will not attempt to synchronise to the Time Lord, but they will remain quiet if a higher-Order Time Lord is present.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkPort.h"


// Defines

// Types

namespace AVX3
{

class TimeServer
{
public:
    static void Init( const HamJet::RTE::Patterns::IFunctor<bool>& nodeIsOperational );

    static void SetOrder( HamJet::Types::HJTypes::TimeSourceOrder order );

    /// Only send on Internal Networks
    ///
    /// @attribute Handler(AllInternalNetworksEstablished, Function)
    ///
    static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Must be on same thread as 'HandleSystemTime()'
    ///
    /// @attribute Handler(MainTick, 1000)
    ///
    static void Tick();

    /// Must be on same thread as 'Tick()'
    ///
    /// @attribute Handler(MainPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemTime)
    ///
    static void HandleSystemTime( const HamJet::Protocols::AVX3Protocol::SystemTime& message,
                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Just used to trigger a Re-Init...
    ///
    /// @attribute Handler(NewNodeRecordLoaded, Function)
    ///
    static void HandleNewNodeRecordLoaded();

private:
    static const bool _TraceOn = false;

    // For 'Sync-able' Time Servers with an Invalid Time, this is the maximum time (in Ticks (s)) they will wait before sending a Time PGN (with an
    // Invalid Time payload) to deliberately trigger the Active Time Server to tell them the Time.
    static constexpr uint_fast8_t _MaxBackoffTickCount = 8;
    // For Time Servers that become the Time Lord, there is a period at start-up when they send their Time at a faster rate (every 1 s). They then
    // relax to sending at a slower rate (every 60 s).
    // There is also a back-off delay before the Fast-Rate period that we use to allow the higher-Order Servers to get in first.
    // So to visualise, think of an up-counter as illustrated below - '.' are "non-sending" Tick's, '#' are "sending" Ticks:
    //
    //                                                                                                Trigger-Point
    //                                                                                                       |
    //  ...< Empty Ticks >...##########< 60 Fast-Rate Ticks >##########..........< 59 Empty Ticks >..........#
    //                                                                 ^                                     |
    //                                                                 |_____________________________________|
    //                                                                   <-- Reset back to end of Fast-Rate
    //
    // Where the Server starts in the initial 'Empty' portion depends on their Order - the higher the Order, the closer to the Fast-Rate portion
    // they start.
    static constexpr uint_fast8_t _InitialFastSendPeriodStart = _MaxBackoffTickCount + 1;
    static constexpr uint_fast8_t _InitialFastSendPeriodEnd = _InitialFastSendPeriodStart + 60;
    static constexpr uint_fast8_t _SendCounterTriggerPoint = _InitialFastSendPeriodEnd + 59;

    // Private constructor as this is a static class
    TimeServer() = delete;
    ~TimeServer() = default;

    // Send a Time PG if we're supposed to or forced to.
    // NOTE that the act of sending a valid Time also latches ourselves as the current Time Lord.
    //
    static void SendTime( bool sendNow =false );

    static bool NodeIsOperational();

    static uint32_t TimeLordExpiry()
    {
        // Expire after 3 missed 1-minute messages, plus a bit so the highest-Order Time Servers try to assume the Throne first
        // Time for Expiry Timers is in ms
        return ((3 * 60) + (uint32_t)_myOrder) * 1000;
    }

    // This indicates that we believe we're currently large and in-charge...
    static bool IAmTimeLord()
    {
        return ( _latchedSourceOrder == _myOrder ) &&
               ( _latchedSourceAddress == HamJet::Protocols::ISO11783Protocol::Address::AddressNull ) &&
               ( _latchedSourceNetwork == HamJet::Comms::Network::LocalNetwork );
    }

    // This indicates if we should accept a Local Time Source from our System Network...
    static bool IAmSyncable()
    {
        return ( HamJet::Types::HJTypes::TimeSourceOrder::HighestLocal <= _myOrder );
    }

    /// Notify the change of system time
    ///
    /// @attribute Trigger(SystemTimeUpdated, Function)
    ///
    static void SystemTimeUpdated();

    static HamJet::Types::HJTypes::TimeSourceOrder _myOrder;
    static HamJet::Types::HJTypes::TimeSourceOrder _latchedSourceOrder;
    static HamJet::Protocols::ISO11783Protocol::Address _latchedSourceAddress;
    static HamJet::Comms::Network::NetworkPortReference _latchedSourceNetwork;

    static uint8_t _sendCounter;
    static uint8_t _sendCounterReloadValue;

    static HamJet::RTE::Timing::ExpiryTimer _latchedSourceExpiry;

    static const HamJet::RTE::Patterns::IFunctor<bool>* _pnodeIsOperational;
    static HamJet::Comms::Network::NetworkPortReference _internalNetworkReference;

};

}
// namespace AVX3


// Global data

// Macros

// Functions
