/// Class to manage the Unit Fault List Menu Screen in the MainScreen area
///

// Includes
#include "UnitFaultListScreen.h"
#include "OperatingConditionManager.h"
#include "SystemFaultTracker.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;


// Class Implementation

UnitFaultListScreen::UnitFaultListScreen( ExitToNodeHandler* pexitToNodeFaultList ) :
    _exitToNodeFaultList( *pexitToNodeFaultList ),
    _unitFaultListViewModel( "unit_faults", BaseListViewModel::Mode::FullControl, 0, false ),
    _unitGUID( GUID28::None ),
    _unitType( HamJet::Types::AVX3Types::UnitType::Unknown )
{}

void UnitFaultListScreen::Configure( GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType )
{
    _unitGUID = unitGUID;
    _unitType = unitType;
    // Set the title to match this configuration
    const char* punitTypeText = ToString( _unitType );
    if ( punitTypeText == nullptr )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        char titleText[BaseListViewModel::MaximumTextLength];
        // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
        // Which maps to GUID as  = 0YYDDDNNN
        // These are to be displayed as "1YYDDD...NNN" or "1" + {GUID / 1000} + "..." + {GUID % 1000}
        HamJet::RTE::Utilities::StringHelper::Format( titleText, BaseListViewModel::MaximumTextLength, "%s [%s]", punitTypeText,
                                                                                        Utilities::ToFriendlySerialNumberString( _unitGUID, 6 ) );
        _unitFaultListViewModel.SetTitleText( titleText );
    }
}

void UnitFaultListScreen::Refresh()
{
    // Populate every Refresh, this means: It will add a new fault as soon as it is Active.
    // It will NOT remove a fault as soon as it isn't!
    Populate();
    // Refresh the ViewModels in this Screen
    _unitFaultListViewModel.Refresh();
}

void UnitFaultListScreen::EnterFromTop()
{
    _unitFaultListViewModel.SetCursor( 0 );
    Refresh();
}

void UnitFaultListScreen::Populate()
{
    uint8_t itemCount = 0;
    if ( ( _unitGUID != GUID28::None ) &&
        ( _unitGUID != GUID28::Invalid ) &&
        ( _unitType != HamJet::Types::AVX3Types::UnitType::Unknown ) &&
        ( _unitType != HamJet::Types::AVX3Types::UnitType::Invalid ) )
    {
        const SystemFaultTracker::FaultyNode* pfaultyNode = nullptr;
        while ( (pfaultyNode = SystemFaultTracker::NextFaultyNode( _unitGUID, pfaultyNode )) != nullptr )
        {
            NodeNumber nodeNumber = pfaultyNode->NodeNumber;
            bool nodeIsRedundant;
            NodeType nodeType = SystemFaultTracker::GetFaultyNodeType( nodeIsRedundant, _unitType, nodeNumber );
            const char* pnodeTypeText = ToString( nodeType );
            if ( pnodeTypeText == nullptr )
            {
                _DEBUG_ASSERT_( false );
                // Don't increment the alarmCount
            }
            else
            {
                char nodeText[BaseListViewModel::MaximumTextLength];
                if ( nodeIsRedundant )
                {
                    HamJet::RTE::Utilities::StringHelper::Format( nodeText, BaseListViewModel::MaximumTextLength, "%s %u", pnodeTypeText,
                                                                                                                           nodeNumber.BaseValue() );
                }
                else
                {
                    HamJet::RTE::Utilities::StringHelper::Format( nodeText, BaseListViewModel::MaximumTextLength, "%s", pnodeTypeText );
                }

                // Save the Node Details for later
                _displayedNodeType[itemCount] = nodeType;
                _displayedNodeNumber[itemCount] = nodeNumber;
                _displayedNodeIsRedundant[itemCount] = nodeIsRedundant;
                _unitFaultListViewModel.SetText( itemCount, nodeText );
                itemCount++;
                if ( itemCount >= _unitFaultListViewModel.MaximumItemCount() )
                {
                    // Don't process any more, we can't show them
                    break;
                }
            }
        }
    }
    _unitFaultListViewModel.SetItemCount( itemCount );
}

void UnitFaultListScreen::HandleNavUp()
{
    _unitFaultListViewModel.CursorUp();
}

void UnitFaultListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the UnitFaultListScreen for the unit displayed at the current cursor
    if ( _unitFaultListViewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _unitFaultListViewModel.Cursor();
        _exitToNodeFaultList( _unitGUID, _displayedNodeType[index], _displayedNodeNumber[index], _displayedNodeIsRedundant[index] );
    }
}

void UnitFaultListScreen::HandleNavDown()
{
    _unitFaultListViewModel.CursorDown();
}
