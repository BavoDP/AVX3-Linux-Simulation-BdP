// IPCDirectory.cpp
//

#include <stdio.h>
#include <cstdint>
#include <cstddef>

#include "HJIPC/IPCDirectory.h"

#include <WinSock2.h>
#pragma comment(lib, "Ws2_32.lib")

struct Channel
{
    alignas(4) uint16_t  Port;
    alignas(4) char      Name[MaxChannelNameSize];
};

// This is the Shared memory structure.
// It is a section of memory that is shared by all processes that open this dll; this is the mechanism
// that allows this dll to provide a machine-wide directory service.
//
// The structures are 4-byte aligned to ensure compatibility between 32 and 64 bit builds of this dll.
// WARNING: do not add 64-bit datatypes to the structure, as it would push the alignment to 8-byte and
//          be incompatible
//
// A non-persistent shared memory file is initialised to 0 by the OS.
//
// Rules of conduct:
//    - Any thread can read the shared segment at any time.
//    - To write it you must hold the WriteLock (WriteLock == 1)
//    - Use an Interlocked primitive to modify the WriteLock
//    - Channels are only added, never removed (Full reset occurs when the last
//      process using this dll exits - which will unload the dll and the
//      SharedData in-memory file)
//
struct SharedData
{
    alignas(4) volatile uint32_t WriteLock;

    // The number of channels currently in use (i.e. present) in the Channels array
    alignas(4) volatile uint16_t ChannelCount;
    alignas(4) Channel Channels[500];
};

static_assert(sizeof( Channel ) == 44, "Changes to Channel break binary interface!");
static_assert(offsetof( Channel, Port ) == 0, "Changes to Channel break binary interface!");
static_assert(offsetof( Channel, Name ) == 4, "Changes to Channel break binary interface!");
static_assert(sizeof( SharedData ) == 22008, "Changes to SharedData break binary interface!");
static_assert(offsetof( SharedData, WriteLock ) == 0, "Changes to SharedData break binary interface!");
static_assert(offsetof( SharedData, ChannelCount ) == 4, "Changes to SharedData break binary interface!");
static_assert(offsetof( SharedData, Channels ) == 8, "Changes to SharedData break binary interface!");

static SharedData* OpenSharedMemory( const char* pMapName )
{
    // Try to open an existing mapping
    HANDLE hMap = OpenFileMappingA( FILE_MAP_ALL_ACCESS, FALSE, pMapName );
    if ( !hMap )
    {
        // Create a new non-persistent (pagefile-backed) mapping (by specifying INVALID_HANDLE_VALUE)
        // The OS will initialise the SharedData to 0
        hMap = CreateFileMappingA( INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof( SharedData ), pMapName );

        if ( !hMap )
        {
            // CreateFileMapping failed
            return nullptr;
        }
    }

    // Map a view into our address space
    void* pview = MapViewOfFile( hMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof( SharedData ) );
    if ( !pview )
    {
        CloseHandle( hMap );
        return nullptr;
    }

    SharedData* psharedData = reinterpret_cast<SharedData*>(pview);

    // Note that we intentionally don't CloseHandle( hMap ) here, as that would close the file mapping
    // and invalidate psharedData. We don't track hMap either, as we'll us it until the process closes.
    // The OS will clean up the file mapping on process exit.
    return psharedData;
}


static SharedData* GetSharedData()
{
    static SharedData* psharedData = nullptr;

    if ( psharedData == nullptr )
    {
        psharedData = OpenSharedMemory( "HamJet.IPC.Directory.v1" );
    }
    return psharedData;
}

// Returns the number of channels currently defined - useful for enumerating the available channels
extern "C" __declspec(dllexport)
uint16_t GetChannelCount()
{
    const SharedData* psharedData = GetSharedData();
    return (psharedData == nullptr) ? 0
                                    : psharedData->ChannelCount;
}


// Returns the ChannelName for the specified channel index.
extern "C" __declspec(dllexport)
void GetChannelName( USHORT channelIndex, /* out */char* channelName, long channelNameCapacity )
{
    SharedData* psharedData = GetSharedData();
    if ( psharedData == nullptr )
    {
        channelName[0] = 0;
        return;
    }

    if ( channelIndex >= psharedData->ChannelCount )
    {
        // Index out of range!
        channelName[0] = 0;
        return;
    }

    strncpy_s( channelName, channelNameCapacity, psharedData->Channels[channelIndex].Name, _TRUNCATE );
}

static bool winsockInitialised = false;
// Get the OS to allocate a currently unused UDP port
// Returns:
//   - a UDP port that has been allocated to the calling process, or
//   - 0 indicating a WinSock error has occurred
static uint16_t AllocateEphemeralUDPPort()
{
    if ( !winsockInitialised )
    {
        // Initialize Winsock
        WSADATA wsaData;
        int iResult = WSAStartup( MAKEWORD( 2, 2 ), &wsaData );
        if ( iResult != NO_ERROR )
        {
            return 0;
        }

        winsockInitialised = true;
    }

    // Initialize socket
    SOCKET udpSocket = socket( AF_INET, SOCK_DGRAM, 0 );

    // Bind for receive
    sockaddr_in addr = { AF_INET };
    addr.sin_addr.s_addr = htonl( 0x7F000001 );
    // Use port 0 to signal we require the OS to allocate an ephemeral port for us
    addr.sin_port = htons( 0 );
    if ( bind( udpSocket, reinterpret_cast<sockaddr*>(&addr), sizeof( addr ) ) == SOCKET_ERROR )
    {
        closesocket( udpSocket );
        return 0;
    }

    // Query the assigned port
    int len = sizeof( addr );
    if ( getsockname( udpSocket, reinterpret_cast<sockaddr*>(&addr), &len) == SOCKET_ERROR )
    {
        closesocket( udpSocket );
        return 0;
    }

    // IPCDirectory doesn't need to keep the socket open, so we close it here.
    // The calling process will typically re-open it as soon as we return -
    // The OS keeps a 'reservation' for the port attached to the process,
    // so re-allocation and any resulting conflict shouldn't be a concern
    closesocket( udpSocket );
    int port = ntohs( addr.sin_port);

    return port;
}

// Returns the UDP port number to use for the specified channel name.
// If 0 is returned, we've run out of channels or have a WinSock error!
extern "C" __declspec(dllexport)
uint16_t GetUDPPort( const char* pchannelName )
{
    SharedData* psharedData = GetSharedData();
    if ( psharedData == nullptr )
    {
        return 0;
    }

    // Get a local copy of the channel count (this is a thread safe access)
    int channelCount = psharedData->ChannelCount;

    for ( int i = 0; i < channelCount; ++i )
    {
        if ( 0 == strcmp( pchannelName, psharedData->Channels[i].Name ) )
        {
            // Most calls to this function should return from here - no locking required!
            return psharedData->Channels[i].Port;
        }
    }

    /// The name is not in our list, we need to add it!

    // poll for a write lock - uses a spinlock strategy, as any WriteLocks will be short-lived
    while ( 0 != InterlockedCompareExchange( &psharedData->WriteLock, 1, 0 ) )
    {
        Sleep( 1 );
    }
    // We now hold the write lock

    // Search any entries that were added before we had the lock
    for ( unsigned i = channelCount; i < psharedData->ChannelCount; ++i )
    {
        if ( 0 == strcmp( pchannelName, psharedData->Channels[i].Name ) )
        {
            // Found it!

            // Release our lock
            InterlockedExchange( &psharedData->WriteLock, 0 );

            return psharedData->Channels[i].Port;
        }
    }

    uint16_t port = 0;
    if ( psharedData->ChannelCount == sizeof( psharedData->Channels ) / sizeof( psharedData->Channels[0] ) )
    {
        // Ouch! we've run our of space in our Channels table!
        // Just return 0, but break if we can to warn the programmer
        __debugbreak();
    }
    else
    {
        // Allocate the next UDP port
        port = AllocateEphemeralUDPPort();

        if ( port != 0 )
        {
            // Add the channel to our data structures
            strcpy_s( psharedData->Channels[psharedData->ChannelCount].Name, pchannelName );
            psharedData->Channels[psharedData->ChannelCount].Port = port;

            // commit our new channel
            // (Threadsafe - another thread that's reading ChannelCount without a lock will receive either the old _or_ new value)
            ++psharedData->ChannelCount;
        }
    }

    // Release our lock
    InterlockedExchange( &psharedData->WriteLock, 0 );

    return port;
}
