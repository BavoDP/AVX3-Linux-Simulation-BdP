/// Remote Error Controller.
/// Owns a List Source for Remote Errors, and is bound to a VCU or CCU via
/// a link to a RemoteController.
///

// Includes
#include "AVX3SystemModel/Layout/RemoteErrorController.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    RemoteErrorController::RemoteErrorController() :
        _errorList( DiagnosticCode::ErrorList )
    { }


    void RemoteErrorController::Tick()
    {
        // Tick RemoteErrorController sources
        SourceEvents eventFlags;
        _errorList.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<RemoteErrorController>( RemoteErrorListUpdated, *this, eventFlags );
    }

    bool RemoteErrorController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit RemoteErrorController sources
        return visitor.Visit( _errorList );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void RemoteErrorController::UpdateRemoteErrorList( const RemoteErrorPage& message,
                                                       AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                           : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteErrorController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                ErrorListItem item;
                if ( message.TotalNumberOfErrorsPresent == 0 )
                {
                    // No errors - AT ALL! Wipe the source and update with error id 'None'.
                    // PENDING: This is not the final word on this - this is just enough to get Edison working more
                    // reliably while not triggering a shit-ton of retesting.
                    // See Tickets #8205( http://hamctl/trac/ticket/8205 ) and #8207( http://hamctl/trac/ticket/8207 )
                    psourceOwner->_errorList.Clear();
                    item.ID = (uint8_t)RemoteErrorID::None;
                    item.SubCode = 0;
                    psourceOwner->_errorList.Update( item, sourceNetwork, eventFlags );
                }
                else
                {
                    uint_fast8_t nerrors = Math::Min( (uint32_t)RemoteErrorPage::ErrorIDsCapacity, (uint32_t)(message.TotalNumberOfErrorsPresent - (message.ErrorPage * RemoteErrorPage::ErrorIDsCapacity)) );
                    for ( uint_fast8_t i = 0; i < nerrors; i++ )
                    {
                        item.ID = (uint8_t)message.ErrorIDs[i];
                        item.SubCode = message.ErrorSubCodes[i];
                        // PENDING:(WLF:) Errors don't seem to get 'Healed' - they just fade away...
                        //item.Healed = false;
                        psourceOwner->_errorList.Update( item, sourceNetwork, eventFlags );
                    }
                }
                // Notify users of changes, ONLY if this came from the Leader
                PullUpdatedTriggerIfRelevant<RemoteErrorController>( RemoteErrorListUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
