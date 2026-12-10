/// Class to manage the Unit Fault List Screen
/// Displays a list of nodes (for a previously selected unit) that have faults
///

// Includes
#include "UnitFaultListScreen.h"
#include "LocalDisplayManager.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Types;


// Class Implementation

UnitFaultListScreen::UnitFaultListScreen( ) : SingleStringItemListScreen( _title, true, Widgets::Red, _itemBuffer ), _title( "" )
{
}

void UnitFaultListScreen::Configure( HJTypes::GUID28 unitGUID, AVX3Types::UnitType unitType )
{
    // Save the selected unit info for the Populate() calls
    _unitGUID = unitGUID;
    _unitType = unitType;

    // Set the title to match this configuration
    const char* punitTypeText = ToString( _unitType );
    _DEBUG_ASSERT_( punitTypeText != nullptr );
    if ( punitTypeText != nullptr )
    {
        // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
        // Which maps to GUID as  = 0YYDDDNNN
        // These are to be displayed as "1YYDDD...NNN" or "1" + {GUID / 1000} + "..." + {GUID % 1000}
        HamJet::RTE::Utilities::StringHelper::Format( _title, MaxTitleSize, "%s [%s]", punitTypeText,
                                                                                       Utilities::ToFriendlySerialNumberString( _unitGUID, 6 ) );
    }
}

int32_t UnitFaultListScreen::AddItem( const char* pitem,
                                      AVX3Types::NodeType displayedNodeType,
                                      HJTypes::NodeNumber displayedNodeNumber,
                                      bool displayedNodeIsRedundant )
{
    int index = SingleStringItemListScreen::AddItem( pitem );

    if ( index >= 0 )
    {
        _displayedNodeType[index] = displayedNodeType;
        _displayedNodeNumber[index] = displayedNodeNumber;
        _displayedNodeIsRedundant[index] = displayedNodeIsRedundant;
    }

    return index;
}

void UnitFaultListScreen::Populate()
{
    Clear();

    if ( ( _unitGUID != HJTypes::GUID28::None ) &&
         ( _unitGUID != HJTypes::GUID28::Invalid ) &&
         ( _unitType != AVX3Types::UnitType::Unknown ) &&
         ( _unitType != AVX3Types::UnitType::Invalid ) )
    {
        const SystemFaultTracker::FaultyNode* pfaultyNode = nullptr;
        while ( ( pfaultyNode = SystemFaultTracker::NextFaultyNode( _unitGUID, pfaultyNode ) ) != nullptr )
        {
            HJTypes::NodeNumber nodeNumber = pfaultyNode->NodeNumber;
            bool nodeIsRedundant;
            AVX3Types::NodeType nodeType = SystemFaultTracker::GetFaultyNodeType( nodeIsRedundant, _unitType, nodeNumber );
            const char* pnodeTypeText = ToString( nodeType );
            if ( pnodeTypeText == nullptr )
            {
                _DEBUG_ASSERT_INFO_( false, "UnitFaultListScreen::Populate - pnodeTypeText is nullptr" );
                // Don't increment the alarm count
            }
            else
            {
                char nodeText[UnitFaultListScreen::MaximumTextLength];
                if ( nodeIsRedundant )
                {
                    HamJet::RTE::Utilities::StringHelper::Format( nodeText, UnitFaultListScreen::MaximumTextLength, "%s %u",
                        pnodeTypeText, nodeNumber.BaseValue() );
                }
                else
                {
                    HamJet::RTE::Utilities::StringHelper::Format( nodeText, UnitFaultListScreen::MaximumTextLength, "%s",
                        pnodeTypeText );
                }

                int32_t index = AddItem( nodeText, nodeType, nodeNumber, nodeIsRedundant );
                if ( index < 0 )
                {
                    // Don't process any more, we can't show them
                    break;
                }
            }
        }
    }
}

bool UnitFaultListScreen::HandleNavSelect()
{
    if ( SelectedItem() )
    {
        AVX3Types::NodeType selectedNodeType = _displayedNodeType[SelectedItemIndex()];
        HJTypes::NodeNumber selectedNodeNumber = _displayedNodeNumber[SelectedItemIndex()];
        bool selectedNodeIsRedundant = _displayedNodeIsRedundant[SelectedItemIndex()];

        // Fire our trigger - which will configure the NodeFaultList screen for the passed node and display it
        UnitFaultListExitToNodeFaultList( _unitGUID, selectedNodeType, selectedNodeNumber, selectedNodeIsRedundant );
    }

    return true;
}
