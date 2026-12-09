/// Class to manage the CAN Termination Warning Screen in the MainScreen area
///

// Includes
#include "ClearElectricalSystemFaultsConfirmationScreen.h"
#include "ElectricAndHybridButtonMonitor.h"

// Defines & Macros
using namespace AVX3;
using HamJet::Types::HJTypes::ElectricalSystemScope;

ClearElectricalSystemFaultsConfirmationScreen::ClearElectricalSystemFaultsConfirmationScreen( ExitHandler* pconfirm ) :
    _confirm( *pconfirm ),
    _viewModel( "ehx_reset" )
{}

void ClearElectricalSystemFaultsConfirmationScreen::Configure( ElectricalSystemScope scope )
{
    _scope = scope;

    // Should be kept consistent with the strings in AlarmMenuScreen.cpp
    // PENDING: The EHDU shows "EHX System Reset" but this screen is available for any AVX with Hybrid/Electric Interface
    // that has resets available. We may wish to configure this further based on the actual product, pending Systems design.
    switch ( scope )
    {
        case ElectricalSystemScope::Vessel:
            _viewModel.SetTitleText( "Electrical System Reset" );
            break;
        case ElectricalSystemScope::Port:
        case ElectricalSystemScope::Starboard:
            // We need to abbreviate so we can be consistent with the AlarmMenuScreen.
            // "Starboard" does *just* fit, but it doesn't look good. "Port" is already fine.
            _viewModel.FormatTitleText( "Electrical System Reset: %s", ToString( scope, true ) );
            break;
        case ElectricalSystemScope::PortOuter:
        case ElectricalSystemScope::StarboardOuter:
        case ElectricalSystemScope::PortInner:
        case ElectricalSystemScope::StarboardInner:
        case ElectricalSystemScope::Centre:
        case ElectricalSystemScope::CentrePort:
        case ElectricalSystemScope::CentreStarboard:
            // PENDING: Officially supporting these is out of scope for now. Even abbreviated, the full string won't fit on the SDU.
            // Unofficially, we might as well show something that's functionally correct, even though it will still need polish.
            _viewModel.FormatTitleText( "ECS Reset: %s", ToString( scope, true ) );
            break;
        case ElectricalSystemScope::Count:
        case ElectricalSystemScope::None:
        case ElectricalSystemScope::Unknown:
        default:
            _DEBUG_ASSERT_( false );
            _viewModel.SetTitleText( "Electrical System Reset" );
            break;
    }
}

void ClearElectricalSystemFaultsConfirmationScreen::Refresh()
{
    _viewModel.Refresh();
}

void ClearElectricalSystemFaultsConfirmationScreen::HandleNavSelect()
{
    // Pull the trigger to action the clearing
    ElectricAndHybridButtonMonitor::PressClearElectricalSystemFaultsButton( _scope );

    // Confirm just takes us back to the Alarm Menu
    _confirm();
}
