/// The Procedure for Software Update
/// This procedure replicates the funtionality of "HJProgrammer -a"
/// See the individual operation for more details.
///

// Includes
#include "SoftwareUpdateProcedure.h"
#include "SoftwareCompatibilityChecker.h"
#include "SupportOperationsController.h"

#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using HamJet::Types::AVX3Types::SupportOperation;
using HamJet::Types::HJTypes::PercentageShort;
using namespace HamJet::RTE::Diagnostics;

// Class Implementation

SoftwareUpdateProcedure::SoftwareUpdateProcedure() :
    SupportProcedure(),
    _totalNodesToBeProgrammed( 0 ),
    _programNodeRetryCount( 0 ),
    _stageChangedCallback( this, &SoftwareUpdateProcedure::HandleSoftwareUpdateSTMStateChanged ),
    _softwareUpdateSTM( _stageChangedCallback )
{
}

void SoftwareUpdateProcedure::Start()
{
    _totalNodesToBeProgrammed = SoftwareCompatibilityChecker::IncompatibleNodeCount();
    _softwareUpdateSTM.SetBothNetworksRequiredProgramming( SoftwareCompatibilityChecker::IncompatibleNodeCount( true ) > 0 &&
                                                           SoftwareCompatibilityChecker::IncompatibleNodeCount( false ) > 0 );

    if ( _totalNodesToBeProgrammed > 0 )
    {
        StartOperation( SupportOperation::ScanProgramImages );
    }
    else
    {
        // Should not start if nothing needs to be programmed.
        _DEBUG_ASSERT_( false );
        StartOperation( SupportOperation::ReportFailure );
    }
}

void SoftwareUpdateProcedure::Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync )
{
    SupportOperation operation = Operation();
    if ( feedbackSync.Operation != operation )
    {
        // The Support Node hasn't followed up yet.
        // Do nothing, let it time out if it has to.
    }
    else if ( feedbackSync.Progress == PercentageShort::Error )
    {
        if ( ( operation == SupportOperation::IdentifyAndProgramNodeOnNetwork0 ) ||
             ( operation == SupportOperation::IdentifyAndProgramNodeOnNetwork1 ) )
        {
            Trace::WriteLine( "Programming node %u Failed!", feedbackSync.ProgrammingNodeGUID.BaseValue() );
            bool onNetwork0 = _softwareUpdateSTM.UpdatingNetwork0();
            if ( _programNodeRetryCount < _MaximumRetryCount )
            {
                _programNodeRetryCount++;
                // PENING: This will result in the progress bar jumping back (Doing Reset).
                //         Check with Adam if this is OK.
                _softwareUpdateSTM.Retry();
            }
            else
            {
                SoftwareCompatibilityChecker::RecordSoftwareUpdateFailed();
                SoftwareCompatibilityChecker::RemoveNextSoftwareUpdateNode( onNetwork0 );
                if ( _softwareUpdateSTM.GetState() == SoftwareUpdateSTM::State::ProgramLocalConsoleNode )
                {
                    // Fail to program our local console node! We can't program the rest of the system reliably.
                    // No more nodes we can do!
                    _softwareUpdateSTM.NoMoreNodesToProgram();
                }
                else
                {
                    // Allow failure while identifying and programming the external network node.
                    if ( SoftwareCompatibilityChecker::IncompatibleNodeCount( onNetwork0 ) > 0 )
                    {
                        // More nodes to be reprogrammed on this network!
                        StartOperation( operation );
                        // Move on to next node. Reset counter.
                        _programNodeRetryCount = 0;
                    }
                    else if ( onNetwork0 && ( SoftwareCompatibilityChecker::IncompatibleNodeCount( !onNetwork0 ) > 0 ) )
                    {
                        // Done with this network now!
                        _softwareUpdateSTM.NoMoreNodesToProgram();
                    }
                    else
                    {
                        // Done both networks and at least one node failed on software update.
                        _softwareUpdateSTM.ReportFailure();
                    }
                }
            }
        }
        else
        {
            Trace::WriteLine( "Operation %d failed on node GUID %u", operation, feedbackSync.ProgrammingNodeGUID.BaseValue() );
            _softwareUpdateSTM.ReportFailure();
        }
    }
    else
    {
        switch ( operation )
        {
        case SupportOperation::ScanProgramImages:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::OverrideSystem );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::OverrideSystem:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::StopSystem );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::StopSystem:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                // Skip network 0 if no node in network 0 needs update.
                _softwareUpdateSTM.SetUpdatingNetwork0( SoftwareCompatibilityChecker::IncompatibleNodeCount( true ) > 0 );
                _softwareUpdateSTM.Start();
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::DoResetOnNetwork0:
        case SupportOperation::DoResetOnNetwork1:
        case SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode:
        case SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                // Let the STM handle it.
                _softwareUpdateSTM.ProgressOK();
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::IdentifyAndProgramNodeOnNetwork0:
        case SupportOperation::IdentifyAndProgramNodeOnNetwork1:
            if ( feedbackSync.ProgrammingNodeGUID != SupportOperationsController::ProgrammingNodeGUID() )
            {
                // The Support Node hasn't followed up yet.
                // Do nothing, let it time out if it has to.
            }
            else if ( feedbackSync.Progress == PercentageShort::OK )
            {
                Trace::WriteLine("Programmed %u OK!", feedbackSync.ProgrammingNodeGUID.BaseValue() );

                bool onNetwork0 = _softwareUpdateSTM.UpdatingNetwork0();
                SoftwareCompatibilityChecker::RemoveNextSoftwareUpdateNode( onNetwork0 );
                if ( SoftwareCompatibilityChecker::IncompatibleNodeCount( onNetwork0 ) > 0 )
                {
                    // Let the STM handle it.
                    _softwareUpdateSTM.ProgressOK();

                    // Reset counter.
                    _programNodeRetryCount = 0;
                }
                else
                {
                    _softwareUpdateSTM.NoMoreNodesToProgram();
                }
            }
            else
            {
                if (feedbackSync.Progress != _progress)
                {
                    _timer.Start( _IdentifyAndProgramNodeTimeout );
                }
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::WaitForNetworkExitBoot:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                // Let the STM handle it.
                _softwareUpdateSTM.ProgressOK();
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::ReportSuccess:
        case SupportOperation::ReportFailure:
            _progress = feedbackSync.Progress;
            // Stay exactly where we are until we're started again or destructed
            break;
        case SupportOperation::None:
        case SupportOperation::Error:
        default:
            break;
        }
    }
}

PercentageShort SoftwareUpdateProcedure::Progress() const
{
    constexpr auto Zero = Convert::ConstantTo<PercentageShort>( 0 );
    constexpr auto ScanProgramImagesOverallPercentage = Convert::ConstantTo<PercentageShort>( 2 );
    constexpr auto OverrideSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 10 );
    constexpr auto StopSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 10 );
    constexpr auto OverallPercentageAfterSystemStopped = ScanProgramImagesOverallPercentage +
                                                         OverrideSystemOverallPercentage +
                                                         StopSystemOverallPercentage;
    constexpr auto IdentifyAndProgramNodeOverallPercentage = Convert::ConstantTo<PercentageShort>( 66 );

    static_assert( OverallPercentageAfterSystemStopped +
                   SoftwareUpdateSTM::DoResetOnOnlyOneNetworkOverallPercentage +
                   SoftwareUpdateSTM::DoExceptionResetOnOnlyOneNetworkOverallPercentage +
                   SoftwareUpdateSTM::WaitForNetworkExitBootOnOnlyOneNetworkOverallPercentage +
                   SoftwareUpdateSTM::WaitForLocalConsoleNodeExitBootOnOnlyOneNetworkOverallPercentage +
                   IdentifyAndProgramNodeOverallPercentage == Convert::ConstantTo<PercentageShort>( 100 ),
                   "All operations do not add up to 100%." );

    SupportOperation operation = Operation();
    PercentageShort progress = Zero;
    uint32_t programmedNodeCount = _totalNodesToBeProgrammed - SoftwareCompatibilityChecker::IncompatibleNodeCount();
    PercentageShort programmedPercentage = Zero;
    if ( _totalNodesToBeProgrammed > 0 )
    {
        programmedPercentage = ( PercentageShort )( IdentifyAndProgramNodeOverallPercentage * ( programmedNodeCount ) / _totalNodesToBeProgrammed );
    }
    switch ( operation )
    {
        case SupportOperation::ScanProgramImages:
            progress = Convert::ScaleToReducedRange( _progress, Zero, ScanProgramImagesOverallPercentage );
            break;
        case SupportOperation::OverrideSystem:
            progress = ScanProgramImagesOverallPercentage +
                       Convert::ScaleToReducedRange( _progress, Zero, OverrideSystemOverallPercentage );
            break;
        case SupportOperation::StopSystem:
            progress = ScanProgramImagesOverallPercentage +
                       OverrideSystemOverallPercentage +
                       Convert::ScaleToReducedRange( _progress, Zero, StopSystemOverallPercentage );
            break;
        case SupportOperation::DoResetOnNetwork0:
        case SupportOperation::DoResetOnNetwork1:
        case SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode:
        case SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode:
        case SupportOperation::WaitForNetworkExitBoot:
            progress = OverallPercentageAfterSystemStopped +
                       programmedPercentage +
                       _softwareUpdateSTM.Progress() +
                       Convert::ScaleToReducedRange( _progress, Zero, _softwareUpdateSTM.StateOverallPercentage( _softwareUpdateSTM.GetState() ) );
            break;
        case SupportOperation::IdentifyAndProgramNodeOnNetwork0:
        case SupportOperation::IdentifyAndProgramNodeOnNetwork1:
            progress = OverallPercentageAfterSystemStopped +
                       programmedPercentage +
                       _softwareUpdateSTM.Progress() +
                       Convert::ScaleToReducedRange( _progress,
                                                       Zero,
                                                       ( PercentageShort )( IdentifyAndProgramNodeOverallPercentage / _totalNodesToBeProgrammed ) );
            break;
        case SupportOperation::ReportSuccess:
        case SupportOperation::ReportFailure:
            progress = _progress;
            break;
        default:
            // Default at Zero
            break;
    }
    return progress;
}

void SoftwareUpdateProcedure::HandleSoftwareUpdateSTMStateChanged( SoftwareUpdateSTM::State state )
{
    Trace::WriteLine( "SoftwareUpdateSTM state changed to %d", state );
    switch ( state )
    {
        case SoftwareUpdateSTM::State::ResetEntireNetwork:
            StartOperation( _softwareUpdateSTM.UpdatingNetwork0()
                            ? SupportOperation::DoResetOnNetwork0
                            : SupportOperation::DoResetOnNetwork1 );
            break;
        case SoftwareUpdateSTM::State::ResetNetworkExceptLocalConsoleNode:
            StartOperation( _softwareUpdateSTM.UpdatingNetwork0()
                            ? SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode
                            : SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode );
            break;
        case SoftwareUpdateSTM::State::ProgramLocalConsoleNode:
        case SoftwareUpdateSTM::State::ProgramNetworkNodes:
            StartOperation( _softwareUpdateSTM.UpdatingNetwork0()
                            ? SupportOperation::IdentifyAndProgramNodeOnNetwork0
                            : SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
            break;
        case SoftwareUpdateSTM::State::WaitForNetworkExitBoot:
        case SoftwareUpdateSTM::State::WaitForLocalConsoleNodeExitBoot:
            StartOperation( SupportOperation::WaitForNetworkExitBoot );
            break;
        case SoftwareUpdateSTM::State::ReportSuccess:
            StartOperation( SupportOperation::ReportSuccess );
            break;
        case SoftwareUpdateSTM::State::ReportFailure:
            StartOperation( SupportOperation::ReportFailure );
            break;
        default:
            break;
    }

}
