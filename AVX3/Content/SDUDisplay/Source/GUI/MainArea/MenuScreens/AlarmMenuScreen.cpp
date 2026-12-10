/// Class to manage the Alarm Menu Screen in the MainScreen area
///

// Includes
#include "AlarmMenuScreen.h"

// Defines & Macros
using namespace AVX3;

using HamJet::Types::HJTypes::ElectricalSystemScope;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

AlarmMenuScreen::AlarmMenuScreen( ExitHandler* pexitToActiveAlarmList,
                                  ExitHandler* pexitToActiveFaultList,
                                  ExitToElectricalSystemScopeHandler* pexitToClearElectricalSystemFaultsConfirmation ) :
    _exitToActiveAlarmList( *pexitToActiveAlarmList ),
    _exitToActiveFaultList( *pexitToActiveFaultList ),
    _exitToClearElectricalSystemFaultsConfirmation( *pexitToClearElectricalSystemFaultsConfirmation ),
    _alarmMenuViewModel( "menu_alarm", BaseListViewModel::Mode::TitleFixed, 0, false )
{
    _alarmMenuViewModel.SetText( 0, "Active Alarms" );
    _alarmMenuViewModel.SetText( 1, "Active Faults" );
    _alarmMenuViewModel.SetItemCount( _FixedMenuOptionCount );
}

void AlarmMenuScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _alarmMenuViewModel.Refresh();
}

void AlarmMenuScreen::EnterFromTop()
{
    _alarmMenuViewModel.SetCursor( 0 );
}

void AlarmMenuScreen::Configure( bool enableClearElectricalSystemFaults, HamJet::RTE::Collections::Span<const ElectricalSystemScope*> fittedScopes )
{
    uint8_t fittedElectricalSystemCount = 0;
    if ( enableClearElectricalSystemFaults )
    {
        for ( const auto& scope : fittedScopes )
        {
            _fittedElectricalSystemScopes[fittedElectricalSystemCount] = scope;
            const uint32_t index = _FixedMenuOptionCount + fittedElectricalSystemCount;
            // Should be kept consistent with the strings in ClearElectricalSystemFaultsConfirmationScreen.cpp
            // PENDING: The EHDU shows "EHX System Reset" but this screen is available for any AVX with Hybrid/Electric Interface
            // that has resets available. We may wish to configure this further based on the actual product, pending Systems design.
            switch ( scope )
            {
                case ElectricalSystemScope::Vessel:
                    _alarmMenuViewModel.SetText( index, "Electrical System Reset" );
                    break;
                case ElectricalSystemScope::Port:
                case ElectricalSystemScope::Starboard:
                    // We need to abbreviate so we can fit "Starboard" as "Stbd". "Port" is already fine.
                    _alarmMenuViewModel.FormatText( index, "Electrical System Reset: %s", ToString( scope, true ) );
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
                    _alarmMenuViewModel.FormatText( index, "ECS Reset: %s", ToString( scope, true ) );
                    break;
                case ElectricalSystemScope::Count:
                case ElectricalSystemScope::None:
                case ElectricalSystemScope::Unknown:
                default:
                    _DEBUG_ASSERT_( false );
                    _alarmMenuViewModel.SetText( index, "Electrical System Reset" );
                    break;
            }
            fittedElectricalSystemCount++;
        }
    }

    // Clean up any that aren't fitted
    for ( uint8_t i = fittedElectricalSystemCount; i < _MaximumElectricalSystems; i++ )
    {
        _fittedElectricalSystemScopes[i] = ElectricalSystemScope::None;
        _alarmMenuViewModel.SetText( _FixedMenuOptionCount + i, "" );
    }

    _alarmMenuViewModel.SetItemCount( _FixedMenuOptionCount + fittedElectricalSystemCount );
}

void AlarmMenuScreen::HandleNavUp()
{
    _alarmMenuViewModel.CursorUp();
}

void AlarmMenuScreen::HandleNavSelect()
{
    MenuOption option = static_cast<MenuOption>( _alarmMenuViewModel.Cursor() );
    switch ( option )
    {
        case MenuOption::ActiveAlarms:
            _exitToActiveAlarmList();
            break;
        case MenuOption::ActiveFaults:
            _exitToActiveFaultList();
            break;
        case MenuOption::ClearElectricalSystemFaults0:
            _exitToClearElectricalSystemFaultsConfirmation( _fittedElectricalSystemScopes[0] );
            break;
        case MenuOption::ClearElectricalSystemFaults1:
            _exitToClearElectricalSystemFaultsConfirmation( _fittedElectricalSystemScopes[1] );
            break;
        default:
            // On an invalid tab!
            _DEBUG_ASSERT_( false );
            _alarmMenuViewModel.SetCursor( 0 );
            break;
    }
}

void AlarmMenuScreen::HandleNavDown()
{
    _alarmMenuViewModel.CursorDown();
}
