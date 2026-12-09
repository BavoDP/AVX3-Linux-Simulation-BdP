/// Compute the SHA-256 Hash.
///
/// This Win32 implementation uses the Win32 bcrypt library
///
/// @file   Win32SHA256.h
/// @date   29/03/2017
///

// Includes
#include <stdint.h>

#include "HamRTime/Utilities/SHA256.h"

#define WIN32_NO_STATUS 
#include <windows.h> 
#undef WIN32_NO_STATUS 

#include <winternl.h> 
#include <ntstatus.h> 
#include <winerror.h> 
#include <bcrypt.h> 
#include <sal.h> 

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
    NTSTATUS    Status;
    BCRYPT_ALG_HANDLE   algorithmHandle = nullptr;
    BCRYPT_HASH_HANDLE  hashHandle = nullptr;

    /// Fix the length to be no greater than the maximum
    uint32_t hashableLength = length;
    if ( hashableLength > MaximumDataLength )
    {
        hashableLength = MaximumDataLength;
    }

    // Get the Algorithm
    Status = BCryptOpenAlgorithmProvider(
        &algorithmHandle,                 // Alg Handle pointer 
        BCRYPT_SHA256_ALGORITHM,    // Cryptographic Algorithm name (null terminated unicode string) 
        nullptr,                       // Provider name; if null, the default provider is loaded 
        0 );                        // Flags
    if ( NT_SUCCESS( Status ) )
    {
        // Get the Hash function
        Status = BCryptCreateHash(
            algorithmHandle,                  // Handle to an algorithm provider                  
            &hashHandle,                // A pointer to a hash handle - can be a hash or hmac object 
            nullptr,                       // Pointer to the buffer that recieves the hash/hmac object 
            0,                          // Size of the buffer in bytes 
            nullptr,                       // A pointer to a key to use for the hash or MAC 
            0,                          // Size of the key in bytes 
            0 );                         // Flags 
        if ( NT_SUCCESS( Status ) )
        {
            // Input the data to hash
            Status = BCryptHashData(
                hashHandle,                 // Handle to the hash or MAC object 
                (PBYTE)pdata,             // A pointer to a buffer that contains the data to hash 
                hashableLength,                   // Size of the buffer in bytes 
                0 );                         // Flags 
            if ( NT_SUCCESS( Status ) )
            {
                // Calculate the hash and store in _hash
                Status = BCryptFinishHash(
                    hashHandle,                 // Handle to the hash or MAC object 
                    _hash,                       // A pointer to a buffer that receives the hash or MAC value 
                    HashLength,                 // Size of the buffer in bytes 
                    0 );                         // Flags 
                if ( NT_SUCCESS( Status ) )
                {
                    Status = STATUS_SUCCESS;
                }
            }
        }
    }

    if ( nullptr != hashHandle )
    {
        BCryptDestroyHash( hashHandle );
    }

    if ( nullptr != algorithmHandle )
    {
        BCryptCloseAlgorithmProvider( algorithmHandle, 0 );
    }
}

} // namespace Utilities
} // namespace RTE
} // namespace HamJet
