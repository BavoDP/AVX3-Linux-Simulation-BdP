/// A class to check whether the classes in this Node are Synchronised with the Active Node.
/// Used so that a Leader doesn't go Standby before it is satisfied that the Active Leader is synchronised,
/// and therefore Members that are latched to this Node don't experience any step change.
///
/// Note that most Synchronisation is passive, it relies on both Leader Nodes doing the same thing with the same information.
/// The actual Synchronisation is left up to the individual classes that manage each aspect that must be Synchronised.
///
/// The implementation of this class is Node specific. This is the implementation for the CCUControl.
///

// Includes
#include "Synchronisation.h"
#include "Transfer.h"
#include "AutopilotController.h"
#include "PropulsionOutputController.h"
#include "ControlModeManager.h"
#include "VesselPowerDirector.h"
#include "RemoteDemandController.h"
#include "RemoteBackupController.h"

using AVX3::Synchronisation;

bool Synchronisation::AllCriticalFunctionsAreSynchronised( HamJet::Types::AVX3Types::Group group )
{
    // While we do attempt to Synchronise the Gearbox Demand when in Standby, we won't check for it.
    // This means that if a split system differs on the Gearbox Demand, healing it may cause the Gearbox state to change.

    bool areSynchronisedWithPeer = false;
    if ( group == HamJet::Types::AVX3Types::Group::PropulsionLine )
    {
        // Check propulsion line related functions.
        // PENDING: FiFi: check FFSController if JETfighter is available for AVXexpress.
        areSynchronisedWithPeer = PropulsionOutputController::IsSynchronised();
    }
    else if ( group == HamJet::Types::AVX3Types::Group::Vessel )
    {
        // Check vessel control related functions.
        areSynchronisedWithPeer = ( Transfer::IsSynchronised() &&
                                    AutopilotController::IsSynchronised() &&
                                    ControlModeManager::IsSynchronised() &&
                                    VesselPowerDirector::IsSynchronised() &&
                                    RemoteDemandController::IsSynchronised() &&
                                    RemoteBackupController::IsSynchronised() );
    }
    else
    {
        // Nothing to check. Default to false.
    }

    return areSynchronisedWithPeer;
}
