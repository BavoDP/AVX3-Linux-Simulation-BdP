/// State machine to control the logic of programming nodes in the network
///

//Includes
#include "SoftwareUpdateSTM.h"
#include "SoftwareCompatibilityChecker.h"

#include "HJTypes/Types.h"
#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Characteristics;
using namespace HamJet::RTE::Diagnostics;

namespace AVX3
{

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr PercentageShort SoftwareUpdateSTM::Zero;
// We only need to reset one network if only one network programming is required.
constexpr PercentageShort SoftwareUpdateSTM::DoResetOnOneOfTwoNetworkOverallPercentage;
constexpr PercentageShort SoftwareUpdateSTM::DoResetOnOnlyOneNetworkOverallPercentage;
// If local console node programing is not required, DoExceptionReset and WaitForNetworkExitBoot are added to the next step.
constexpr PercentageShort SoftwareUpdateSTM::DoExceptionResetOnOneOfTwoNetworkOverallPercentage;
constexpr PercentageShort SoftwareUpdateSTM::DoExceptionResetOnOnlyOneNetworkOverallPercentage;
constexpr PercentageShort SoftwareUpdateSTM::WaitForNetworkExitBootOnOneOfTwoNetworkOverallPercentage;
constexpr PercentageShort SoftwareUpdateSTM::WaitForNetworkExitBootOnOnlyOneNetworkOverallPercentage;
constexpr PercentageShort SoftwareUpdateSTM::WaitForLocalConsoleNodeExitBootOnOneOfTwoNetworkOverallPercentage;
constexpr PercentageShort SoftwareUpdateSTM::WaitForLocalConsoleNodeExitBootOnOnlyOneNetworkOverallPercentage;

/// IStateMachine Changed() function implementation.
///
void SoftwareUpdateSTM::Changed( State previous, State current ) const
{
    if ( previous != State::Invalid )
    {
        // State has changed. Trigger the callback.
        _stateChangedCallback( current );
    }
}

/// IStateMachine Emit() function implementation.
///
void SoftwareUpdateSTM::Emit( Signal signal ) const
{
    (void)signal;
}

bool SoftwareUpdateSTM::AllNodesProgrammedOK()
{
    return ( SoftwareCompatibilityChecker::SoftwareUpdateFailureCount() == 0 );
}

bool SoftwareUpdateSTM::NeedToSwitchNetwork()
{
    // For two network programming, we always do network0 first, then this becomes checking any nodes in network1 need programming.
    return ( SoftwareCompatibilityChecker::IncompatibleNodeCount( false ) > 0 );
}

bool SoftwareUpdateSTM::UpdateLocalConsoleNodeRequired()
{
    bool required = false;
    SoftwareCompatibilityChecker::DiscoveredNode* pnode = SoftwareCompatibilityChecker::GetNextSoftwareUpdateNode( _updatingNetwork0 );
    if ( pnode != nullptr )
    {
        // Our local nodes
        if ( pnode->UnitGUID() == Identity::NodeIdentity::UnitGUID() )
        {
            // The correct console node! Node 1 is on network0 and node 0 is on network1.
            NodeNumber nodeNumber = Convert::ToNodeNumber( pnode->NodeGUID );
            if ( ( _updatingNetwork0 && ( nodeNumber == 1 ) ) ||
                 ( !_updatingNetwork0 && ( nodeNumber == 0 ) ) )
            {
                Trace::WriteLine( "Update local console node is required." );
                required = true;
            }
        }
    }

    return required;
}

void SoftwareUpdateSTM::AddProgress()
{
    PercentageShort& progress = _updatingNetwork0 ? _network0Progress : _network1Progress;
    progress = progress + StateOverallPercentage( GetState() );
}

void SoftwareUpdateSTM::ClearNetworkProgress()
{
    PercentageShort& progress = _updatingNetwork0 ? _network0Progress : _network1Progress;
    progress = Zero;
}

void SoftwareUpdateSTM::AddSkippedLocalConsolePercentage()
{
    PercentageShort& progress = _updatingNetwork0 ? _network0Progress : _network1Progress;
    progress = progress +
               StateOverallPercentage( State::ResetEntireNetwork ) +
               StateOverallPercentage( State::WaitForLocalConsoleNodeExitBoot );
}

void SoftwareUpdateSTM::AddSkippedNetworkNodesPercentage()
{
    PercentageShort& progress = _updatingNetwork0 ? _network0Progress : _network1Progress;
    progress = progress +
               StateOverallPercentage( State::WaitForLocalConsoleNodeExitBoot) +
               StateOverallPercentage( State::ResetNetworkExceptLocalConsoleNode );
}

PercentageShort SoftwareUpdateSTM::Progress() const
{
    return _network0Progress + _network1Progress;
}

PercentageShort SoftwareUpdateSTM::StateOverallPercentage( State state ) const
{
    PercentageShort percentage = Zero;
    switch ( state )
    {
    case State::ResetEntireNetwork:
        percentage = _bothNetworksRequiredProgramming
                     ? DoResetOnOneOfTwoNetworkOverallPercentage
                     : DoResetOnOnlyOneNetworkOverallPercentage;
        break;
    case State::WaitForNetworkExitBoot:
        percentage = _bothNetworksRequiredProgramming
                    ? WaitForNetworkExitBootOnOneOfTwoNetworkOverallPercentage
                    : WaitForNetworkExitBootOnOnlyOneNetworkOverallPercentage;
        break;
    case State::ResetNetworkExceptLocalConsoleNode:
        percentage = _bothNetworksRequiredProgramming
                     ? DoResetOnOneOfTwoNetworkOverallPercentage
                     : DoResetOnOnlyOneNetworkOverallPercentage;
        break;
    case State::WaitForLocalConsoleNodeExitBoot:
        percentage = _bothNetworksRequiredProgramming
                     ? WaitForLocalConsoleNodeExitBootOnOneOfTwoNetworkOverallPercentage
                     : WaitForLocalConsoleNodeExitBootOnOnlyOneNetworkOverallPercentage;
        break;
    default:
        // Not expecting this to be called in other states.
        _DEBUG_ASSERT_( false );
        break;
    }
    return percentage;
}

}
