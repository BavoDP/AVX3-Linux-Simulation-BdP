/// Class to manage the DiagnosticListScreen in the MainScreen area
///
///

// Includes
#include "DiagnosticListScreen.h"
#include "DisplayDiagnosticsMonitor.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros
using namespace AVX3;
using namespace DiagnosticsModel;

// Types

// External Functions & Data

// Global data

// Local data
namespace
{
    static uint_fast8_t refreshCount = 0;
    // Lowering the screen refresh rate for all diagnostics screens.
    // http://hamctl/trac/ticket/9116 Item 8
    // Refresh is polled every 100ms (see MainAreaManager::Tick()).
    // For 500ms refresh rate, the refresh count is 500ms / 100ms = 5.
    static constexpr uint_fast8_t MaxRefreshCount = 5;
}

// Constant data

// Local Functions

// Class Implementation
DiagnosticListScreen::DiagnosticListScreen() :
    _diagnosticListViewModel( "diagnostic_list" ),
    _pdiagnosticLists( nullptr ),
    _index( 0 )
{
}

void DiagnosticListScreen::Refresh()
{
    if ( refreshCount++ == 0 )
    {
        // Update the values for all diagnostic items on this screen.
        if ( const auto* pselectedDiagnosticList = SelectedDiagnosticList();
             pselectedDiagnosticList != nullptr )
        {
            SetActiveDiagnosticScreenCategory( static_cast<uint32_t>( pselectedDiagnosticList->DiagnosticScreenCategory ) );

            if ( auto* pitems = RelevantDiagnosticItems();
                 ( pitems != nullptr ) )
            {
                for ( auto& iterator : *pitems )
                {
                    if ( uint32_t index = iterator.Index();
                         ( index < DiagnosticListViewModel::MaximumDiagnosticItemsCount ) )
                    {
                        iterator.Item().ValueText( _valueTextBuffer[index], _MaximumValueTextLength );

                        _diagnosticListViewModel.SetValue( index, _valueTextBuffer[index] );
                    }
                }
            }
        }

        // Refresh the ViewModel in this Screen
        _diagnosticListViewModel.Refresh();
    }
    else
    {
        // Limiting the refresh rate...

        if ( refreshCount >= MaxRefreshCount )
        {
            // Time is up. Refresh screen on the next tick.
            refreshCount = 0;
        }
    }
}

void DiagnosticListScreen::EnterFromTop()
{
    // Nothing to do.
}

void DiagnosticListScreen::Configure( const DiagnosticsModel::DiagnosticListVector& diagnosticLists, uint32_t index )
{
    _pdiagnosticLists = &diagnosticLists;
    _diagnosticListViewModel.SetPageCount( diagnosticLists.Count() );
    SetIndex( index );
    // Changing diagnostics items. Refresh screen on the next tick!
    refreshCount = 0;
}

void DiagnosticListScreen::HandleNavUp()
{
    const uint32_t lastIndex = ( ( _pdiagnosticLists != nullptr ) && ( _pdiagnosticLists->Count() > 0 ) ) ?
                               ( _pdiagnosticLists->Count() - 1 ) :
                               0;

    SetIndex( ( _index == 0 ) ? lastIndex : _index - 1 );
}

void DiagnosticListScreen::HandleNavSelect()
{
    // Nothing to do.
}

void DiagnosticListScreen::HandleNavDown()
{
    const uint32_t lastIndex = ( ( _pdiagnosticLists != nullptr ) && ( _pdiagnosticLists->Count() > 0 ) ) ?
                               ( _pdiagnosticLists->Count() - 1 ) :
                               0;
    SetIndex( ( _index >= lastIndex ) ? 0 : _index + 1 );
}

DiagnosticsMonitor::DiagnosticItems* DiagnosticListScreen::RelevantDiagnosticItems()
{
    const auto* pselectedDiagnosticList = SelectedDiagnosticList();
    return ( pselectedDiagnosticList != nullptr ) ?
        DiagnosticsMonitor::RelevantDiagnosticItems( pselectedDiagnosticList->DiagnosticScreenCategory ) :
        nullptr;
}

const DiagnosticsModel::DiagnosticList* DiagnosticListScreen::SelectedDiagnosticList() const
{
    if ( _pdiagnosticLists == nullptr )
    {
        // Not a bug: This happens on every Refresh before Configure is called, and is OK.
        // All code that handles the result of this function must be nullptr safe.
        return nullptr;
    }
    return _pdiagnosticLists->ItemIfExists( _index );
}

void DiagnosticListScreen::SetActiveDiagnosticScreenCategory( uint32_t categoryToSetActive )
{
    DiagnosticsMonitor::SetActiveDiagnosticScreenCategory( categoryToSetActive, HamJet::Types::HJTypes::PropulsionLineLocation::Unknown );
}

void DiagnosticListScreen::SetIndex( uint32_t index )
{
    _index = index;
    _diagnosticListViewModel.SetCurrentPageIndex( _index );
    // Configure the labels for all diagnostic items on the list.
    if ( const auto* pselectedDiagnosticList = SelectedDiagnosticList();
         pselectedDiagnosticList != nullptr )
    {
        _diagnosticListViewModel.SetTitle( pselectedDiagnosticList->Title );

        if ( auto* pitems = RelevantDiagnosticItems();
             pitems != nullptr )
        {
            _diagnosticListViewModel.SetCount( pitems->Count() );

            for ( auto& iterator : *pitems )
            {
                _diagnosticListViewModel.SetLabel( iterator.Index(), iterator.Item().TitleText() );
            }
        }

        // Changing diagnostics items. Refresh screen on the next tick!
        refreshCount = 0;
    }
}

// PropulsionLineDiagnosticListScreen
//
PropulsionLineDiagnosticListScreen::PropulsionLineDiagnosticListScreen() :
    DiagnosticListScreen(),
    _location( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown )
{
}

void PropulsionLineDiagnosticListScreen::Configure( const DiagnosticsModel::DiagnosticListVector& diagnosticLists, uint32_t index, HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    _location = location;
    DiagnosticListScreen::Configure( diagnosticLists, index );
}

DiagnosticsMonitor::DiagnosticItems* PropulsionLineDiagnosticListScreen::RelevantDiagnosticItems()
{
    const auto* pselectedDiagnosticList = SelectedDiagnosticList();
    return ( pselectedDiagnosticList != nullptr ) ?
        DiagnosticsMonitor::RelevantDiagnosticItems( pselectedDiagnosticList->DiagnosticScreenCategory, _location ) :
        nullptr;
}

void PropulsionLineDiagnosticListScreen::SetActiveDiagnosticScreenCategory( uint32_t categoryToSetActive )
{
    DiagnosticsMonitor::SetActiveDiagnosticScreenCategory( categoryToSetActive, _location );
}




