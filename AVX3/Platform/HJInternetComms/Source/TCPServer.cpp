/// A TCP Server Listens for remote TCP Clients on a given port.
/// It keeps track of TCP Clients as they connect and disconnect, and allows the user of this class to send and receive data.
/// This is really just a thin wrapper around the TCPService and TCPClient implementations, but it helps to separate concerns.
///

#include "HamRTime/ErrorNo.h"
#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/TCPServer.h"
#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/TCPSocket.h"

using namespace HamJet::Comms::Internet;

TCPServer::TCPServer( TCPSocket::PortNumber port ) :
    _port( port ),
    _clientConnectedHandler( this, &TCPServer::HandleClientConnected ),
    _clientDisconnectedHandler( this, &TCPServer::HandleClientDisconnected )
{}

TCPServer::~TCPServer()
{
    // Note: May have already been called by an inheriting class
    Stop();
}

ErrorNo TCPServer::Start( TCPClient::DataSentHandler* pdataSentHandler,
                          TCPClient::DataReceivedHandler* pdataReceivedHandler )
{
    // Listen on port
    if ( !TCPService::Exists() )
    {
        // Nothing we can do... should never happen.
        return ErrorNo::ErrorNotInitialised;
    }
    const auto result = TCPService::Instance().StartListening( _port,
                                                               &_clientConnectedHandler,
                                                               &_clientDisconnectedHandler,
                                                               pdataSentHandler,
                                                               pdataReceivedHandler );
    if ( result == ErrorNo::ErrorOK )
    {
        _isStarted = true;
    }
    return result;
}

ErrorNo TCPServer::Stop()
{
    if ( !_isStarted )
    {
        // Nothing to do.
        return ErrorNo::ErrorInvalid;
    }

    if ( !TCPService::Exists() )
    {
        // Nothing we can do... should never happen.
        return ErrorNo::ErrorNotInitialised;
    }

    const auto result = TCPService::Instance().StopListening( _port );
    if ( result == ErrorNo::ErrorOK )
    {
        _isStarted = false;
    }
    return result;
}
