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

// Includes
#include "TimeServer.h"

#include "HamRTime/Math/Math.h"
#include "HJHAL/HAL.h"
#include "HJNetworkComms/NetworkService.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;

using HamJet::Protocols::ISO11783Protocol::Address;
using HamJet::Comms::Network::NetworkPortReference;


namespace AVX3
{

TimeSourceOrder TimeServer::_myOrder = TimeSourceOrder::None;

TimeSourceOrder TimeServer::_latchedSourceOrder = TimeSourceOrder::None;
Address TimeServer::_latchedSourceAddress = Address::AddressInvalid;
NetworkPortReference TimeServer::_latchedSourceNetwork = NoNetwork;

uint8_t TimeServer::_sendCounter;
uint8_t TimeServer::_sendCounterReloadValue;

// ExpiryTimers are created initially off (and therefore NOT expired)
Timing::ExpiryTimer TimeServer::_latchedSourceExpiry;

const Patterns::IFunctor<bool>* TimeServer::_pnodeIsOperational = nullptr;
NetworkPortReference TimeServer::_internalNetworkReference( NoNetwork );


void TimeServer::Init( const HamJet::RTE::Patterns::IFunctor<bool>& nodeIsOperational )
{
    _pnodeIsOperational = &nodeIsOperational;

    // Re-set the 'Send' counters
    _sendCounter = _sendCounterReloadValue = 0;
    // Undo any latches
    _latchedSourceOrder = TimeSourceOrder::None;
    _latchedSourceAddress = Address::AddressInvalid;
    _latchedSourceNetwork = NoNetwork;
    // Deliberately expire the Timer
    _latchedSourceExpiry.Start( 0 );
}

void TimeServer::SetOrder( TimeSourceOrder order )
{
    _myOrder = order;
}

void TimeServer::HandleAllInternalNetworksEstablished( NetworkPortReference networkReference )
{
    _internalNetworkReference = networkReference;
}

void TimeServer::HandleNewNodeRecordLoaded()
{
    // Be defensive - we MUST have initialised before now - this is just a Re-Init...
    _TRACE_ASSERT_( _pnodeIsOperational != nullptr );
    Init( *_pnodeIsOperational );
}


void TimeServer::Tick()
{
    if ( !NodeIsOperational() || ( _myOrder >= TimeSourceOrder::None ) )
    {
        // We're not ready to start doing ANYTHING yet - just stay quiet...
        return;
    }

    // Nobody's sitting on the Iron Throne...
    bool thereIsNoTimeLord = _latchedSourceExpiry.IsExpired();
    // I have a valid claim to the Throne...
    bool iCouldBeTimeLord = _myOrder < TimeSourceOrder::Lowest;
    // There's somebody on the Throne and I have a better claim...
    bool iShouldBeTimeLord = ( _latchedSourceOrder < TimeSourceOrder::Lowest) && (_myOrder < _latchedSourceOrder);

    if ( !HAL::TimeIsValid() )
    {
        if ( IAmSyncable() )
        {
            // I don't have a valid Time and I'm allowed to take it from a Local Source
            if ( _sendCounter == 0 )
            {
                // Use a back-off count before sending to allow a valid Time Server to come in first
                _sendCounter = _SendCounterTriggerPoint - _MaxBackoffTickCount;
                _sendCounterReloadValue = _sendCounter;
            }
            // Advance the count and see if we should send now...
            SendTime();
        }
        // Else, we don't have a valid time, and we're not allowed to sync to a Time Lord - don't do ANYTHING
    }
    else
    {
        // My RTC's Time is VALID!!!
        if ( IAmTimeLord() )
        {
            // Counters should already be all set-up - DON'T TOUCH THEM!!!
            // Just advance the count and see if we should send now...
            SendTime();
        }
        else if ( thereIsNoTimeLord && iCouldBeTimeLord )
        {
            // I have valid Time, there is no current Time Lord, and it could be ME...
            if ( _sendCounter == 0 )
            {
                // We've started up Valid (or we're Un-Sync-able and have become valid before anybody else) - start edging closer to the gold...
                // Lower-Orders are backed off more to allow higher-Orders to get in first and hopefully avoid a big arbitration mess
                uint_fast8_t backoffCounts = Math::Min( (uint_fast8_t)((uint_fast8_t)_myOrder / 5 + 1), _MaxBackoffTickCount );

                _sendCounter = _InitialFastSendPeriodStart - backoffCounts;
                _sendCounterReloadValue = _InitialFastSendPeriodEnd;
            }
            else if ( _sendCounter > _InitialFastSendPeriodEnd )
            {
                // We started up Invalid, but have become Valid before anyone else - Claim the Throne!!!
                _sendCounter = _InitialFastSendPeriodStart;
                _sendCounterReloadValue = _InitialFastSendPeriodEnd;
            }
            else
            {
                // Counters are all set-up - DON'T TOUCH THEM!!!
            }
            // Advance the count and see if we should send now...
            SendTime();
        }
        else if ( iShouldBeTimeLord )
        {
            // I'm valid, there already IS a Time Lord, but it SHOULD be ME - Claim the Throne!!!
            // This can happen if our Time suddenly becomes valid after a lower-Order Server has claimed the Throne...
            _sendCounter = _InitialFastSendPeriodStart;
            _sendCounterReloadValue = _InitialFastSendPeriodEnd;
            // Send NOW (RFN) to claim the Throne, then carry on through the count...
            SendTime( true );
        }
        else
        {
            // My time is Valid, but I'm a lower Order than the current Time Lord, or I'm too low to ever become Time Lord
            // Don't do ANYTHING, do NOT call SendTime(), but set the counters so we know where they are...
            _sendCounter = _SendCounterTriggerPoint;
            _sendCounterReloadValue = _InitialFastSendPeriodEnd;
        }
    }
}

void TimeServer::HandleSystemTime( const AVX3Protocol::SystemTime& message, Address sourceAddress, NetworkPortReference sourceNetwork )
{
    if ( !NodeIsOperational() || ( _myOrder >= TimeSourceOrder::None ) )
    {
        // We're not ready to start doing ANYTHING yet - ignore anything on the bus and just stay quiet...
        return;
    }

    bool myTimeIsValid = HAL::TimeIsValid();
    // Nobody's sitting on the Iron Throne...
    bool thereIsNoTimeLord = _latchedSourceExpiry.IsExpired();
    // The received Time is from a Server with a LOWER-Order than me...
    bool theyAreLowerThanMe = _myOrder < message.SourceOrder;
    // The received Time is from the current latched Time Lord
    bool theyAreTimeLord = (message.SourceOrder == _latchedSourceOrder) &&
                           (_latchedSourceAddress == sourceAddress) && (_latchedSourceNetwork == sourceNetwork);
    // The received Time is from a Server with a higher-Order than the current Time Lord (if any)...
    bool theyShouldBeTimeLord = (message.SourceOrder < _latchedSourceOrder) && (message.SourceOrder < TimeSourceOrder::Lowest);

    if ( IsInRange( message.Time ) && IsInRange( message.CentiSeconds ) && IAmSyncable() &&
        ( theyAreTimeLord || theyShouldBeTimeLord || !myTimeIsValid ) )
    {
        // A Valid time has arrived - AND I am a 'Sync-able' Time Source - AND it's from the Time Lord OR a higher-Order than the current Time Lord
        // OR my own Time is invalid...
        Trace::WriteLineIf( _TraceOn, "%s: SYNCING IT!!! (%u : %u.%u)", __FUNCTION__,
                                      message.SourceOrder.BaseValue(), message.Time.BaseValue(), message.CentiSeconds.BaseValue() );
        if ( HAL::SetTime( message.Time, message.CentiSeconds ) )
        {
            SystemTimeUpdated();
        }

        // See if the received Time is from a Server with a HIGHER-Order than me...
        if ( message.SourceOrder < _myOrder )
        {
            // This is now the Time Lord!!! Latch onto it...
            _latchedSourceOrder = message.SourceOrder;
            _latchedSourceAddress = sourceAddress;
            _latchedSourceNetwork = sourceNetwork;
            _latchedSourceExpiry.Start( TimeLordExpiry() );
            _sendCounter = _SendCounterTriggerPoint;
            _sendCounterReloadValue = _InitialFastSendPeriodEnd;
        }
        else
        {
            // They are LOWER or THE SAME as me - Become the Time Lord ourselves...
            // I'm NOW valid, there already IS a Time Lord, but it SHOULD be ME - Claim the Throne!!!
            // This can happen if our Time suddenly becomes valid after a lower-Order Server has claimed the Throne...
            // NOTE that this can also happen if there are multiple Sync-able Time Servers with the same Order and one starts as Invalid.
            // However from here on they shouldn't fight - they will just each go on thinking they are the Time Lord, and Time Clients will
            // latch to one or the other and stay there.
            _sendCounter = _InitialFastSendPeriodStart;
            _sendCounterReloadValue = _InitialFastSendPeriodEnd;
            // Send NOW (RFN) to claim the Throne, then carry on through the count...
            SendTime( true );
        }
    }
    else if ( ( !IsInRange( message.Time ) || !IsInRange( message.CentiSeconds ) || theyAreLowerThanMe ) &&
              ( IAmTimeLord() || thereIsNoTimeLord ) &&
              myTimeIsValid )
    {
        // Someone has sent something and they're a lower order than me OR they're invalid - AND I have a valid Time - AND I'm the Time Lord or
        // there isn't one...
        // Send them the Time and become the Time Lord ourselves - although that may be brief...
        SendTime( true );
    }
    else
    {
        // Else, someone has sent something, but we don't want to sync to it:
        // It is either invalid, or I'm not syncable, or they're neither the Time Lord nor a higher order than the current Time Lord, and my own time is valid.
        // But we also don't want to try and correct them:
        // They're the same or higher order than me and they're valid, or I don't have a valid Time, or someone else is the Time Lord and it's not my business.
        // We have nothing else to do here but ignore it.
    }
}


// Send a Time PG if we're supposed to or forced to.
// NOTE that the act of sending a valid Time also latches ourselves as the current Time Lord.
void TimeServer::SendTime( bool sendNow /*=false*/ )
{
    if ( !sendNow && (_sendCounter != 0) )
    {
        sendNow = ( (_InitialFastSendPeriodStart <= _sendCounter) && (_sendCounter < _InitialFastSendPeriodEnd) ) ||
                  ( _SendCounterTriggerPoint <= _sendCounter );
        _sendCounter++;
        if ( _SendCounterTriggerPoint < _sendCounter )
        {
            _sendCounter = _sendCounterReloadValue;
        }
    }
    if ( sendNow )
    {
        UnixTime timeNow = UnixTime::Error;
        CentiSeconds fineTimeNow = CentiSeconds::Error;
        // We trust that if this fails, it will leave our values as 'Error'
        bool timeValid = HAL::Time( timeNow, fineTimeNow );

        AVX3Protocol::SystemTime message( _myOrder, timeNow, fineTimeNow );

        (void)NetworkService::Send( &message, _internalNetworkReference );

        if ( timeValid )
        {
            Trace::WriteLineIf( _TraceOn, "%s: SENT IT!!! (%u : %u.%u)", __FUNCTION__,
                                                        _myOrder.BaseValue(), timeNow.BaseValue(), fineTimeNow.BaseValue() );
            // We've issued a Valid Time!!! Latch ourselves as the current Time Lord
            _latchedSourceOrder = _myOrder;
            _latchedSourceAddress = Address::AddressNull;
            _latchedSourceNetwork = LocalNetwork;
            _latchedSourceExpiry.Stop();
        }
        else
        {
            Trace::WriteLineIf( _TraceOn, "%s: SENT Invalid Time!", __FUNCTION__ );
        }
    }
}

bool TimeServer::NodeIsOperational()
{
    if ( _pnodeIsOperational == nullptr )
    {
        return false;
    }
    return (*_pnodeIsOperational)();
}


}
// namespace AVX3
