/// A static class to control the Support Operations that can be performed by this SDU.
/// A language clarification: Support 'Functions' include these Support Operations as well as
/// turning on WiFi to allow an external Support Application to perform its own set of Support Operations.
/// All of these Operations are locked behind the Support Functions Lock.
///
/// Actual functionality is implemented in the SDUSupport Node's SupportOperationsManager,
/// this class is just in charge of controlling it.
///

// Includes
#include "SupportOperationsController.h"
#include <new>

#include "SoftwareCompatibilityChecker.h"
#include "SDUDisplay.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE;


// Class Implementation
NetworkPortReference SupportOperationsController::_supportNetworkReference( NoNetwork );
Address SupportOperationsController::_supportNodeAddress( Address::AddressNull );
SupportOperationsSync SupportOperationsController::_lastFeedbackSync;
GUID28 SupportOperationsController::_removedUnitGUID( GUID28::None );
GUID28 SupportOperationsController::_replacementUnitGUID( GUID28::None );
GUID32 SupportOperationsController::_programUnitGUID( GUID32::None );
SupportOperationsController::SupportProcedureBuilder SupportOperationsController::_supportProcedure;
ExpiryTimer SupportOperationsController::_supportNodeExpiryTimer;
ProcessRunner SupportOperationsController::_supportNodeProcess( "/bin/sh" );

void SupportOperationsController::HandleSupportNetworkEstablished( NetworkPortReference networkReference )
{
    _supportNetworkReference = networkReference;
    // Start as expired as we've never seen it
    _supportNodeExpiryTimer.Start( 0 );
}

void SupportOperationsController::Tick()
{
    _supportNodeProcess.Tick();

    if ( _supportProcedure.Exists() )
    {
        _supportProcedure.Get().Tick();
    }

    if ( _supportNodeExpiryTimer.IsExpired() )
    {
        _lastFeedbackSync = SupportOperationsSync( SupportOperation::Error, PercentageShort::Error,
                                                   GUID28::Invalid, GUID28::Invalid, GUID32::Invalid, Discrete::Error, 0 );

        UpdateRunningProcedure();
    }

    if ( _supportNetworkReference != NoNetwork )
    {
        // Anything not relevant to the current Procedure will be set to a sensible default.
        SupportOperationsSync demandSync( Operation(), PercentageShort::NotFitted,
                                          _removedUnitGUID, _replacementUnitGUID,
                                          ProgrammingNodeGUID(),
                                          IsUnitReplacementDataBackupStore() ? Discrete::Off : Discrete::NotFitted,
                                          0 );
        NetworkService::Send( &demandSync, _supportNetworkReference );
    }
}

void SupportOperationsController::HandleSupportOperationsSyncMessage( const SupportOperationsSync& message,
                                                                      NetworkPortReference sourceNetwork,
                                                                      Address sourceAddress )
{
    // Filter out anything that didn't come via the Support Network
    _DEBUG_ASSERT_( ( sourceNetwork & _supportNetworkReference ) != 0 );
    if ( ( sourceNetwork & _supportNetworkReference ) != 0 )
    {
        _supportNodeAddress = sourceAddress;

        _lastFeedbackSync = message;

        UpdateRunningProcedure();

        _supportNodeExpiryTimer.Start( _SupportNodeExpiryTime );
    }
}

void SupportOperationsController::HandleAllRetrievedNodeDataLoaded()
{
    // Start automatic UnitReplacementDataBackupProcedure if
    // - we are the URD backup store, AND
    // - we are not the initiator of the binding process

    if ( IsUnitReplacementDataBackupStore() )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Need to backup system Data!", __FUNCTION__ );

        auto operation = Operation();
        if ( operation == SupportOperation::WaitForSystemCredentialSynchronisation )
        {
            // Do nothing. The local SDUSupport node IS the initiator of the current binding process.
            // Backup operation is part of the current procedure.
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Not here. We'll do that as part of the current procedure", __FUNCTION__ );
        }
        else if ( operation == SupportOperation::None )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: We are NOT working on anything. Start data backup!", __FUNCTION__ );

            // Start the UnitReplacementDataBackupProcedure
            _supportProcedure.Emplace<UnitReplacementDataBackupProcedure>();
            _supportProcedure.Get().Start();
        }
        else
        {
            // Working on something. Ignore. Not the right time... yet.
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: HOLD. Operation = %u in progress. ", __FUNCTION__, operation );
        }
    }
}

bool SupportOperationsController::SupportOperationsAreAvailable()
{
    return ( _lastFeedbackSync.Operation != SupportOperation::Error );
}

SupportOperation SupportOperationsController::Operation()
{
    return _supportProcedure.Exists() ? _supportProcedure.Get().Operation() : SupportOperation::None;
}

PercentageShort SupportOperationsController::Progress()
{
    if ( _supportProcedure.Exists() )
    {
        return _supportProcedure.Get().Progress();
    }
    return PercentageShort::Error;
}

void SupportOperationsController::StartSystemRecovery()
{
    // Cancel any previous operations (also resets '_removed/replacmentUnitGUID' values to 'None')
    Finish();
    // Start up the System Recovery Procedure
    _supportProcedure.Emplace<SystemRecoveryProcedure>();
    _supportProcedure.Get().Start();
}

 void SupportOperationsController::StartUnitReplacement( HamJet::Types::HJTypes::GUID28 removedUnitGUID,
                                                         HamJet::Types::HJTypes::GUID28 replacementUnitGUID )
{
    // Cancel any previous operations (also resets '_removed/replacmentUnitGUID' values to 'None')
    Finish();
    _removedUnitGUID = removedUnitGUID;
    _replacementUnitGUID = replacementUnitGUID;
    // Start up the Unit Replacement Procedure
    _supportProcedure.Emplace<UnitReplacementProcedure>();
    _supportProcedure.Get().Start();
}

void SupportOperationsController::StartStopSystem()
{
    // Cancel any previous operations (also resets '_removed/replacmentUnitGUID' values to 'None')
    Finish();
    // Start up the Procedure
    _supportProcedure.Emplace<StopSystemProcedure>();
    _supportProcedure.Get().Start();
}

void SupportOperationsController::StartSoftwareUpdate()
{
    // Cancel any previous operations (also resets '_removed/replacmentUnitGUID' values to 'None')
    Finish();
    // Start up the Procedure
    _supportProcedure.Emplace<SoftwareUpdateProcedure>();
    _supportProcedure.Get().Start();
}

GUID32 SupportOperationsController::ProgrammingNodeGUID()
{
    GUID32 programmingNodeGUID = GUID32::None;
    if ( ( Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork0 ) ||
         ( Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork1 ) )
    {
        SoftwareCompatibilityChecker::DiscoveredNode* pprogrammingNode =
                    SoftwareCompatibilityChecker::GetNextSoftwareUpdateNode( Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
        if ( pprogrammingNode != nullptr )
        {
            programmingNodeGUID = pprogrammingNode->NodeGUID;
        }
    }
    else
    {
        // Default to None.
    }

    return programmingNodeGUID;
}

bool SupportOperationsController::ExpectOtherNodesInBoot()
{
    return ( SupportOperationsController::Operation() == SupportOperation::DoResetOnNetwork0 ||
             SupportOperationsController::Operation() == SupportOperation::DoResetOnNetwork1 ||
             SupportOperationsController::Operation() == SupportOperation::WaitForNetworkExitBoot ||
             SupportOperationsController::Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork0 ||
             SupportOperationsController::Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
}

void SupportOperationsController::Finish()
{
    _removedUnitGUID = GUID28::None;
    _replacementUnitGUID = GUID28::None;
    _supportProcedure.Destroy();
}

bool SupportOperationsController::IsUnitReplacementDataBackupStore()
{
    bool weAreTheOne = false;
    if ( SDUDisplay::NodeRecordExists() )
    {
        // We are in a single Vessel Leader system! We act as a URD Backup Store
        if ( SDUDisplay::Binding().RemoteControllerCount == 1)
        {
            weAreTheOne = true;
        }
    }
    return weAreTheOne;
}

void SupportOperationsController::StartSupportNodeProcess()
{
    Collections::FixedSizeArray<const char*, 2> args { "sh", "/opt/hj/run_sdusupport.sh" };
    _supportNodeProcess.Start( args );
}

void SupportOperationsController::StopSupportNodeProcess()
{
    _supportNodeProcess.Stop();
}

void SupportOperationsController::UpdateRunningProcedure()
{
    if ( _supportProcedure.Exists() )
    {
        _supportProcedure.Get().Update( _lastFeedbackSync );
    }
}
