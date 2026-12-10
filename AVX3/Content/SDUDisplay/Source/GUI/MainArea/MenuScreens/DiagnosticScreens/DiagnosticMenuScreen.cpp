/// Class to manage the Diagnostic Menu Screen in the MainScreen area
///

// Includes
#include "Utilities.h"
#include "DiagnosticMenuScreen.h"
#include "HJTypes/Types.h"
#include "HJTypes/Utilities.h"
#include "AVX3SystemModel/SystemModel.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation


// Base Class
//
DiagnosticMenuScreenBase::DiagnosticMenuScreenBase() :
    _diagnosticMenuViewModel( "menu_diagnostic", BaseListViewModel::Mode::FullControl, 0, false )
{}

void DiagnosticMenuScreenBase::Configure( DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu, uint_fast8_t itemCount )
{
    //Not used
    (void)itemCount;
    (void)selectedDiagnosticSubMenu;
}

void DiagnosticMenuScreenBase::EnterFromTop()
{
    _diagnosticMenuViewModel.SetCursor( 0 );
    Refresh();
}

void DiagnosticMenuScreenBase::HandleNavUp()
{
    _diagnosticMenuViewModel.CursorUp();
}

void DiagnosticMenuScreenBase::HandleNavDown()
{
    _diagnosticMenuViewModel.CursorDown();
}

// DiagnosticMenuScreen
//
DiagnosticMenuScreen::DiagnosticMenuScreen( ExitToDiagnosticSubMenuHandler* pexitToDiagnosticSubMenu,
                                            ExitToDiagnosticSubMenuHandler* pexitToPropulsionLineMenu ) :
    _exitToDiagnosticSubMenu( *pexitToDiagnosticSubMenu ),
    _exitToPropulsionLineDiagnosticMenu( *pexitToPropulsionLineMenu ),
    // Sub Menus
    _vesselSummary( "Vessel Summary", _vesselDiagnosticsSummary ),
    _propulsionLines( "Propulsion Lines", _propulsionLineDiagnosticsSummary ),
    _bowThrusters( "Bow Thrusters", _bowThrusterDiagnosticsSummary ),
    _shoreCharging( "Shore Charging", _shoreChargingDiagnosticsSummary )
{
}

void DiagnosticMenuScreen::SetMenuItems( uint_fast8_t propulsionLineCount, VesselPropulsionType propulsionType,
                                         uint_fast8_t bowThrusterCount, bool shoreChargingIsFitted )
{
    _diagnosticMenu.Clear();
    _propulsionLineDiagnosticsSummary.Clear();
    _vesselDiagnosticsSummary.Clear();
    _bowThrusterDiagnosticsSummary.Clear();
    _shoreChargingDiagnosticsSummary.Clear();

    // The most we ever need to add to any of these DiagnosticSubMenuVectors is 4 (Vessel Summary, PropulsionLine(s), Bow Thruster(s), Shore Charging)
    // increase if and when needed:
    static_assert( _DiagnosticMenuCount >= 4 );
    // The most we ever need to add to any of the DiagnosticListVectors (Summary vectors) is 6, increase if and when needed:
    static_assert( DiagnosticsModel::DiagnosticListVector::Capacity() >= 6 );

    // Vessel summary is always present in the diagnostic menu, and may have 5 or 6 items depending on vessel configuration
    _vesselDiagnosticsSummary.Add( { "Steering Nozzle Positions", SDUDiagnosticScreenCategory::SteeringNozzlePositions } );
    _vesselDiagnosticsSummary.Add( { "Reverse Duct Positions", SDUDiagnosticScreenCategory::ReverseDuctPositions } );
    _vesselDiagnosticsSummary.Add( { "Impeller Speeds", SDUDiagnosticScreenCategory::ImpellerSpeeds } );
    _vesselDiagnosticsSummary.Add( { "Hyd. Oil Temperature", SDUDiagnosticScreenCategory::HydraulicOilTemperature } );
    _vesselDiagnosticsSummary.Add( { "Brg. Oil Temperature", SDUDiagnosticScreenCategory::BearingOilTemperature } );
    if ( Utilities::ElectricMachineIsFitted( propulsionType ) )
    {
        // PENDING - There's no reason this couldn't be added for all vessels,
        // but what is implemented so far is considered MVP and doesn't support things like unit replacement properly,
        // so we only enable it on vessels where it is really needed
        _vesselDiagnosticsSummary.Add( { "Jet Operating Hours", SDUDiagnosticScreenCategory::JetOperatingHours } );
    }
    _diagnosticMenu.Add( _vesselSummary );

    // Propulsion Line is always present in the diagnostic menu, and has a maximum of 4 items, but may be fewer depending on propulsion type
    _propulsionLines.Title = ( propulsionLineCount > 1 ? "Propulsion Lines" : "Propulsion Line" );
    _propulsionLineDiagnosticsSummary.Add( { "Steering and Reverse", SDUDiagnosticScreenCategory::PropulsionSteeringAndReverse } );
    if ( !Utilities::PropulsionIsElectricOnly( propulsionType ) )
    {
        // PENDING: An Electric Only/Series Hybrid Vessel may still have a Gearbox, but the ones we support right now happen not to have them.
        // There is currently no suitable DiagnosticsScreenCategory for these vessels, so the screen as a whole is still omitted.
        _propulsionLineDiagnosticsSummary.Add( { "Engine and Gearbox", SDUDiagnosticScreenCategory::PropulsionEngineAndGearbox } );
    }
    _propulsionLineDiagnosticsSummary.Add( { "Jet Sensors", SDUDiagnosticScreenCategory::PropulsionJetSensors } );
    if ( Utilities::ElectricMachineOutputIsFitted( propulsionType ) )
    {
        _propulsionLineDiagnosticsSummary.Add( { "Electric Machine", SDUDiagnosticScreenCategory::PropulsionElectricMachine } );
    }
    _diagnosticMenu.Add( _propulsionLines );

    // Bow thruster diagnostics depends on its presence, and if it is, always has 2 items
    if ( bowThrusterCount > 0 )
    {
        _bowThrusters.Title = ( bowThrusterCount > 1 ) ? "Bow Thrusters" : "Bow Thruster";
        _bowThrusterDiagnosticsSummary.Add( { "Control Interface", SDUDiagnosticScreenCategory::BowThrusterControlInterface } );
        _bowThrusterDiagnosticsSummary.Add( { "Hydraulic Power Unit", SDUDiagnosticScreenCategory::BowThrusterHydraulicPowerUnit } );
        _diagnosticMenu.Add( _bowThrusters );
    }

    if ( shoreChargingIsFitted )
    {
        _shoreChargingDiagnosticsSummary.Add( { "Plug Lock Count", SDUDiagnosticScreenCategory::ShoreChargingPlugLockCount } );
        _diagnosticMenu.Add( _shoreCharging );
    }

    _diagnosticMenuViewModel.SetTitleText( "Information" );

    // Set the view model to the menu items.
    for( auto& menu : _diagnosticMenu )
    {
        _diagnosticMenuViewModel.SetText( menu.Index(), menu.Item().Title );
    }

    _diagnosticMenuViewModel.SetItemCount( _diagnosticMenu.Count() );
}

void DiagnosticMenuScreen::SetSelectedJetRole( HamJet::Types::HJTypes::JetRole role )
{
    static const char* SteeringString = "Steering";
    static const char* SteeringAndReverseString = "Steering and Reverse";

    for ( auto& diagnostic : _propulsionLineDiagnosticsSummary )
    {
        if ( diagnostic.DiagnosticScreenCategory == SDUDiagnosticScreenCategory::PropulsionSteeringAndReverse )
        {
            // Update the title here so both the PropulsionLineDiagnosticSubMenuScreen and the DiagnosticList Screen will get the same update
            diagnostic.Title = ( role == JetRole::SteeringBoost ) ? SteeringString : SteeringAndReverseString;
        }
    }
}

void DiagnosticMenuScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _diagnosticMenuViewModel.Refresh();
}

void DiagnosticMenuScreen::HandleNavSelect()
{
    if ( _diagnosticMenuViewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _diagnosticMenuViewModel.Cursor();
        if( index == 1 )
        {
            _exitToPropulsionLineDiagnosticMenu( _diagnosticMenu.Item( index ) );
        }
        else
        {
            _exitToDiagnosticSubMenu( _diagnosticMenu.Item( index ) );
        }
    }
}

// PropulsionLineDiagnosticMenuScreen
//
PropulsionLineDiagnosticMenuScreen::PropulsionLineDiagnosticMenuScreen( ExitToDiagnosticSubMenuHandler* pexitToPropulsionLineSubMenu ) :
    _exitToDiagnosticSubMenu( *pexitToPropulsionLineSubMenu ),
    _pselectedDiagnosticSubMenu( nullptr )
{
}

void PropulsionLineDiagnosticMenuScreen::Refresh()
{
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();

    // Setup the propulsion line location list
    for( const auto& iterator : systemModel.PropulsionLines() )
    {
        _diagnosticMenuViewModel.SetText( iterator.Index(), HJTypes::Utilities::ToString( iterator.Item().BoundLocation(),
                                                                                          iterator.Item().Role() ) );
    }

    _diagnosticMenuViewModel.SetItemCount( systemModel.PropulsionLines().Count() );

    // Refresh the ViewModels in this Screen
    _diagnosticMenuViewModel.Refresh();
}

void PropulsionLineDiagnosticMenuScreen::Configure( DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu, uint_fast8_t itemCount )
{
    _pselectedDiagnosticSubMenu = &selectedDiagnosticSubMenu;

    _diagnosticMenuViewModel.SetTitleText( (itemCount > 1) ? "Propulsion Lines" : "Propulsion Line" );
}

void PropulsionLineDiagnosticMenuScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Setting Screen for the adjustment displayed at the current cursor
    if( _diagnosticMenuViewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t selectedIndex = _diagnosticMenuViewModel.Cursor();

        // Figure out the selected propulsion line location from the selectedIndex ...
        SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
        if( selectedIndex < systemModel.PropulsionLines().Count() )
        {
            PropulsionLine& propulsionLine = systemModel.PropulsionLines().Item( selectedIndex );
            // ... and invoke the settings screen for the selected propulsion line

            _exitToDiagnosticSubMenu( *_pselectedDiagnosticSubMenu, propulsionLine.BoundLocation(), propulsionLine.Role() );
        }
    }
}
