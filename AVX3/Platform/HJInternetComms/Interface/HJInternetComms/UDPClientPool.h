#pragma once

#include <optional>
#include "HJInternetComms/UDPService.h"
#include "HJInternetComms/UDPSocket.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"

namespace HamJet::Comms::Internet
{
    template<typename T, uint32_t Capacity>
    class UDPClientPool
    {
    public:
        using Pool = HamJet::RTE::Collections::UnorderedFlatMap<UDPSocket, T, Capacity>;

        UDPClientPool() = default;
        ~UDPClientPool()
        {
            for ( auto& server : _pool )
            {
                server.Item2.ClosePort();
            }
        }

        // Cannot copy this class: on destruction all ports will be closed.
        // This class could be movable, if we needed it to be.
        UDPClientPool( const UDPClientPool& other ) = delete;
        UDPClientPool& operator=( const UDPClientPool& other ) = delete;

        // Direct access to the underlying server pool:
        typename Pool::iterator begin() { return _pool.begin(); }
        typename Pool::iterator end() { return _pool.end(); }

        T* Open( UDPSocket socket, UDPClient::DataReceivedHandler* pdataReceivedHandler )
        {
            auto* pclient = FindUsableClient( socket );
            if ( ( pclient != nullptr ) && ( pclient->OpenPort( socket, pdataReceivedHandler ) ) )
            {
                return pclient;
            }
            // Failed to find a usable client, or failed to open the port.
            // This guarantees that if we return a client, it's open and usable.
            return nullptr;
        }

        void Close( T* pclient )
        {
            if ( pclient != nullptr )
            {
                pclient->ClosePort();
                // Nothing else to do, this client will remain in the Pool, able to be re-opened
                // either with the same Socket or a different one.
            }
        }

    private:
        static bool IsNotOpen( typename Pool::value_type& iter )
        {
            return !( iter.Item2.IsOpen() );
        }

        T* FindUsableClient( UDPSocket socket )
        {
            if ( auto* pclient = _pool.At( socket );
                 pclient != nullptr )
            {
                if ( pclient->IsOpen() )
                {
                    // Already in use
                    return nullptr;
                }
                else
                {
                    // It was open, but now it's closed. We can re-use it.
                    return pclient;
                }
            }
            else if ( _pool.Insert( { socket, T{} } ) )
            {
                // Brand new:
                return _pool.At( socket );
            }
            else if ( auto* preuse = std::find_if( _pool.begin(), _pool.end(), IsNotOpen );
                      ( ( preuse != _pool.end() ) && _pool.ChangeKey( preuse->Item1, socket ) ) )
            {
                // Found a not Open client we can re-use:
                return &( preuse->Item2 );
            }
            else
            {
                // Out of space, or couldn't change the Key for some unknown reason
                return nullptr;
            }
        }

        Pool _pool;
    };
}
