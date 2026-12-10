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
/// The implementation of this class is Node specific. This is the
/// implementation for the PCUPropulsionLine.
///

// Includes

#include "Synchronisation.h"
#include "PropulsionOutputController.h"
#include "FFSController.h"

using AVX3::Synchronisation;

// Defines

// Types

// External data

// Local data

bool Synchronisation::AllCriticalFunctionsAreSynchronised( HamJet::Types::AVX3Types::Group group )
{
    bool areSynchronisedWithPeer = false;
    if ( group == HamJet::Types::AVX3Types::Group::PropulsionLine )
    {
        // Check propulsion line related functions.
        areSynchronisedWithPeer = ( PropulsionOutputController::IsSynchronised() &&
                                    FFSController::IsSynchronised() );
    }

    return areSynchronisedWithPeer;
}