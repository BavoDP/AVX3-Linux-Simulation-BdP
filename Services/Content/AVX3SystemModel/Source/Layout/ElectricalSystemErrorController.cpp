/// Electrical System Error Controller.
/// Owns a List Source for Electrical System Errors, and is bound to an ESIU via
/// a link to a ElectricalSystemInterface.
///

// Includes
#include "AVX3SystemModel/Layout/ElectricalSystemErrorController.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

ElectricalSystemErrorController::ElectricalSystemErrorController() :
    _errorList( DiagnosticCode::ElectricalSystemErrorList )
{ }

void ElectricalSystemErrorController::Tick()
{
    // Tick ElectricalSystemErrorController sources
    SourceEvents eventFlags;
    _errorList.Tick( eventFlags );
    PullUpdatedTriggerIfRelevant<ElectricalSystemErrorController>( ElectricalSystemErrorListUpdated, *this, eventFlags );
}

bool ElectricalSystemErrorController::Host( IVisitor<IModelItem&>& visitor )
{
    // Visit ElectricalSystemErrorController sources
    return visitor.Visit( _errorList );
}

// Source Updaters - Update Sources by processing incoming messages

void ElectricalSystemErrorController::UpdateElectricalSystemErrorList( const ElectricalSystemErrorPage& message,
    AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
{
    // If psourceNode is nullptr, Caster::Cast() will simply return nullptr - so no need to check for it here
    auto* pnode = Caster::Cast<ElectricalSystemInterfaceUnit::ESIUControlInterfaceNode>( psourceNode );
    if ( pnode != nullptr && pnode->Unit().ElectricalSystemInterface() != nullptr )
    {
        ElectricalSystemErrorController* psourceOwner = pnode->Unit().ElectricalSystemInterface()->ElectricalSystemErrorController();
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            ExtendedErrorListItem item;
            if ( message.ErrorIDs[0] == ElectricalSystemErrorID::None )
            {
                // If we receive a page with the first Error ID set to None, we know that
                // there are no errors present, so update source with error id 'None'.
                item.ID = static_cast<decltype( item.ID )>( ElectricalSystemErrorID::None );
                item.SubCode = 0;
                psourceOwner->_errorList.Update( item, sourceNetwork, eventFlags );
            }
            else
            {
                for ( uint_fast8_t i = 0;
                      ( i < ElectricalSystemErrorPage::ErrorIDsCapacity ) &&
                      ( message.ErrorIDs[i] != ElectricalSystemErrorID::None );
                      i++ )

                {
                    static_assert( ElectricalSystemErrorIDWidth <= sizeof( item.ID )*8,
                                   "ElectricalSystemErrorID is too large for ExtendedErrorListItem" );
                    item.ID = static_cast<decltype( item.ID )>( message.ErrorIDs[i] );
                    item.SubCode = message.ErrorSubCodes[i];
                    // PENDING:(WLF:) Errors don't seem to get 'Healed' - they just fade away...
                    //item.Healed = false;
                    psourceOwner->_errorList.Update( item, sourceNetwork, eventFlags );
                }
            }
            // Notify users of changes, ONLY if this VCU is the leader
            PullUpdatedTriggerIfRelevant<ElectricalSystemErrorController>( ElectricalSystemErrorListUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }
}

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
