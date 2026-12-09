/// The Win32 implementation of the UDPService
///
/// Usage: create an instance somewhere in the Application that is Win32-specific:
/// static Win32UDPService instance;
/// Then, implementation agnostic application code can use:
/// UDPService::Instance().Open( ... );
///

#pragma once

#include "HJInternetComms/UDPService.h"
#include "HJInternetComms/Extensions/Win32UDPClient.h"
#include "HJInternetComms/UDPClientPool.h"
#include <atomic>

namespace HamJet::Comms::Internet
{
    class Win32UDPService : public UDPService
    {
    public:
        Win32UDPService()
        {
            _cancel = false;
            // Setup our RX Thread:
            _rxPollThread = CreateThread( NULL, 0, static_cast<LPTHREAD_START_ROUTINE>( &Win32UDPService::PollThreadEntryPoint ), this, 0, nullptr );
        }

        ~Win32UDPService()
        {
            _cancel = true;
            WaitForSingleObject( _rxPollThread, INFINITE );
        }

        // Cannot copy this class: on destruction the rx thread will be stopped.
        // This class could be movable, if we needed it to be.
        Win32UDPService( const Win32UDPService& other ) = delete;
        Win32UDPService& operator=( const Win32UDPService& other ) = delete;

        /// @see UDPService::Open
        ///
        UDPClient* Open( UDPSocket socket, UDPClient::DataReceivedHandler* pdataReceivedHandler ) override
        {
            return _pool.Open( socket, pdataReceivedHandler );
        }

        /// @see UDPService::Close
        ///
        void Close( UDPClient* pserver ) override
        {
            // This downcast is safe as long as the pserver given to us came from us.
            // If not, we have warned the user in the UDPService interface documentation that the behaviour may be undefined.
            // This should be very difficult to do accidentally, as currently only one Extension is linked per Platform,
            // and the UDPService is implemented via a virtual Highlander (there can only be one).
            _pool.Close( static_cast<Win32UDPClient*>( pserver ) );
        }

    private:
        UDPClientPool<Win32UDPClient, UDPService::MaximumOpenPortCount> _pool;
        HANDLE _rxPollThread;
        std::atomic<bool> _cancel;

        // Win32 Only : lwIP takes care of itself
        static DWORD WINAPI PollThreadEntryPoint( LPVOID pinstance )
        {
            if ( pinstance == nullptr )
            {
                return 0;
            }

            auto& service = *( static_cast<Win32UDPService*>( pinstance ) );
            while ( !service._cancel )
            {
                for ( auto& server : service._pool )
                {
                    server.Item2.Poll();
                }
                // PENDING: Blocking this thread to wait for UDP data would be better
                Sleep( 20 );
            }
            return 0;
        }
    };
}