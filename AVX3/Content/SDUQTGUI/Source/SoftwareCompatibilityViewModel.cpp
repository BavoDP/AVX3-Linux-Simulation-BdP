/// The ViewModel for the Software Compatibility screen.
///

#include "SoftwareCompatibilityViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using SDUGUITypes::SoftwareCompatibilityResult;
using HamJet::Protocols::GUIProtocol::IPCResult;

SoftwareCompatibilityViewModel::SoftwareCompatibilityViewModel() :
    _result( SoftwareCompatibilityResult::Checking ),
    _table( "sw_compat_table" )
{
    IPCServer::RegisterViewModel( "sw_compat", this );
}

IPCResult SoftwareCompatibilityViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "result" ) == 0 )
    {
        result = PopulateEnum( _result, value, SoftwareCompatibilityResult::Count, changed );
        if ( changed )
        {
            emit resultChanged();
        }
    }
    else
    {
    }

    return result;
}
