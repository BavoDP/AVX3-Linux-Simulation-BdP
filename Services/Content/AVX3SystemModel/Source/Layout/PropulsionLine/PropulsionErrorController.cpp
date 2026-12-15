/// Propulsion-Line Error Controller.
/// Owns Sources for Error Controller interface; and is linked to a PropulsionLine -
/// which is bound to a PCU.
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionErrorController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Models::System;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    PropulsionErrorController::PropulsionErrorController() :
        _propulsionLineErrorList( DiagnosticCode::None ),
        _backupErrorList( DiagnosticCode::None )
    { }

    void PropulsionErrorController::Tick()
    {
        // Tick PropulsionErrorController sources
        {
            SourceEvents eventFlags;
            _propulsionLineErrorList.Tick( eventFlags );
            // NOTE: There was no 'Updated' call for this in the previous implementation...
            PullUpdatedTriggerIfRelevant<PropulsionErrorController>( PropulsionLineErrorListUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _backupErrorList.Tick( eventFlags );
            // NOTE: There was no 'Updated' call for this in the previous implementation...
            PullUpdatedTriggerIfRelevant<PropulsionErrorController>( BackupErrorListUpdated, *this, eventFlags );
        }
    }

    bool PropulsionErrorController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit PropulsionErrorController sources
        return (
            visitor.Visit( _propulsionLineErrorList ) &&
            visitor.Visit( _backupErrorList ));
    }


    // Source Updaters - Update Sources by processing incoming messages

    void PropulsionErrorController::UpdatePropulsionLineErrorList( const PropulsionLineErrorPage& message,
                                                                   AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionErrorController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                ErrorListItem item;
                if ( message.TotalNumberOfErrorsPresent == 0 )
                {
                    // No error, update source with error id zero.
                    item.ID = (uint8_t)PropulsionLineErrorID::None;
                    item.SubCode = 0;
                    psourceOwner->_propulsionLineErrorList.Update( item, sourceNetwork, eventFlags );
                }
                else
                {
                    uint_fast8_t nerrors = Math::Min( (uint32_t)PropulsionLineErrorPage::ErrorIDsCapacity, (uint32_t)(message.TotalNumberOfErrorsPresent - (message.ErrorPage * PropulsionLineErrorPage::ErrorIDsCapacity)) );
                    for ( uint_fast8_t i = 0; i < nerrors; i++ )
                    {
                        item.ID = (uint8_t)message.ErrorIDs[i];
                        item.SubCode = message.ErrorSubCodes[i];
                        // PENDING:(WLF:) Errors don't seem to get 'Healed' - they just fade away...
                        //item.Healed = false;
                        psourceOwner->_propulsionLineErrorList.Update( item, sourceNetwork, eventFlags );
                    }
                }
                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionErrorController>( PropulsionLineErrorListUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void PropulsionErrorController::UpdateBackupErrorList( const BackupErrorPage& message,
                                                           AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionErrorController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                ErrorListItem item;
                if ( message.TotalNumberOfErrorsPresent == 0 )
                {
                    // No error, update source with error id zero.
                    item.ID = (uint8_t)BackupErrorID::None;
                    item.SubCode = 0;
                    psourceOwner->_backupErrorList.Update( item, sourceNetwork, eventFlags );
                }
                else
                {
                    uint_fast8_t nerrors = Math::Min( (uint32_t)BackupErrorPage::ErrorIDsCapacity, (uint32_t)(message.TotalNumberOfErrorsPresent - (message.ErrorPage * PropulsionLineErrorPage::ErrorIDsCapacity)) );
                    for ( uint_fast8_t i = 0; i < nerrors; i++ )
                    {
                        item.ID = (uint8_t)message.ErrorIDs[i];
                        item.SubCode = message.ErrorSubCodes[i];
                        // PENDING:(WLF:) Errors don't seem to get 'Healed' - they just fade away...
                        //item.Healed = false;
                        psourceOwner->_backupErrorList.Update( item, sourceNetwork, eventFlags );
                    }
                }
                // Notify users of changes
                PullUpdatedTriggerIfRelevant<PropulsionErrorController>( BackupErrorListUpdated, *psourceOwner, eventFlags );
            }
        }
    }

}
