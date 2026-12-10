/// The ViewModel for the Enter Setup Warning
///

#include "EnterSetupWarningViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

EnterSetupWarningViewModel::EnterSetupWarningViewModel() :
    _initialising( false ),
    _available( false )
{
    IPCServer::RegisterViewModel( "setup_warning", this );
}
IPCResult EnterSetupWarningViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "initialising" ) == 0 )
    {
        result = PopulateInt( _initialising, value, changed );
        if ( changed )
        {
            emit initialisingChanged();
        }
    } else if ( strcmp( attrib, "available" ) == 0 )
    {
        result = PopulateInt( _available, value, changed );
        if ( changed )
        {
            emit availableChanged();
        }
    }
    else
    {
    }

    return result;
}
