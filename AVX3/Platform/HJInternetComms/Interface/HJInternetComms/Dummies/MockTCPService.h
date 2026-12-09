/// Mock TCP Service for use in Unit Testing. Provide a ClientFactorFunctor at
/// consturction to initiailise whatever sort of TCPClient you like... but
/// intended for use with MockTCPClient. See TestModbusTCPClient for usage
/// examples.
///

#pragma once

#include "HJInternetComms/TCPService.h"


namespace HamJet {
namespace Comms {
namespace Internet
{
class MockTCPService : public TCPService
{

public:
    using ClientFactoryFunctor = HamJet::RTE::Patterns::IFunctor<TCPClient*, TCPSocket, TCPClient::DataSentHandler*, TCPClient::DataReceivedHandler* >;

    // Optional argument is a functor that is used to create clients. Can be used by
    // unit tests to inject mock clients (e.g. MockTCPClient instances).
    MockTCPService( ClientFactoryFunctor* pclientFactory = nullptr )
        : IsInited( false ), _pclientFactory( pclientFactory ) {}

    /// @see TCPService::Init
    ///
    ErrorNo Init() override { IsInited = true; return ErrorOK; }

    /// @see TCPService::CreateClient
    ///
    TCPClient* CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                                TCPClient::DataReceivedHandler* preceivedHandler ) override
    {
        if ( _pclientFactory != nullptr )
        {
            return ( *_pclientFactory )( remoteSocket, pdatasentHandler, preceivedHandler );
        }
        return nullptr;
    }


    /// @see TCPService::StartListening
    ///
    ErrorNo StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                            TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                            TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler ) override
    {
        // Use the "more sophisticated" ServerSideMockTCPService if you need this!
        return ErrorOK;
    }

    /// @see TCPService::StopListening
    ///
    ErrorNo StopListening( TCPSocket::PortNumber localPort ) override
    {
        // Use the "more sophisticated" ServerSideMockTCPService if you need this!
        return ErrorOK;
    }

    /// @see TCPService::Tick
    ///
    void Tick() {};


    bool IsInited;
    ClientFactoryFunctor* _pclientFactory;
};

}
}
}
