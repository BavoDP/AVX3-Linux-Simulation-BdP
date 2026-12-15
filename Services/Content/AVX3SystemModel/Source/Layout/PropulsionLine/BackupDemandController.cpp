/// BackupDemandController.
/// Owns Sources for Backup Demand Control; and is linked to a PropulsionLine -which is
/// bound to a PCU.
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/BackupDemandController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::Models::System;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    BackupDemandController::BackupDemandController() :
        _backupPropulsionDemandGroupData( SystemConstraints::SlowRateExpiryTime ),
        _backupSteeringIncDecDemand( DiagnosticCode::BackupSteeringIncDecDemand, _backupPropulsionDemandGroupData ),
        _backupReverseIncDecDemand( DiagnosticCode::BackupReverseIncDecDemand, _backupPropulsionDemandGroupData ),
        _backupThrottleIncDecDemand( DiagnosticCode::BackupThrottleIncDecDemand, _backupPropulsionDemandGroupData ),
        _backupThrottleIncrementDemand( DiagnosticCode::BackupThrottleIncrementDemand, _backupPropulsionDemandGroupData ),
        _backupThrottleDecrementDemand( DiagnosticCode::BackupThrottleDecrementDemand, _backupPropulsionDemandGroupData ),
        _backupGearboxDemand( DiagnosticCode::BackupGearboxDemand, _backupPropulsionDemandGroupData ),
        _requestingBackup( DiagnosticCode::RequestingBackup, _backupPropulsionDemandGroupData )
    {
    }

    void BackupDemandController::Tick()
    {
        // Tick BackupDemandController sources
        SourceEvents eventFlags;
        _backupSteeringIncDecDemand.Tick( eventFlags );
        _backupReverseIncDecDemand.Tick( eventFlags );
        _backupThrottleIncDecDemand.Tick( eventFlags );
        _backupThrottleIncrementDemand.Tick( eventFlags );
        _backupThrottleDecrementDemand.Tick( eventFlags );
        _backupGearboxDemand.Tick( eventFlags );
        _requestingBackup.Tick( eventFlags );
        // NOTE: There was no 'Updated' call for these in the previous implementation...
        PullUpdatedTriggerIfRelevant<BackupDemandController>( BackupPropulsionDemandUpdated, *this, eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _backupPropulsionDemandGroupData.Tick();
    }

    bool BackupDemandController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit BackupDemandController sources
        return ( visitor.Visit( _backupSteeringIncDecDemand ) &&
                 visitor.Visit( _backupReverseIncDecDemand ) &&
                 visitor.Visit( _backupThrottleIncDecDemand ) &&
                 visitor.Visit( _backupThrottleIncrementDemand ) &&
                 visitor.Visit( _backupThrottleDecrementDemand ) &&
                 visitor.Visit( _backupGearboxDemand ) &&
                 visitor.Visit( _requestingBackup ) );
    }

    void BackupDemandController::SetIsInControl( bool inControl )
    {
        _backupPropulsionDemandGroupData.SetTimeout( inControl ? SystemConstraints::FastRateExpiryTime
                                                               : SystemConstraints::SlowRateExpiryTime );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void BackupDemandController::UpdateBackupPropulsionDemand( const BackupPropulsionDemand& message,
                                                               AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        // No Leaders for Backup - process ALL Updates...
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->BackupDemandController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                psourceOwner->_backupSteeringIncDecDemand.Update( message.SteeringIncDec, sourceNetwork, eventFlags );
                psourceOwner->_backupReverseIncDecDemand.Update( message.ReverseIncDec, sourceNetwork, eventFlags );
                psourceOwner->_backupThrottleIncDecDemand.Update( message.ThrottleIncDec, sourceNetwork, eventFlags );
                psourceOwner->_backupThrottleIncrementDemand.Update( message.ThrottleIncrement, sourceNetwork, eventFlags );
                psourceOwner->_backupThrottleDecrementDemand.Update( message.ThrottleDecrement, sourceNetwork, eventFlags );
                psourceOwner->_backupGearboxDemand.Update( message.Gearbox, sourceNetwork, eventFlags );
                psourceOwner->_requestingBackup.Update( message.RequestingBackup, sourceNetwork, eventFlags );

                // Notify users of potential changes
                PullUpdatedTriggerIfRelevant<BackupDemandController>( BackupPropulsionDemandUpdated, *psourceOwner, eventFlags );
            }
        }
    }

}
