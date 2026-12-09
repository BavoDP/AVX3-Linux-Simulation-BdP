/// A class to check whether the classes in this Node are Synchronised with the Active Node.
/// Used so that a Leader doesn't go Standby before it is satisfied that the Active Leader is synchronised,
/// and therefore Members that are latched to this Node don't experience any step change.
///
/// Note that most Synchronisation is passive, it relies on both Leader Nodes doing the same thing with the same information.
/// The actual Synchronisation is left up to the individual classes that manage each aspect that must be Synchronised.
///
/// The implementation of this class is Node specific. This is the implementation for the VCUControl.
///
///

// Includes

#include "Synchronisation.h"
#include "Transfer.h"
#include "AutopilotController.h"
#include "ControlModeManager.h"
#include "VesselPowerDirector.h"
#include "RemoteDemandController.h"
#include "FiFiDemandController.h"

using AVX3::Synchronisation;

// Defines

// Types

// External data

// Local data

bool Synchronisation::AllCriticalFunctionsAreSynchronised( HamJet::Types::AVX3Types::Group group )
{
    bool areSynchronisedWithPeer = false;
    if ( group == HamJet::Types::AVX3Types::Group::Vessel )
    {
        // Check vessel control related functions.
        areSynchronisedWithPeer = ( Transfer::IsSynchronised() &&
                                    AutopilotController::IsSynchronised() &&
                                    RemoteDemandController::IsSynchronised() &&
                                    ControlModeManager::IsSynchronised() &&
                                    VesselPowerDirector::IsSynchronised() &&
                                    FiFiDemandController::IsSynchronised() );
    }

    return areSynchronisedWithPeer;
}