/// Class to manage the Diagnostic Sub Menu Screen in the MainScreen area
///
///

// Includes
#include "HJTypes/Types.h"
#include "HJTypes/Utilities.h"
#include "Context.h"
#include "DiagnosticSubMenuScreen.h"

// Defines & Macros
using namespace AVX3;
using namespace AVX3::DiagnosticsModel;
using namespace HamJet::Types::HJTypes;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
DiagnosticSubMenuScreenBase::DiagnosticSubMenuScreenBase() :
    _diagnosticListViewModel( "diagnostic_submenu", BaseListViewModel::Mode::FullControl, 0, false ),
    _pselectedDiagnosticSubMenu( nullptr )
{}

void DiagnosticSubMenuScreenBase::Refresh()
{
    // Refresh the ViewModels in this Screen
    _diagnosticListViewModel.Refresh();
}

void DiagnosticSubMenuScreenBase::EnterFromTop()
{
    _diagnosticListViewModel.SetCursor( 0 );
    Refresh();
}

void DiagnosticSubMenuScreenBase::Configure( const DiagnosticSubMenu& selectedDiagnosticSubMenu )
{
    _pselectedDiagnosticSubMenu = &selectedDiagnosticSubMenu;

    uint_fast8_t diagnosticListViewModelItemCount = 0;
    if( selectedDiagnosticSubMenu.DiagnosticLists().Count() > 0 )
    {
        for( auto& diagnostic : selectedDiagnosticSubMenu.DiagnosticLists() )
        {
            _diagnosticListViewModel.SetText( diagnosticListViewModelItemCount++, diagnostic.Title );
        }
    }
    else
    {
        // This should never happen
        _DEBUG_ASSERT_( false );

        // Create a blank view model item, used to subtly point out to developers that something isn't correct
        _diagnosticListViewModel.SetText( diagnosticListViewModelItemCount++, "" );
    }

    _diagnosticListViewModel.SetItemCount( diagnosticListViewModelItemCount );
}

void DiagnosticSubMenuScreenBase::HandleNavUp()
{
    _diagnosticListViewModel.CursorUp();
}

void DiagnosticSubMenuScreenBase::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Diagnostic List Screen for the DiagnosticList displayed at the current cursor
    if ( _diagnosticListViewModel.IsEmpty() || ( _pselectedDiagnosticSubMenu == nullptr ) )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        ExitToDiagnosticList( _diagnosticListViewModel.Cursor() );
    }
}

void DiagnosticSubMenuScreenBase::HandleNavDown()
{
    _diagnosticListViewModel.CursorDown();
}


// DiagnosticSubMenuScreen
//
DiagnosticSubMenuScreen::DiagnosticSubMenuScreen( ExitToDiagnosticListHandler* pexitToDiagnosticList ) :
    _exitToDiagnosticList( *pexitToDiagnosticList )
{}

void DiagnosticSubMenuScreen::Configure( const DiagnosticSubMenu& selectedDiagnosticSubMenu )
{
    DiagnosticSubMenuScreenBase::Configure( selectedDiagnosticSubMenu );
    _diagnosticListViewModel.SetTitleText( selectedDiagnosticSubMenu.Title );
}

void DiagnosticSubMenuScreen::ExitToDiagnosticList( uint32_t selectedIndex )
{
    _exitToDiagnosticList( _pselectedDiagnosticSubMenu->DiagnosticLists(), selectedIndex );
}

// PropulsionLineDiagnosticSubMenuScreen
//
PropulsionLineDiagnosticSubMenuScreen::PropulsionLineDiagnosticSubMenuScreen( ExitToDiagnosticListHandler* pexitToDiagnosticList ) :
    _exitToDiagnosticList( *pexitToDiagnosticList ),
    _selectedLocation( PropulsionLineLocation::Unknown )
{
}

void PropulsionLineDiagnosticSubMenuScreen::Configure( const DiagnosticSubMenu& selectedDiagnosticSubMenu,
    PropulsionLineLocation location,
    JetRole role )
{
    _selectedLocation = location;

    DiagnosticSubMenuScreenBase::Configure( selectedDiagnosticSubMenu );
    _diagnosticListViewModel.SetTitleText( HamJet::Types::HJTypes::Utilities::ToString( _selectedLocation, role ) );
}

void PropulsionLineDiagnosticSubMenuScreen::ExitToDiagnosticList( uint32_t selectedIndex )
{
    _exitToDiagnosticList( _pselectedDiagnosticSubMenu->DiagnosticLists(), _selectedLocation, selectedIndex );
}