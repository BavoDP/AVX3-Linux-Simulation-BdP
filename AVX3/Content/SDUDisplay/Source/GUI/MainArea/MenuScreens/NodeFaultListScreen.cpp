/// Class to manage the Node Fault List Menu Screen in the MainScreen area
///

// Includes
#include "NodeFaultListScreen.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "SystemFaultTracker.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
NodeFaultListScreen::NodeFaultListScreen() :
    _nodeFaultListViewModel( "node_faults", BaseListViewModel::Mode::FullControl, 0, false ),
    _unitGUID( GUID28::None ),
    _nodeType( NodeType::Unknown ),
    _nodeNumber( NodeNumber( 0 ) ),
    _nodeIsRedundant( false )
{}

void NodeFaultListScreen::Configure( GUID28 unitGUID, NodeType nodeType, NodeNumber nodeNumber, bool nodeIsRedundant )
{
    _unitGUID = unitGUID;
    _nodeType = nodeType;
    _nodeNumber = nodeNumber;
    _nodeIsRedundant = nodeIsRedundant;
    // Set the title to match this configuration
    const char* pnodeTypeText = ToString( _nodeType );
    if ( pnodeTypeText == nullptr )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        char titleText[BaseListViewModel::MaximumTextLength];
        if ( _nodeIsRedundant )
        {
            HamJet::RTE::Utilities::StringHelper::Format( titleText, BaseListViewModel::MaximumTextLength, "%s %u", pnodeTypeText, _nodeNumber.BaseValue() );
        }
        else
        {
            HamJet::RTE::Utilities::StringHelper::Format( titleText, BaseListViewModel::MaximumTextLength, "%s", pnodeTypeText );
        }
        _nodeFaultListViewModel.SetTitleText( titleText );
    }
}

void NodeFaultListScreen::Refresh()
{
    // Populate every Refresh, this means: It will add a new node as soon as it is faulty.
    // It will NOT remove a node as soon as it isn't!
    Populate();
    // Refresh the ViewModels in this Screen
    _nodeFaultListViewModel.Refresh();
}

void NodeFaultListScreen::EnterFromTop()
{
    _nodeFaultListViewModel.SetCursor( 0 );
    Refresh();
}

void NodeFaultListScreen::Populate()
{
    const HamJet::RTE::Collections::Flags<GenericFaultFlagID> nodeFaults = SystemFaultTracker::NodeFaults( _unitGUID, _nodeNumber );

    if ( nodeFaults.IsEmpty() )
    {
        return;
    }

    uint8_t itemCount = 0;
    for ( uint8_t fault = 0; fault < SystemFaultTracker::MaximumFaultsPerNode; fault++ )
    {
        if ( nodeFaults.Contains( static_cast<GenericFaultFlagID>( fault ) ) )
        {
            // This fault is present
            const char* pfaultText = SystemFaultTracker::GetFaultDescription( fault, _nodeType );
            if ( pfaultText == nullptr )
            {
                // Not supported fault/Node Type
                _DEBUG_ASSERT_( false );
            }
            else
            {
                _nodeFaultListViewModel.SetText( itemCount, pfaultText );
                itemCount++;
                if ( itemCount >= _nodeFaultListViewModel.MaximumItemCount() )
                {
                    // Don't process any more, we can't show them
                    break;
                }
            }
        }
    }
    _nodeFaultListViewModel.SetItemCount( itemCount );
}

void NodeFaultListScreen::HandleNavUp()
{
    _nodeFaultListViewModel.CursorUp();
}

void NodeFaultListScreen::HandleNavSelect()
{
    // This screen has no children so do nothing
}

void NodeFaultListScreen::HandleNavDown()
{
    _nodeFaultListViewModel.CursorDown();
}
