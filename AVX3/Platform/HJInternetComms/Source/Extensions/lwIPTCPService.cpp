/// TCP Service implementation using lwIP
///

#include <new>
#include "lwip/ip4_addr.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Threading/ThreadHelper.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/Extensions/lwIPTCPService.h"
#include "HJInternetComms/InternetStack.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Diagnostics;


static lwIPTCPService* _pinstance = nullptr;

extern "C" {

    err_t lwIPAcceptCallback(void *parg, struct tcp_pcb *pnewPCB, err_t err)
    {
        if (_pinstance == nullptr)
        {
            _DEBUG_ASSERT_(false);
            return ERR_ARG;
        }
        return _pinstance->lwIPAcceptCallback(pnewPCB, err);
    }
}

lwIPTCPService::lwIPTCPService()
: TCPService()
{
    _pinstance = this;
}

ErrorNo lwIPTCPService::Init()
{
    return ErrorOK;
}

TCPClient* lwIPTCPService::CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                                         TCPClient::DataReceivedHandler* preceivedHandler )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if (pdatasentHandler == nullptr || preceivedHandler == nullptr)
    {
        return nullptr;
    }
    uint8_t* pmem = GetClientMemory();
    TCPClient* pclient = nullptr;
    if (pmem != nullptr)
    {
        pclient = new(pmem) lwIPTCPClient( remoteSocket, pdatasentHandler, preceivedHandler );
    }
    return pclient;
}

ErrorNo lwIPTCPService::StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                                        TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                        TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    Trace::Assert( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( pclientConnectedHandler == nullptr || pclientDisconnectedHandler == nullptr ||
         pdataSentHandler == nullptr || pdataReceivedHandler == nullptr )
    {
        return ErrorIllegal;
    }

    ErrorNo status = ErrorOK;

    const auto listenerIndex = [&]() -> int
    {
        for ( int i = 0; i < _MaxListeners; i++ )
        {
            if ( _listeners[i].Port == TCPSocket::PortInvalid || _listeners[i].Port == localPort )
            {
                return i;
            }
        }
        return -1;
    }( );

    if ( listenerIndex < 0 )
    {
        status = ErrorNoMem;
    }
    else
    {
        Listener& listener = _listeners[listenerIndex];
        if (listener.Port == localPort)
        {
            // Already in use
            status = ErrorExists;
        }
        else
        {
            tcp_pcb* ppcb = tcp_new();

            if (ppcb == nullptr)
            {
                status = ErrorNoMem;
            }
            else
            {
                tcp_bind(ppcb, IPADDR_ANY, localPort);
                tcp_arg(ppcb, &listener);
                listener.pPCB = tcp_listen(ppcb);
                tcp_accept(listener.pPCB, ::lwIPAcceptCallback);

                listener.Port = localPort;
                listener.pDataSentHandler = pdataSentHandler;
                listener.pDataReceivedHandler = pdataReceivedHandler;
                listener.pClientDisconnectedHandler = pclientDisconnectedHandler;
                listener.pClientConnectedHandler = pclientConnectedHandler;
            }
        }
    }

    return status;
}

ErrorNo lwIPTCPService::StopListening( TCPSocket::PortNumber localPort )
{
    ErrorNo status = ErrorOK;
    bool found = false;
    uint32_t i = 0;
    for(; i < _MaxListeners && !found; i++)
    {
        found = (_listeners[i].Port == localPort);
    }
    if (!found)
    {
        status = ErrorNoEntry;
    }
    else
    {
        tcp_accept(_listeners[i].pPCB, nullptr);
        tcp_close(_listeners[i].pPCB);
        _listeners[i].Reset();
    }

   return status;
}

err_t lwIPTCPService::lwIPAcceptCallback(tcp_pcb *pnewPCB, err_t err)
{
    if ( pnewPCB == nullptr )
    {
        return ERR_ARG;
    }

    bool abort = false;

    bool found = false;
    uint32_t i = 0;
    for(; i < _MaxListeners && !found; i++)
    {
        found = (_listeners[i].Port == pnewPCB->local_port);
    }
    i--;

    if (!found)
    {
        abort = true;
    }
    else
    {
        Listener& listener = _listeners[i];
        if (listener.pClientConnectedHandler == nullptr)
        {
            abort = true;
        }
        else
        {
            uint8_t* pmem = GetClientMemory();
            if (pmem == nullptr)
            {
                abort = true;
            }
            else
            {
                HamJet::Types::HJTypes::IPv4Address remoteAddress = {
                    ip4_addr1_val(pnewPCB->remote_ip),
                    ip4_addr2_val(pnewPCB->remote_ip),
                    ip4_addr3_val(pnewPCB->remote_ip),
                    ip4_addr4_val(pnewPCB->remote_ip)
                };
                TCPSocket remoteSocket = { remoteAddress, pnewPCB->remote_port };
                lwIPTCPClient* pclient = new (pmem) lwIPTCPClient( pnewPCB,remoteSocket, listener.pDataSentHandler,
                                                                listener.pDataReceivedHandler, listener.pClientDisconnectedHandler );
                if (!(*listener.pClientConnectedHandler)(pclient ))
                {
                    abort = true;
                    DeleteClient(pclient);
                }
            }
        }
    }

    if (abort)
    {
        tcp_abort(pnewPCB);
        return ERR_OK;
    }
    else
    {
        return ERR_OK;
    }
}

uint8_t* lwIPTCPService::GetClientMemory()
{
    uint32_t i = 0;
    int32_t freeIndex = -1;
    for(; i < _MaxClients && freeIndex < 0; i++)
    {
        if ( ClientAt(i) == nullptr )
        {
            freeIndex = i;
        }
    }
    uint8_t* result = nullptr;
    if ( freeIndex >= 0 )
    {
        _allocatedClients |= (0x1 << freeIndex);
        result = (_clientData) + freeIndex * sizeof(lwIPTCPClient);
    }

    return result;
}

lwIPTCPClient* lwIPTCPService::Client(void* ppointer)
{
    if (_pinstance == nullptr)
    {
        _DEBUG_ASSERT_(false);
        return nullptr;
    }
    if (ppointer < &(_pinstance->_clientData) ||
        ppointer > (&(_pinstance->_clientData) + sizeof(_clientData)))
    {
        // Pointer is out of range
        _DEBUG_ASSERT_(false);
        return nullptr;
    }
    // We could be super cautious here and check
    // that the pointer is aligned to sizeof(lwIPTCPClient)
    // wrt the start of _clientData, but I think thats overkill

    // Seems legit, cast away!
    return static_cast<lwIPTCPClient*>(ppointer);
}

void lwIPTCPService::Tick()
{
    for ( uint32_t i = 0; i < _MaxClients; i++ )
    {
        lwIPTCPClient* pclient = ClientAt(i);
        if ( pclient != nullptr )
        {
            pclient->Tick();
            if (pclient->IsDead())
            {
                // It's dead Jim; deconstruct
                pclient->~lwIPTCPClient();
                _allocatedClients &= ~(0x1 << i);
            }
        }
    }
}

lwIPTCPClient* lwIPTCPService::ClientAt(uint32_t index)
{
    if ( ( ( _allocatedClients >> index ) & 0x1 ) == 0 )
    {
        return nullptr;
    }

    return (lwIPTCPClient*)( &_clientData[index * sizeof(lwIPTCPClient)] );
}

void lwIPTCPService::DeleteClient(lwIPTCPClient* pclient)
{
    if (_pinstance == nullptr)
    {
        _DEBUG_ASSERT_(false);
        return;
    }
    if ( (((uint8_t*) pclient) < _clientData) ||
         ((uint8_t*) pclient) > (_pinstance->_clientData + sizeof(_clientData)))
    {
        // Pointer is out of range
        _DEBUG_ASSERT_(false);
        return ;
    }
    uint32_t index = (((uint8_t*) pclient) - _clientData) / sizeof(lwIPTCPClient);
    _DEBUG_ASSERT_(index < _MaxClients);
    pclient->~lwIPTCPClient();
    _allocatedClients &= ~(0x1 << index);
}

void lwIPTCPService::Listener::Reset()
{
    Port = TCPSocket::PortInvalid;
    pClientConnectedHandler = nullptr;
    pClientDisconnectedHandler = nullptr;
    pDataSentHandler = nullptr;
    pDataReceivedHandler = nullptr;
    pPCB = nullptr;
}