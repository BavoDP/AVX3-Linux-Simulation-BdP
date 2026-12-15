/// Manages all of the group functions in the system by providing common
/// hooks into acknowledges and state changes.
///
/// @file   GroupFunctionManager.cpp
/// @date   11/04/16
///

// Think carefully about the ordering in a looped back request when
// modifying this class.  A loopback may cause a transmission to
// immediately succeed which may change the state of an instance.

// Includes
#include "NMEA2000Comms/GroupFunctionManager.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
// Defines

// Types

// External data

// Local data
HamJet::RTE::Collections::LinkedList<GroupFunction> GroupFunctionManager::_running;
HamJet::RTE::Collections::LinkedList<GroupFunction> GroupFunctionManager::_pending;

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

/// Matches a function with the same address
bool GroupFunctionManager::MatchTarget(const GroupFunction& function, const GroupFunctionTarget& target)
{
    return ( (  function._address == target.Address ) &&
                function._networkPortReference == target.NetworkPortReference );
}

void GroupFunctionManager::Add(GroupFunction& function)
{
    // This check may be slow. We could use a flag or some other
    // means to track if it is already in the list, but the list
    // should normally be empty so this should be quick.
    GroupFunctionTarget target;
    target.Address = function._address;
    target.NetworkPortReference = function._networkPortReference;

    if ( _running.Contains( function ) )
    {
        // Already added
        Trace::WriteLineIf(_Trace, "%s: %p is already in running", __FUNCTION__, &function);
    }
    else if ( _pending.Contains( function ) )
    {
        // Already added
        Trace::WriteLineIf(_Trace, "%s: %p is already in pending", __FUNCTION__, &function);
    }
    else if ( _running.Find<GroupFunctionTarget>(&MatchTarget, target) == nullptr )
    {
        // Nothing else is working against that address.  Run.
        Trace::WriteLineIf(_Trace, "%s: Nothing at address %d on network port %u, starting %p",
                                  __FUNCTION__, target.Address, target.NetworkPortReference, &function);

        _running.AddLast(function);
        function.Begin();
    }
    else
    {
        // Defer to later
        Trace::WriteLineIf(_Trace, "%s: Added %p to pending", __FUNCTION__, &function);

        _pending.AddLast(function);
    }
}

bool GroupFunctionManager::Remove(GroupFunction& function)
{
    if ( _running.Remove( function ) )
    {
        Trace::WriteLineIf(_Trace, "%s: Removed the running %p", __FUNCTION__, &function);

        // Was running.  See if anything is pending and start that
        GroupFunctionTarget target;
        target.Address = function._address;
        target.NetworkPortReference = function._networkPortReference;
        GroupFunction* pfunction = _pending.Find<GroupFunctionTarget>( &MatchTarget, target );

        if (pfunction != nullptr)
        {
            Trace::WriteLineIf(_Trace, "%s: Starting pending %p", __FUNCTION__, pfunction);

            // Must remove as we know it's there
            (void)_pending.Remove(*pfunction);

            _running.AddLast(*pfunction);
            pfunction->Begin();
        }
        else
        {
            Trace::WriteLineIf(_Trace, "%s: Nothing else pending for address %d on network port %u",
                                __FUNCTION__, target.Address, target.NetworkPortReference);
        }

        return true;
    }
    else if ( _pending.Remove( function ) )
    {
        Trace::WriteLineIf(_Trace, "%s: Removed the pending %p", __FUNCTION__, &function);

        return true;
    }
    else
    {
        Trace::WriteLineIf(_Trace, "%s: %p is already removed", __FUNCTION__, &function);

        return false;
    }
}

void GroupFunctionManager::HandleConnectedModeActivity( uint32_t pgn,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                        uint32_t networkPortReference )
{
    Trace::WriteLineIf( _Trace, "%s:sourceAddress=%d, networkPortReference=%u, pgn=%u",
                        __FUNCTION__, sourceAddress, networkPortReference, pgn );

    for ( GroupFunction* pwalk = _running.First(); pwalk != nullptr; pwalk = _running.Next( *pwalk ) )
    {
        if ( sourceAddress == pwalk->_address &&
             networkPortReference == pwalk->_networkPortReference &&
             pgn == pwalk->_pgn )
        {
            Trace::WriteLineIf( _Trace, "%s: Refreshing timeout for %p", __FUNCTION__, pwalk );
            pwalk->RefreshTimeout();
            break;
        }
    }
}

void GroupFunctionManager::HandleAcknowledge( const HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& msg,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    Trace::WriteLineIf( _Trace, "%s:sourceAddress=%d, RequestedPGN=%u, ControlByte=%d",
                        __FUNCTION__, sourceAddress, msg.RequestedPGN, msg.ControlByte );

    for ( GroupFunction* pwalk = _running.First(); pwalk != nullptr; pwalk = _running.Next( *pwalk ) )
    {
        if ( sourceAddress == pwalk->_address && msg.RequestedPGN == pwalk->_pgn )
        {
            // A match.  Remove then handle the ack
            Trace::WriteLineIf( _Trace, "%s: Got the ack for %p", __FUNCTION__, pwalk );
            pwalk->HandleAcknowledge( msg );

            // The function may have been added back into the list
            break;
        }
    }
}

void GroupFunctionManager::HandleAcknowledge(const HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& msg,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress)
{
    Trace::WriteLineIf( _Trace, "%s:sourceAddress=%d, CommandedPGN=%u, PGNErrorCode=%d",
                        __FUNCTION__, sourceAddress, msg.CommandedPGN, msg.PGNErrorCode );

    if ( msg.AcknowledgmentGroupFunctionCode != HamJet::Types::NMEA2000Types::GroupFunction::AcknowledgeMessage )
    {
        // The message has the PGN of the AcknowledgeGroupFunction but is not actually an Acknowledgement, ignore it.
    }
    else
    {
        for ( GroupFunction* pwalk = _running.First(); pwalk != nullptr; pwalk = _running.Next( *pwalk ) )
        {
            if ( sourceAddress == pwalk->_address && msg.CommandedPGN == pwalk->_pgn )
            {
                // A match.  Remove then handle the ack
                Trace::WriteLineIf( _Trace, "%s: Got the ack for %p", __FUNCTION__, pwalk );
                pwalk->HandleAcknowledge( msg );

                // The function may have been added back into the list
                break;
            }
        }
    }
}
