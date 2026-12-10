/// The ViewModel for displaying the state and progress of Support Procedures
///

#include "SupportProcedureViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

SupportProcedureViewModel::SupportProcedureViewModel( const char* pname ) :
    _state( SDUGUITypes::SupportProcedureState::Starting ),
    _progress( 0 )
{
    IPCServer::RegisterViewModel( pname, this );
}
IPCResult SupportProcedureViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "state" ) == 0 )
    {
        result = PopulateEnum( _state, value, SDUGUITypes::SupportProcedureState::Count, changed );
        if ( changed )
        {
            emit stateChanged();
        }
    }
    else if ( strcmp( attrib, "progress" ) == 0 )
    {
        result = PopulateInt( _progress, value, changed );
        if ( changed )
        {
            emit progressChanged();
        }
    }
    else
    {
    }

    return result;
}
