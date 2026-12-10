/// The ViewModel for the Main Area
/// Contains sub-ViewModels for each of the screens.
///

#include "MainAreaViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

MainAreaViewModel::MainAreaViewModel( QString splashScreenImagePath ) :
    _currentScreen( SDUGUITypes::Screen::HomeNotParticipating ),
    _widescreen( false ),
    _supportPasscode( "support_passcode", 4, "Support Passcode", "Incorrect passcode, try again." ),
    _systemRecovery( "system_recovery" ),
    _updateRegistration( "update_registration", 5, "Update Registration", "Failed to update Registration, try again." ),
    _replacementConfirmationProgress( "replacement_progress" ),
    _automaticSoftwareUpdateProgress( "auto_update_progress" ),
    _batteryStatus0( 0 ),
    _batteryStatus1( 1 ),
    _notParticipating( splashScreenImagePath ),
    _clearElectricalSystemFaultsConfirmation( "ehx_reset" ),
    _alert( "alert", true ),
    _info( "info", false )
{
    // Add submenus to the main menu
    _mainMenu.AddSubmenu( _alarmMenu );
    _mainMenu.AddSubmenu( _diagnosticMenu );
    _mainMenu.AddSubmenu( _adjustmentsMenu );
    _mainMenu.AddSubmenu( _propulsionSettingsMenu );
    _mainMenu.AddSubmenu( _systemMenu );

    // Add Battery view for each scope
    _batteryStatusList.append( &_batteryStatus0 );
    _batteryStatusList.append( &_batteryStatus1 );

    IPCServer::RegisterViewModel( "mainArea", this );
}

IPCResult MainAreaViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "show" ) == 0 )
    {
        result = PopulateEnum( _currentScreen, value, SDUGUITypes::Screen::Count, changed );
        if ( changed )
        {
            emit currentScreenChanged();
        }
    }
    else if ( strcmp( attrib, "wide" ) == 0 )
    {
        result = PopulateBool( _widescreen, value, changed );
        if ( changed )
        {
            emit widescreenChanged();
        }
    }
    else
    {
    }

    return result;
}
