/// The ViewModel for the Main Menu Screen
///

#include "MainMenuViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

MainMenuViewModel::MainMenuViewModel() :
    _currentIndex( 0 ),
    _enableAdjustments( false )
{
    _submenuList.clear();

    IPCServer::RegisterViewModel( "main_menu", this );
}

bool MainMenuViewModel::AddSubmenu( SubmenuViewModel& submenu )
{
    _submenuList.append( &submenu );
    emit submenuChanged();
    return true;
}

IPCResult MainMenuViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "tab" ) == 0 )
    {
        result = PopulateInt( _currentIndex, value, changed );
        if ( changed )
        {
            emit currentIndexChanged();
        }
    }
    if ( strcmp( attrib, "enable_adjustments" ) == 0 )
    {
        result = PopulateInt( _enableAdjustments, value, changed );
        if ( changed )
        {
            emit enableAdjustmentsChanged();
        }
    }
    else
    {
    }

    return result;
}
