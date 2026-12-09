/// Class to manage the Node Fault List Screen
/// Displays a list of faults (for a previously selected node)
///
/// @file   NodeFaultListScreen.cpp
/// @date   7/6/2019
///

// Includes
#include "NodeFaultListScreen.h"
#include "LocalDisplayManager.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

NodeFaultListScreen::NodeFaultListScreen( ) : SingleStringItemListScreen( _title, false, Widgets::Red, _itemBuffer ), _title( "" )
{
}

void NodeFaultListScreen::Configure( HJTypes::GUID28 unitGUID,
                                     AVX3Types::NodeType nodeType,
                                     HJTypes::NodeNumber nodeNumber,
                                     bool nodeIsRedundant )
{
    // Save the selected unit info for the Populate() calls
    _unitGUID = unitGUID;
    _nodeType = nodeType;
    _nodeNumber = nodeNumber;

    // Set the title to match this configuration
    const char* pnodeTypeText = GetNodeFaultListScreenNodeTypeText( _nodeType );
    _DEBUG_ASSERT_INFO_( pnodeTypeText != nullptr, "NodeFaultListScreen::Configure - pnodeTypeText is nullptr" );
    if ( pnodeTypeText != nullptr )
    {
        if ( nodeIsRedundant )
        {
            HamJet::RTE::Utilities::StringHelper::Format( _title, MaxTitleSize, "%s %u", pnodeTypeText, _nodeNumber.BaseValue() );
        }
        else
        {
            HamJet::RTE::Utilities::StringHelper::Format( _title, MaxTitleSize, "%s", pnodeTypeText );
        }
    }
}

void NodeFaultListScreen::Populate()
{
    Clear();

    const HamJet::RTE::Collections::Flags<AVX3Types::GenericFaultFlagID> nodeFaults = SystemFaultTracker::NodeFaults( _unitGUID, _nodeNumber );

    if ( nodeFaults.IsEmpty() )
    {
        return;
    }

    for ( uint8_t fault = 0; fault < SystemFaultTracker::MaximumFaultsPerNode; fault++ )
    {
        if ( nodeFaults.Contains( static_cast<AVX3Types::GenericFaultFlagID>( fault ) ) )
        {
            // This fault is present
            const char* pfaultText = SystemFaultTracker::GetFaultDescription( fault, _nodeType );
            if ( pfaultText == nullptr )
            {
                // Not supported fault/Node Type
                _DEBUG_ASSERT_INFO_( false, "NodeFaultListScreen::Populate - pfaultText is nullptr" );
            }
            else
            {
                int32_t index = AddItem( pfaultText );
                if ( index < 0 )
                {
                    // Don't process any more, we can't show them
                    break;
                }
            }
        }
    }
}

const char* NodeFaultListScreen::GetNodeFaultListScreenNodeTypeText( AVX3Types::NodeType nodeType )
{
    switch ( nodeType )
    {
    case AVX3Types::NodeType::PCUPropulsionLine:
        return "PCU P-Line";

    default:
        return ToString( nodeType );
    }
}
