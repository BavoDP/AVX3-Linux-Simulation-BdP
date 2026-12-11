/// Linux implementation of an NVDriver.
/// This is achieved not by writing directly to some non-volatile storage
/// device, but by writing and reading to and from the file.
///

// Includes
#include "HJHAL/Extensions/LinuxNVDriver.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
// Defines

// Types

// External data

// Local data
namespace HamJet::Drivers
{

LinuxNVDriver::LinuxNVDriver( uint32_t capacity, const char* pfileName ) :
_capacity( capacity )
{
    if ( pfileName != nullptr )
    {
        _filename = strdup( pfileName );
        bool newFileCreated = false;
        // Create the file if it doesn't already exist
        int32_t fileDescriptor = OpenFile( O_WRONLY, true, &newFileCreated );
        if ( fileDescriptor < 0 )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage creation failed with Error %d for file %s", __FUNCTION__, errno, _filename );
            _status = ErrorNo::ErrorDevice;
        }
        else
        {   // Close the handle, we want to only open the file when we are writing or reading from it
            close( fileDescriptor );
            if ( newFileCreated )
            {
                HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: New storage file created", __FUNCTION__ );
                _status = ErrorNo::ErrorOK;
                // We want to start out with a fully 'erased' disk if we created a new file
                Erase( 0, _capacity );
            }
            else
            {
                HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Existing storage file opened", __FUNCTION__ );
                _status = ErrorNo::ErrorOK;
            }
        }
    }
}

uint32_t LinuxNVDriver::Erase( uint32_t address, uint32_t count )
{
    // 'Erase' bytes by setting them to the EraseValue (not deleting them)
    // We do this one byte at a time rather than wasting memory on an empty array
    // the size of the device
    uint32_t bytesErased = 0;
    int32_t fileDescriptor = OpenFile( O_WRONLY, false, nullptr );
    if ( fileDescriptor < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage file open failed with Error %d: %s", __FUNCTION__, errno, _filename );
    }
    else
    {
        // Make sure we don't write to more than our capacity
        if ( ( address + count ) > _capacity )
        {
            count = _capacity - address;
        }

        // Set the offset to the initial address
        // We only support 32 bit addressing
        int32_t seek = lseek( fileDescriptor, address, SEEK_SET );
        if ( seek < 0 )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage seek failed with Error %d: %s", __FUNCTION__, errno, _filename );
            _status = ErrorNo::ErrorDevice;
            return 0;
        }

        while ( bytesErased < count )
        {
            int32_t _bytesErased;
            // This is required to keep GCC happy: you can't take the address of a static const
            // given a value at declaration. Seems to work in RowleyGCC though.
            const uint8_t erase[1] = { EraseValue };
            _bytesErased = write( fileDescriptor, erase, 1 );
            if ( _bytesErased == 1 )
            {
                // Note: The file pointer is advanced automatically
                bytesErased += _bytesErased;
                _status = ErrorNo::ErrorOK;
            }
            else
            {
                // couldn't erase
                _status = ErrorNo::ErrorDevice;
                break;
            }
        }
        close( fileDescriptor );
    }
    return bytesErased;
}

uint32_t LinuxNVDriver::Write( uint32_t address, const uint8_t* pbuffer, uint32_t count )
{
    uint32_t bytesWritten = 0;
    int32_t fileDescriptor = OpenFile( O_WRONLY, false, nullptr );
    if ( fileDescriptor < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage file open failed with Error %d: %s", __FUNCTION__, errno, _filename );
        _status = ErrorNo::ErrorDevice;
    }
    else
    {
        // Make sure we don't write to more than our capacity
        if ( ( address + count ) > _capacity )
        {
            count = _capacity - address;
        }

        // Set the offset to the initial address
        // We only support 32 bit addressing
        int32_t seek = lseek( fileDescriptor, address, SEEK_SET );
        if ( seek < 0 )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage seek failed with Error %d: %s", __FUNCTION__, errno, _filename );
            _status = ErrorNo::ErrorDevice;
            return 0;
        }

        int32_t _bytesWritten;
        _bytesWritten = write( fileDescriptor, pbuffer, count );
        if (_bytesWritten < 0)
        {
            bytesWritten = 0;
            _status = ErrorNo::ErrorDevice;
        }
        else
        {
            bytesWritten = _bytesWritten;
            _status = ErrorNo::ErrorOK;
        }
        close( fileDescriptor );
    }
    return bytesWritten;
}

uint32_t LinuxNVDriver::Read( uint32_t address, uint8_t* pbuffer, uint32_t count )
{
    uint32_t bytesRead = 0;

    int32_t fileDescriptor = OpenFile( O_RDONLY, false, nullptr );
    if ( fileDescriptor < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage file open failed with Error %d: %s", __FUNCTION__, errno, _filename );
        _status = ErrorNo::ErrorDevice;
    }
    else
    {
        // Make sure we don't read from more than our capacity
        if ( ( address + count ) > _capacity )
        {
            count = _capacity - address;
        }

        // Set the offset to the initial address
        // We only support 32 bit addressing
        int32_t seek = lseek( fileDescriptor, address, SEEK_SET );
        if ( seek < 0 )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Non-Volatile storage seek failed with Error %d: %s", __FUNCTION__, errno, _filename );
            _status = ErrorNo::ErrorDevice;
            return 0;
        }

        int32_t _bytesRead;
        _bytesRead = read( fileDescriptor, pbuffer, count );
        if ( _bytesRead < 0)
        {
            bytesRead = 0;
            _status = ErrorNo::ErrorDevice;
        }
        else
        {
            bytesRead = _bytesRead;
            _status = ErrorNo::ErrorOK;
        }
        close( fileDescriptor );
    }
    return bytesRead;
}

bool LinuxNVDriver::Verify( uint32_t address, const uint8_t* pbuffer, uint32_t count )
{
    for ( uint32_t i = 0; i < count; i += _VerifyBufferSize )
    {
        uint32_t toRead = HamJet::RTE::Math::Min<uint32_t>( count - i, _VerifyBufferSize );
        // PENDING - A speed optimisation may be possible here by using two buffers
        // and verifying one buffer while the other is being read.
        uint32_t bytesRead = Read( address + i, _verifyBuffer, toRead );
        if ( bytesRead != toRead )
        {
            return false;
        }
        if ( memcmp( pbuffer + i, _verifyBuffer, bytesRead ) != 0 )
        {
            return false;
        }
    }
    return true;
}

bool LinuxNVDriver::CheckDevice()
{
    // Test opening the file for read and write access
    // Not using OpenFile to avoid OpenFile supporting O_RDWR.
    int32_t fileDescriptor = open( _filename, O_RDWR );
    if ( fileDescriptor < 0 )
    {
        _status = ErrorNo::ErrorDevice;
    }
    else
    {   
        // Close the handle, we want to only open the file when we are writing or reading from it
        close( fileDescriptor );
        _status = ErrorNo::ErrorOK;
    }

    return (_status == ErrorNo::ErrorOK );
}

// Equivalent to `mkdir -p` for all parent directories of a file path
bool createParentDirectories(const std::string& filePath, mode_t mode = 0755) {
    size_t pos = 0;

    // Find each '/' separator to create parent directories one by one
    while ((pos = filePath.find('/', pos)) != std::string::npos) {
        std::string subDir = filePath.substr(0, pos);
        pos++; // Move past the '/'

        // Skip empty substrings (e.g., leading '/' for absolute paths or '//')
        if (subDir.empty()) continue;

        if (mkdir(subDir.c_str(), mode) != 0) {
            // Ignore EEXIST (directory already exists); fail on actual errors
            if (errno != EEXIST) {
                //TODO Make this a trace
                //std::cerr << "mkdir failed for " << subDir << ": " << strerror(errno) << '\n';
                return false;
            }

            // Optional safety check: ensure the existing path is actually a directory
            struct stat st;
            if (stat(subDir.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) {
                //TODO MAKE this a trace
                //std::cerr << subDir << " exists but is not a directory\n";
                return false;
            }
        }
    }
    return true;
}


int32_t LinuxNVDriver::OpenFile( uint32_t desiredAccess, bool createIfNonExistent, bool* newFileCreated )
{
    // Create parent directories if they don't exist
    if (!createParentDirectories(_filename, 0755)) {
        return 1;
    }

    if ( createIfNonExistent )
    {
        if ( newFileCreated == nullptr )
        {
            // Should be checking if a new file was created (so it can be erased or not)
            _DEBUG_ASSERT_(false);
            return -1;
        }
        *newFileCreated = false;
    }
    // Only support O_WRONLY or O_RDONLY
    desiredAccess = ( desiredAccess & ( O_WRONLY | O_RDONLY ) );
    // Try open
    int32_t fileDescriptor = open(_filename, desiredAccess );
    if ( fileDescriptor < 0 && createIfNonExistent )
    {
        // Create a new file, giving the user read and write permissions
        fileDescriptor = open( _filename, (desiredAccess | O_CREAT ), ( S_IRUSR | S_IWUSR ));
        if (fileDescriptor >= 0)
        {
            *newFileCreated = true;
        }
    }
    return fileDescriptor;
}

}
