/// A static class to manage Support Operations that can be performed by this SDU.
/// Controlled by the SDUDisplay's SupportOperationsController.
///

// Includes
#include "SupportOperationsManager.h"
#include "VesselControllerReplacementMonitor.h"
#include "MembershipManager.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::RTE::Timing;


// Class Implementation
NetworkPortReference SupportOperationsManager::_supportNetworkReference( NoNetwork );
NetworkPortReference SupportOperationsManager::_system0NetworkReference( NoNetwork );
NetworkPortReference SupportOperationsManager::_system1NetworkReference( NoNetwork );
SupportOperationsSync SupportOperationsManager::_lastCommandSync;
SupportOperationsManager::SupportOperationBuilder SupportOperationsManager::_supportOperation;
ExpiryTimer SupportOperationsManager::_displayNodeExpiryTimer;

void SupportOperationsManager::HandleSupportNetworkEstablished( NetworkPortReference networkReference )
{
    _supportNetworkReference = networkReference;
}

void SupportOperationsManager::HandleSystemNetwork0Established( NetworkPortReference networkReference )
{
    _system0NetworkReference = networkReference;
}

void SupportOperationsManager::HandleSystemNetwork1Established( NetworkPortReference networkReference )
{
    _system1NetworkReference = networkReference;
}

void SupportOperationsManager::Tick()
{
    if ( _displayNodeExpiryTimer.IsExpired() )
    {
        // Abort whatever we were doing
        _supportOperation.Destroy();
        EnableSupportOperations( false );
        // Don't send anything, wait for it to send something to us
        // Note the Controller will also time out once it sees nothing from us...
        return;
    }

    PercentageShort progress = PercentageShort::NotFitted;
    if ( _supportOperation.Exists() )
    {
        if ( _lastCommandSync.Operation == AVX3Types::SupportOperation::ReportFailure )
        {
            progress = _supportOperation.Get().ReportFailure();
        }
        else
        {
            progress = _supportOperation.Get().Poll();
        }
    }

    SupportOperationsSync feedbackSync( _lastCommandSync.Operation, progress,
                                        _lastCommandSync.BoundUnitGUID, _lastCommandSync.ReplacementUnitGUID,
                                        _lastCommandSync.ProgrammingNodeGUID,
                                        VesselControllerReplacementMonitor::UnitReplacementDataIsOK(),
                                        0 );

    if ( _supportNetworkReference != NoNetwork )
    {
        NetworkService::Send( &feedbackSync, _supportNetworkReference );
    }
}

void SupportOperationsManager::HandleSupportOperationsSyncMessage( const SupportOperationsSync& message,
                                                                   NetworkPortReference sourceNetwork,
                                                                   Address sourceAddress )
{
    // Filter out anything that didn't come via the Support Network
    _DEBUG_ASSERT_( ( sourceNetwork & _supportNetworkReference ) != 0 );
    if ( ( sourceNetwork & _supportNetworkReference ) != 0 )
    {
        if ( ( _lastCommandSync.Operation != message.Operation ) ||
             ( _lastCommandSync.BoundUnitGUID != message.BoundUnitGUID ) ||
             ( _lastCommandSync.ReplacementUnitGUID != message.ReplacementUnitGUID ) ||
             ( _lastCommandSync.ProgrammingNodeGUID != message.ProgrammingNodeGUID ) )
        {
            ManualMembership* pmembership = MembershipManager::GetManualMembership();
            _lastCommandSync = message;
            switch ( _lastCommandSync.Operation )
            {
            case AVX3Types::SupportOperation::OverrideSystem:
                _supportOperation.Emplace<OverrideSystem>( pmembership );
                break;
            case AVX3Types::SupportOperation::StopSystem:
                _supportOperation.Emplace<StopSystem>( pmembership );
                break;
            case AVX3Types::SupportOperation::ReformatNVFileSystem:
                _supportOperation.Emplace<ReformatNVFileSystem>( pmembership, message );
                break;
            case AVX3Types::SupportOperation::WaitForSystemCredentialSynchronisation:
                _supportOperation.Emplace<WaitForSystemCredentialSynchronisation>( pmembership, message );
                break;
            case AVX3Types::SupportOperation::ReplaceUnit:
                _supportOperation.Emplace<ReplaceUnit>( pmembership, message );
                break;
            case AVX3Types::SupportOperation::CheckAndCorrectVesselIdentifier:
                _supportOperation.Emplace<CheckAndCorrectVesselIdentifier>( pmembership, message );
                break;
            case AVX3Types::SupportOperation::ScanProgramImages:
                _supportOperation.Emplace<ScanProgramImages>();
                break;
            case AVX3Types::SupportOperation::DoResetOnNetwork0:
                _supportOperation.Emplace<DoReset>( _system0NetworkReference, NodeNumber::Invalid );
                break;
            case AVX3Types::SupportOperation::DoResetOnNetwork1:
                _supportOperation.Emplace<DoReset>( _system1NetworkReference, NodeNumber::Invalid );
                break;
            case AVX3Types::SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode:
                _supportOperation.Emplace<DoReset>( _system0NetworkReference, NodeNumber( 1 ) );
                break;
            case AVX3Types::SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode:
                _supportOperation.Emplace<DoReset>( _system1NetworkReference, NodeNumber( 0 ) );
                break;
            case AVX3Types::SupportOperation::IdentifyAndProgramNodeOnNetwork0:
                _supportOperation.Emplace<IdentifyAndProgramNode>( message, _system0NetworkReference );
                break;
            case AVX3Types::SupportOperation::IdentifyAndProgramNodeOnNetwork1:
                _supportOperation.Emplace<IdentifyAndProgramNode>( message, _system1NetworkReference );
                break;
            case AVX3Types::SupportOperation::WaitForNetworkExitBoot:
                _supportOperation.Emplace<WaitForNetworkExitBoot>();
                break;
            case AVX3Types::SupportOperation::RetrieveNodeRecordsAndMemberMap:
                _supportOperation.Emplace<RetrieveNodeRecordsAndMemberMap>( pmembership );
                break;
            case AVX3Types::SupportOperation::RetrieveVesselIdentifier:
                _supportOperation.Emplace<RetrieveVesselIdentifier>( pmembership );
                break;
            case AVX3Types::SupportOperation::WaitForBackupAndRestoreCompletion:
                _supportOperation.Emplace<WaitForURDBackupCompletion>( pmembership );
                break;
            case AVX3Types::SupportOperation::ReportSuccess:
            case AVX3Types::SupportOperation::ReportFailure:
                // Leave the existing Support Operation active
                break;
            case AVX3Types::SupportOperation::None:
            case AVX3Types::SupportOperation::Error:
            default:
                // Abort whatever we're doing
                _supportOperation.Destroy();
                break;
            }

            if ( _supportOperation.Exists() )
            {
                // These two operations can be done automatically in the background ( i.e. not sending heartbeat ),
                // and also they can be part of a support procedure that requires putting the system into Stopped.
                // Therefore, we don't want to change the operating state while preforming these operations.
                if ( ( _lastCommandSync.Operation == AVX3Types::SupportOperation::RetrieveNodeRecordsAndMemberMap ) ||
                     ( _lastCommandSync.Operation == AVX3Types::SupportOperation::RetrieveVesselIdentifier ) )
                {
                    // Do not change the state...
                    EnableSupportOperations( MembershipManager::MembershipActivitiesAreEnabled() );
                }
                else
                {
                    EnableSupportOperations( true );
                }
            }
            else
            {
                EnableSupportOperations( false );
            }
        }

        VesselControllerReplacementMonitor::SetEnabled( message.UnitReplacementDataIsOK );
        _displayNodeExpiryTimer.Start( _DisplayNodeExpiryTime );
    }
}

void SupportOperationsManager::EnableSupportOperations( bool enable )
{
    if ( enable )
    {
        MembershipManager::EnableManualMembershipActivities();
    }
    else
    {
        MembershipManager::DisableManualMembershipActivities();
        ManualMembership* pmembership = MembershipManager::GetManualMembership();
        if ( pmembership != nullptr )
        {
            pmembership->Relinquish();
        }
    }
}