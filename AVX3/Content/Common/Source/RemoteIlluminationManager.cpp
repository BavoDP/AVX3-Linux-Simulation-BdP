/// A wrapper around the IlluminationManager that adds handlers for SystemModel updates.
/// Required as the Remote and Backup systems do things a little differently.
///

// Includes
#include "RemoteIlluminationManager.h"
#include "IlluminationManager.h"
#include "Node.h"
#include "Context.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


// Local data
// UINT8_MAX so that the call to RemoteController::AreaIlluminationLevel() will return nullptr if not Initialised
uint8_t RemoteIlluminationManager::_areaIndex = UINT8_MAX;


// Local Functions
void RemoteIlluminationManager::HandleNodeRecordLoaded()
{
    // ONLY use this to ENABLE Indication if we don't have a Node Record!
    // If we DO have one, we want to leave the "Found a Trusted Leader" Timer running...
    if ( !Node::NodeRecordExists() )
    {
        Indicator::EnableIndication( true );
    }
    // Read-and-store this to speed up the Handle...() function below.
    // If we don't have a Node Record this will get set to an out-of-bounds value.
    _areaIndex = Context::AreaIndex();
}


void RemoteIlluminationManager::HandleAreaIlluminationUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries).
    // Expiry of the Illumination Level is handled independently with a timeout in the IlluminationManager.
    if ( !eventFlags.LatchedSourceUpdated )
    {
        // SID-5-2284: Remain at current level
        return;
    }

    // We will ONLY get Updated if this came from our Leader - Leadership is ONLY dependent on TRUST - i.e. having the same System Key...
    // Do this BEFORE the Illumination Level so that it gets actioned immediately...
    // The 'fallback' value doesn't matter here - we've filtered out everything except Updates, and this is a boolean value so can
    // NEVER be out-of-range...
    Indicator::EnableIndication( remoteController.VesselIndicationIsEnabled().Value( true ) );

    // We only care about OUR Illumination source - if we are unbound this will ultimately return nullptr...
    Source<IlluminationLevel>* pilluminationSource = remoteController.AreaIlluminationLevel( _areaIndex );
    if ( const auto illuminationLevel = ( pilluminationSource != nullptr ) ? ( pilluminationSource->Latched() ) : std::nullopt;
         illuminationLevel.has_value() )
    {
        IlluminationManager::SetLevel( illuminationLevel.value() );
    }
    else
    {
        // SID-5-2284: Remain at current level
    }
}
