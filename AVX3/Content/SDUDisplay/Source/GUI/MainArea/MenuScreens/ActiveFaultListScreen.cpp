/// Class to manage the Active Fault List Menu Screen in the MainScreen area
///

// Includes
#include "ActiveFaultListScreen.h"
#include "SystemFaultTracker.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "Utilities.h"

using namespace AVX3;


// Class Implementation

ActiveFaultListScreen::ActiveFaultListScreen( ExitToUnitHandler* pexitToUnitFaultList ) :
    _exitToUnitFaultList( *pexitToUnitFaultList ),
    _faultListViewModel( "active_faults", BaseListViewModel::Mode::TitleFixed, 0, false )
{
}

void ActiveFaultListScreen::Refresh()
{
    // Populate every Refresh, this means: It will add a fault as soon as it is Active
    // It will NOT remove a fault as soon as it isn't!
    Populate();
    // Refresh the ViewModels in this Screen
    _faultListViewModel.Refresh();
}

void ActiveFaultListScreen::EnterFromTop()
{
    _faultListViewModel.SetCursor( 0 );
    SystemFaultTracker::Reset();
    // Let the Refresh do the Population
    Refresh();
}

void ActiveFaultListScreen::Populate()
{
    uint8_t itemCount = 0;
    const SystemFaultTracker::FaultyNode* pfaultyUnitNode = nullptr;
    while ( (pfaultyUnitNode = SystemFaultTracker::FirstNodeFromNextFaultyUnit( pfaultyUnitNode )) != nullptr )
    {
        const char* punitType = ToString( pfaultyUnitNode->UnitType );
        if ( punitType == nullptr )
        {
            _DEBUG_ASSERT_( false );
            // Don't increment the alarmCount
        }
        else
        {
            char unitText[BaseListViewModel::MaximumTextLength];
            // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
            // Which maps to GUID as  = 0YYDDDNNN
            // These are to be displayed as "1YYDDD...NNN" or "1" + {GUID / 1000} + "..." + {GUID % 1000}
            HamJet::RTE::Utilities::StringHelper::Format( unitText, BaseListViewModel::MaximumTextLength, "%s [%s]", punitType,
                                                                        Utilities::ToFriendlySerialNumberString( pfaultyUnitNode->UnitGUID, 6 ) );
            // Save the GUID and UnitType for later
            _displayedUnitGUID[itemCount] = pfaultyUnitNode->UnitGUID;
            _displayedUnitType[itemCount] = pfaultyUnitNode->UnitType;
            _faultListViewModel.SetText( itemCount, unitText );
            itemCount++;
            if ( itemCount >= _faultListViewModel.MaximumItemCount() )
            {
                // Don't process any more, we can't show them
                break;
            }
        }
    }
    _faultListViewModel.SetItemCount( itemCount );
}

void ActiveFaultListScreen::HandleNavUp()
{
    _faultListViewModel.CursorUp();
}

void ActiveFaultListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the UnitFaultListScreen for the unit displayed at the current cursor
    if ( _faultListViewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _faultListViewModel.Cursor();
        _exitToUnitFaultList( _displayedUnitGUID[index], _displayedUnitType[index] );
    }
}

void ActiveFaultListScreen::HandleNavDown()
{
    _faultListViewModel.CursorDown();
}
