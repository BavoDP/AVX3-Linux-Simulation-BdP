/// Compute the SHA-256 Hash.
///
/// This Linux implementation uses a system call to sha256sum
///
/// @file   LinuxSHA256.h
/// @date   29/03/2017
///

// Includes
#include "HamRTime/Utilities/SHA256.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Macros.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

// Defines

// Types

// External data

// Local data

// Constant data
namespace HamJet {
namespace RTE {
namespace Utilities
{

SHA256::SHA256( const uint8_t* pdata, uint32_t length )
{
    // Initialise the whole hash to 0 rather than random numbers so it's obvious if hashing fails
    for (uint32_t i = 0; i < HashLength; i++ )
    {
        _hash[i] = 0x00;
    }
    // We need to copy the input here to maintain the same behaviour as other implementations
    // regarding truncating.
    uint8_t dataCopy[MaximumDataLength + 1];
    uint32_t hashableLength = length;
    if ( hashableLength > MaximumDataLength )
    {
        hashableLength = MaximumDataLength;
    }
    for ( uint32_t i = 0; i < hashableLength; i++ )
    {
        dataCopy[i] = pdata[i];
    }
    // As we want to be able to paste this into our command, we need to make sure the last character is set to '\0'
    dataCopy[hashableLength] = '\0';
    const char tempFileName[] = "/tmp/hj/hash";
    // The command text without any extra dynamic content. Just used for buffer sizing.
    const char staticCommandText[] = "echo -n \"\" | sha256sum > ";
    // The overhead of the command (everything except the data itself), not including terminating '\0'.
    const uint32_t commandOverhead = NUM_ELEMS( staticCommandText ) - 1 + NUM_ELEMS( tempFileName ) - 1;

    // +1 for terminating '\0'.
    const uint32_t commandBufferLength = MaximumDataLength + commandOverhead + 1;
    char commandBuffer[commandBufferLength];
    // The digest will use 2 characters per byte
    char digestBuffer[HashLength * 2];

    snprintf( commandBuffer, commandBufferLength, "echo -n \"%s\" | sha256sum > %s", dataCopy, tempFileName );
    system( commandBuffer );

    int32_t fileDescriptor = open(tempFileName, O_RDONLY );
    if ( fileDescriptor < 0 )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        int32_t _bytesRead;
        _bytesRead = read( fileDescriptor, digestBuffer, HashLength * 2 );
        if ( _bytesRead < 0)
        {
            _DEBUG_ASSERT_( false );
        }
        else
        {
            // Got the raw digest string, convert into bytes for the hash
            // Each byte is two hex nibbles + a null terminator
            uint8_t charsPerByte = 3;
            char byte[charsPerByte];
            for ( uint32_t i = 0; i < HashLength * 2; i += 2 )
            {
                snprintf(byte, charsPerByte, "%c%c", digestBuffer[i], digestBuffer[i + 1]);
                uint8_t byteValue = 0x00;
                sscanf(byte, "%02hhX", &byteValue);
                _hash[i/2] = byteValue;
            }
        }
        close( fileDescriptor );
        remove( tempFileName );
    }
}

} // namespace Utilities
} // namespace RTE
} // namespace HamJet
