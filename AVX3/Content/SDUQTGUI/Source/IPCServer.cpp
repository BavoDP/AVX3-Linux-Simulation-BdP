/// The IPCServer listens to a Socket and Populates the ViewModels in this GUI.
/// Implements a server listening to the local socket
/// (Linux Domain Socket or Windows Named Pipe)
/// This gets all the comms from the SDU node app.
///
/// This uses the Qt QLocalServer framework to make a connection
/// and receive data.
///

#include "IPCServer.h"
#include "Protocol.h"

#ifndef WIN32
#include <unistd.h>
#endif

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::Response;
using HamJet::Protocols::GUIProtocol::IPCResult;

// Singleton and initialiser.
IPCServer *IPCServer::_ptheOne;

void IPCServer::Init( QString pipeName )
{
    _ptheOne = new IPCServer( pipeName );
}

IPCServer::IPCServer( QString pipeName )
{
    _name = pipeName;
    _bufferIndex = 0;
    _pserver = new QLocalServer();
    connect( _pserver, SIGNAL( newConnection() ),
        this, SLOT( NewServerConnection() ) );

    // Unlink existing named item and then listen on it.
    unlink( _name.toStdString().data() );
    _pserver->listen( _name );
}

void IPCServer::RegisterViewModel( const char* pViewModelName, ViewModel* pViewModel )
{
    if ( pViewModelName != nullptr && pViewModel != nullptr )
    {
        RegisteredViewModel pregistration;

        pregistration.pname = strdup( pViewModelName );
        pregistration.pViewModel = pViewModel;
        if ( _ptheOne == nullptr )
        {
            qDebug() << "WARNING: ViewModel registered before initialisation!\n";
        }
        else
        {
            _ptheOne->_registeredViewModels.append( pregistration );
        }
    }
}

void IPCServer::NewServerConnection()
{
    qDebug() << "NewServerConnection()\n";
    _psocket = _pserver->nextPendingConnection();

    // Set clean up handler.
    connect( _psocket, SIGNAL( disconnected() ),
        _psocket, SLOT( deleteLater() ) );

    // Set handler for incoming data.
    connect( _psocket, SIGNAL( readyRead() ),
        this, SLOT( SocketReadReady() ) );
}

char *IPCServer::ParseString( char **bPtr )
{
    char *ret = ( *bPtr ) + 1;
    char *c;
    int32_t escaped;

    c = ret;
    escaped = 0;

    //Run through the characters until either end of the string or
    // there is an un-escaped "
    while ( *c && ( escaped || *c != '\"' ) )
    {
        escaped = ( *c == '\\' );
        c++;
    }

    if ( *c )
    {
        *c = 0;
        c++;
    }

    *bPtr = c;

    // Now *ret is  a string that does not have the quotes on each end
    // but might have embedded escaped quotes.
    c = ret;
    while ( *c )
    {
        // If it is a \ then handle the escaping
        // \n is converted into a \n other
        // escapes just copy the following character
        // i.e. \n --> \n char, \" --> ", \' --> ' etc.
        if ( *c == '\\' && *( c + 1 ) )
        {
            if ( *( c + 1 ) == 'n' )
            {
                *c = '\n';
            }
            else
            {
                *c = *( c + 1 );
            }
            // Squash the escape symbol by copying the rest of the string over it.
            strcpy( c + 1, c + 2 );
        }
        c++;
    }

    return ret;
}

QString IPCServer::HandleString()
{
    const int32_t argumentCapacity = 10;
    char* argv[argumentCapacity];
    int32_t argc;
    char* b;

    if ( _bufferIndex >= _BufferSize )
    {
        // SocketReadReady sets the buffer index to an illegal value
        // when it will overrun. Throw this away.
        _bufferIndex = 0;
        return QString( "" );
    }

    // Chop up string into a list of arguments.
    // These arguments are delimited by spaces, but
    // spaces are allowed in a string that is delimited by "
    //
    // Strings can have embedded escaped ".
    // eg
    // 5 6 "hello bob" "a \"frog\" duck" fred 99
    // parses into 6 strings:
    // 5
    // 6
    // hello bob
    // a "frog" duck
    // fred
    // 99

    b = _buffer;
    argc = 0;
    while ( *b && ( argc < argumentCapacity ) )
    {
        // Skip spaces.
        while ( *b == ' ' )
        {
            b++;
        }

        // If end then bail
        if ( !*b )
        {
            break;
        }

        if ( *b == '\"' )
        {
            argv[argc++] = ParseString( &b );
        }
        else
        {
            argv[argc++] = b;
            while ( *b && *b != ' ' )
            {
                b++;
            }

            if ( *b )
            {
                *b = 0;
                b++;
            }
        }
    }

    _bufferIndex = 0;

    for (uint_fast8_t i = 0; i < _registeredViewModels.count(); i++ )
    {
        RegisteredViewModel pregistration = _registeredViewModels.at( i );

        if ( argc < 2 || argv[1] == nullptr )
        {
            qDebug() << "no target for command: ";
            return QString( Response::BadCommand );
        }
        if ( strcmp( argv[1], pregistration.pname ) == 0 )
        {
            QString reply = QString( argv[0] );
            if ( pregistration.pViewModel == nullptr )
            {
                reply.append( Response::ResultError );
            }
            else
            {
                IPCResult result = pregistration.pViewModel->Populate( argc, argv );
                switch ( result )
                {
                    case IPCResult::BadCommand:
                        reply.append( Response::BadCommand );
                        break;
                    case IPCResult::BadInteger:
                        reply.append( Response::BadInteger );
                        break;
                    case IPCResult::OK:
                        reply.append( Response::ResultOK );
                        break;
                    case IPCResult::Error:
                        reply.append( Response::ResultError );
                        break;
                    case IPCResult::Unknown:
                    default:
                        reply.append( Response::ResultUnknown );
                        break;
                }
            }
            return reply;
        }
    }

    return QString( Response::BadCommand );
}


// Handle data received event,
void IPCServer::SocketReadReady()
{
    char data[1024];
    char *b;
    int32_t n;
    int32_t i;

    while ( ( n = _psocket->read( data, sizeof( data ) ) ) > 0 )
    {
        b = data;
        for ( i = 0; i < n; i++ )
        {
            if ( *b == '\0' || *b == '\r' || *b == '\n' )
            {
                if ( _bufferIndex < _BufferSize )
                {
                    _buffer[_bufferIndex] = '\0';
                }
                else
                {
                    // We must already be terminated from the error handling below
                }
                _psocket->write( HandleString().toStdString().data() );
            }
            else
            {
                if ( _bufferIndex < _BufferSize - 1 )
                {
                    _buffer[_bufferIndex] = *b;
                    _bufferIndex++;
                }
                else
                {
                    // This message is too big. Terminate now and set the index to an illegal value.
                    // We'll keep consuming data but won't put it into the buffer, and when HandleString
                    // is called it will see the illegal buffer index and return immediately.
                    _buffer[_bufferIndex] = '\0';
                    _bufferIndex = _BufferSize;
                }
            }
            b++;
        }
    }
}
