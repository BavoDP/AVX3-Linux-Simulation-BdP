/// The ViewModel for the Not Participating screen.
///

#include "NotParticipatingViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;


NotParticipatingViewModel::NotParticipatingViewModel( QString splashScreenImagePath ) :
    _splashScreenImagePath( splashScreenImagePath )
{
    IPCServer::RegisterViewModel( "not_participating", this );
}

IPCResult NotParticipatingViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "splash" ) == 0 )
    {
        QString splash( value );
        // If we've been given an empty string - don't change anything.
        // This is deliberate (although it should never happen with the current design).
        if ( splash.isEmpty() )
        {
            return result;
        }

        result = PopulateQString( _splashScreenImagePath, value, changed );
        if ( changed )
        {
            emit splashScreenImagePathChanged();
        }
    }
    else
    {
    }

    return result;
}
