#pragma once

// Exclude rarely-used stuff from Windows headers
#define WIN32_LEAN_AND_MEAN

//#include <windows.h>

// IPC Directory is a cross-process service that maps channel names to UDP port numbers.
// It is implemented as a shared in-memory file, which means that many processes can load the dll
// and access the same memory data structures.
//

const int MaxChannelNameSize = 40;

extern "C"
{

    // Returns the number of channels currently in use
    // This is useful to enumerating the available channels:
    // for (int i=0; i < GetChannelCount(); ++i)
    //     GetChannelName( i, ...
    //
    __declspec( dllexport )
    USHORT GetChannelCount();


    // Returns the name of the channel with the specified channelIndex
    //
    __declspec( dllexport )
    void GetChannelName( USHORT channelIndex, /* out */char* channelName, long channelNameCapacity );


    // Returns the UDP port to be used by the specified channelName.
    //
    // GetUDPPort allocates a new UDP port, or returns an existing port number in use (if GetUDPPort has
    // been previously called with the same channelName)
    //
    __declspec( dllexport )
    USHORT GetUDPPort( const char* pchannelName );
}