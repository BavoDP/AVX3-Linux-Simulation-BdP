/// A mock TCP client for use in Unit Testing - can be used to intercept
/// sent data and inject received data
///

#pragma once

#include "HJInternetComms/TCPClient.h"

namespace HamJet {
namespace Comms {
namespace Internet
{
class MockTCPClient : public TCPClient
{
public:
    // The nomnclature gets a bit muddy here... DataSentHandler is the functor
    // called by the TCPClient to tell the application the data had been sent
    // ok (or not). MockSendHandler is an optional functor to be provided which
    // will be called when the application attempts to Send. The
    // MockSendHandler may choose to call the DataSentHandler.
    using MockSendHandler = HamJet::RTE::Patterns::IFunctor<ErrorNo, TCPSocket, uint8_t*, uint16_t>;

    MockTCPClient( TCPSocket remoteSocket, DataSentHandler* pdataSentHandler,
                   DataReceivedHandler* pdataReceivedHandler, MockSendHandler* pmockSendHandler )
                 : TCPClient( remoteSocket, pdataSentHandler, pdataReceivedHandler ),
                   pLastSent( nullptr ), LastSentLength( 0 ), CurrentBytesCanSend( 4096 ),
                   pMockSendHandler( pmockSendHandler )
    {
    }

    /// Send some data to the remote host
    /// The function will always return promptly and returns ErrorOK or an
    /// error code. Even if the function returns ErrorOK, the data may not be
    /// sent straight away, but following the function returning ErrorOK
    /// psentCallback will be called on succesful transmission of all of the
    /// data, or on subsequent failure. The data pointer must remain valid
    /// until the data is sent (i.e. DataSendHandler is called)
    ///
    virtual ErrorNo Send( uint8_t* pdata, uint16_t dataLength )
    {
        pLastSent = pdata;
        LastSentLength = dataLength;
        if ( pMockSendHandler != nullptr )
        {
            // Pass the call on to the unit test (or whatever) to handle
            return ( *pMockSendHandler )( _remoteSocket, pdata, dataLength );
        }
        else
        {
            // Just pretend it sent
            CallDataSent( ErrorOK );
            return ErrorOK;
        }
    }

    virtual uint32_t BytesCanSend() { return CurrentBytesCanSend; }

    virtual void Close()
    {
        _status = ( _status == Status::Open ) ?
            Status::ClosedNormally :
            Status::ClosedFromAbort;
    }

    virtual void Abort() { _status = Status::Aborted; }

    // Unit Test Injection
    void CallDataSent( ErrorNo result = ErrorOK )
    {
        if ( _pdataSentHandler != nullptr )
        {
            ( *_pdataSentHandler )( _remoteSocket, pLastSent, result );
        }
    }

    void CallDataReceived( uint8_t* pdata, uint32_t length )
    {
        if ( _pdataReceivedHandler != nullptr )
        {
            ( *_pdataReceivedHandler )( _remoteSocket, pdata, length );
        }
    }

    void Accept()
    {
        if ( _status == Status::NotAccepted )
        {
            _status = Status::Open;
        }
    }

    enum class Status
    {
        NotAccepted,
        Open,
        ClosedNormally,
        Aborted,
        ClosedFromAbort,
        // The client itself doesn't report this, but it's helpful for unit tests where accessing the status can fail:
        Error
    };

    Status ConnectionStatus() const { return _status; }

    uint8_t* pLastSent;
    uint16_t LastSentLength;

    uint32_t CurrentBytesCanSend;

    MockSendHandler* pMockSendHandler;

private:
    Status _status = Status::NotAccepted;
};

}
}
}
