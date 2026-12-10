/// Manages all of the group functions in the system by providing common
/// hooks into acknowledges and state changes.
///
/// @file   GroupFunctionManager.h
/// @author MLH
/// @date   26/3/08
///

#pragma once

// Includes
#include "NMEA2000Comms/GroupFunction.h"
#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HamRTime/Collections/LinkedList.h"

// Defines
// Forward declaration of the tester class.
class TestRequestor;
// Types

namespace HamJet {
namespace Comms {
namespace NMEA2000
{
/// Manages all of the group functions in the system by providing common
/// hooks into acknowledges and state changes.
///
class GroupFunctionManager
{
public:
    /// Adds the given function to the manager, which may cause it to
    /// send.  Called by the group function automatically.
    ///
    static void Add(GroupFunction& function);

    /// Removes the given function from the manager, which may cause
    /// another to send.  Called by the group function automatically.
    ///
    static bool Remove(GroupFunction& function);

    /// Refresh the timeout for a running function when the requested PGN is
    /// progressing through connected mode transport.
    ///
    static void HandleConnectedModeActivity( uint32_t pgn,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             uint32_t networkPortReference );

private:
    /// Set to trace functions as they come and go
    static const bool _Trace = false;

    static bool MatchTarget( const GroupFunction& function, const GroupFunctionTarget& target );

    static HamJet::RTE::Collections::LinkedList<GroupFunction> _running;
    static HamJet::RTE::Collections::LinkedList<GroupFunction> _pending;

public:
    /// Handle acknowledgements and see if any function uses them.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAcknowledgementMessage)
    ///
    static void HandleAcknowledge( const HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& msg,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle acknowledgements and see if any function uses them.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::NMEA2000Protocol::PGNumber::PGNAcknowledgeGroupFunction)
    ///
    static void HandleAcknowledge( const HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& msg, HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    friend class ::TestRequestor;
};

}
}
}

// Global data

// Macros

// Functions
