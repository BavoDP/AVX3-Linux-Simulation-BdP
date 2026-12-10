/// A class to check whether the classes in this Node are Synchronised with the
/// Active Node. Used so that a Leader doesn't go Standby before it is
/// satisfied that the Active Leader is synchronised, and therefore Members
/// that are latched to this Node don't experience any step change.
///
/// Note that most Synchronisation is passive, it relies on both Leader Nodes
/// doing the same thing with the same information. The actual Synchronisation
/// is left up to the individual classes that manage each aspect that must be
/// Synchronised.
///
/// The implementation of this class is Node specific. This is the common,
/// default implementation for Nodes that have no Peers and therefore are never
/// expected to use this class.
///

// Includes

#include "Synchronisation.h"
#include "HamRTime/Diagnostics/Debug.h"

using AVX3::Synchronisation;

// Defines

// Types

// External data

// Local data

bool Synchronisation::AllCriticalFunctionsAreSynchronised( HamJet::Types::AVX3Types::Group group )
{
    (void) group;

    // This is the default implementation for Nodes without Peers.
    // A Node without a Peer should never check for Synchronisation.
    // It should never go to Standby so always return false.
    _DEBUG_ASSERT_( false );
    return false;
}