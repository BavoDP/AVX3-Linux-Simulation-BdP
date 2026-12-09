/// Internet stack for the ESIUControlInterface using the Win32 TCP/IP stack (Winsock)
/// PENDING - Maybe this should be called InternetStack-Winsock?

#include "HamRTime/Threading/ThreadHelper.h"
#include "HJInternetComms/InternetStack.h"
#include "HJInternetComms/TCPEchoServer.h"
#include "HJInternetComms/Extensions/Win32TCPService.h"
#include "HJInternetComms/Extensions/Win32EthernetInterface.h"
#include "HJInternetComms/Extensions/Win32UDPService.h"

#include "ESIUControlInterfaceParameters.h"
#include "MainTask.h"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Mswsock.lib")

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Threading;
using namespace HamJet::Types;

using namespace AVX3;

const uint32_t InternetStack::NetworkInterfaceCount = 1;

IPNetworkInterface* InternetStack::_pnetworkInterfaces[1] = { nullptr,  };


ErrorNo InternetStack::DoInit()
{
    // Lock to the thread we're running on now
    _threadID = ThreadHelper::ID();

    // Initialize Winsock
    WSADATA wsaData;
    int32_t result;
    result = WSAStartup( MAKEWORD( 2, 2 ), &wsaData );
    if ( result != 0 )
    {
        printf( "WSAStartup failed: %d\n", result );
        return ErrorInternal;
    }

    HJTypes::IPv4Address address = ESIUControlInterfaceParameters::IPAddress();
    HJTypes::IPv4Address networkMask = ESIUControlInterfaceParameters::IPNetworkMask();
    HJTypes::IPv4Address gateway = ESIUControlInterfaceParameters::IPGateway();

    // Create Ethernet Interface
    static Win32EthernetInterface interface( address, gateway, networkMask );
    _pnetworkInterfaces[0] = &interface;

    // Create TCP Service
    _TRACE_ASSERT_( MainTask::pEventGroup != nullptr );
    static Win32TCPService tcpService( *MainTask::pEventGroup );

    // Create TCP Echo server
    static MinQueue<TCPEchoServer::Buffer, 5> echoBufferQueue;
    const TCPSocket::PortNumber echoPort = 7;
    TCPEchoServer::Init( echoBufferQueue, echoPort );

    static Win32UDPService udpService;

    return ErrorOK;
}

void InternetStack::DoHandleNewParametersLoaded()
{
    HJTypes::IPv4Address address = ESIUControlInterfaceParameters::IPAddress();
    HJTypes::IPv4Address networkMask = ESIUControlInterfaceParameters::IPNetworkMask();
    HJTypes::IPv4Address gateway = ESIUControlInterfaceParameters::IPGateway();

    if ( _pnetworkInterfaces[0] != nullptr )
    {
        _pnetworkInterfaces[0]->SetIPConfiguration( address, networkMask, gateway );
    }
}