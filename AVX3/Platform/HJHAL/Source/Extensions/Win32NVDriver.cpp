/// Win32 implementation of an NVDriver.
/// Unlike most of the other Win32 drivers, this does
/// not connect to a HWEmulator or CANBusEmulator but rather
/// writes and reads from a file directly.
///

// Includes
#include "HJHAL/Extensions/Win32NVDriver.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/Directory.h"
#include "HamRTime/Math/Math.h"

// Defines

// Types

// External data

// Local data
using namespace HamJet::Drivers;

Win32NVDriver::Win32NVDriver( uint32_t capacity, const char* pfileName ) :
_capacity( capacity )
{
    if ( pfileName != nullptr )
    {
        _filename = _strdup( pfileName );

        // Create the directory for the file
        // If it already exists, no harm done
        HamJet::RTE::Utilities::Directory dir( _filename );
        if ( !dir.Exists() )
        {
            // directory creation failed, give up
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Non-Volatile storage folder creation failed for file %s", _filename );
            _status = ErrorNo::ErrorDevice;
        }
        else
        {
            // Create the file if it doesn't already exist
            HANDLE pfile = OpenFile( GENERIC_WRITE, true );
            // Get last error will tell us whether the file already existed or not
            uint32_t err = GetLastError();
            if ( pfile == INVALID_HANDLE_VALUE )
            {
                HamJet::RTE::Diagnostics::Trace::WriteLine( "Non-Volatile storage creation failed with Error %u for file %s", err, _filename );
                _status = ErrorNo::ErrorDevice;
            }
            else
            {   // Close the handle, we want to only open the file when we are writing or reading from it
                CloseHandle( pfile );
                if ( err == ERROR_ALREADY_EXISTS )
                {
                    HamJet::RTE::Diagnostics::Trace::WriteLine( "Existing storage file opened" );
                    _status = ErrorNo::ErrorOK;
                }
                else if ( err == 0 )
                {
                    HamJet::RTE::Diagnostics::Trace::WriteLine( "New storage file created" );
                    _status = ErrorNo::ErrorOK;
                    // We want to start out with a fully 'erased' disk if we created a new file
                    Erase( 0, _capacity );
                }
                else
                {
                    // pfile is valid but we have an error that suggests otherwise... we should never get here
                    _status = ErrorNo::ErrorInternal;
                    _DEBUG_ASSERT_( false );
                }
            }
        }
    }
}

uint32_t Win32NVDriver::Erase( uint32_t address, uint32_t count )
{
    // Reject invalid starts before subtraction. No-op requests leave the file and status alone.
    if ( ( address >= _capacity ) || ( count == 0 ) )
    {
        return 0;
    }
    // 'Erase' bytes by setting them to the EraseValue (not deleting them)
    // We do this one byte at a time rather than wasting memory on an empty array
    // the size of the device
    uint32_t bytesErased = 0;
    HANDLE pfile = OpenFile( GENERIC_WRITE, false );
    if ( pfile == INVALID_HANDLE_VALUE )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Erase: Non-Volatile storage file open failed with Error %u: %s", GetLastError(), _filename );
        _status = ErrorNo::ErrorDevice;
    }
    else
    {
        // The earlier guard established that address is less than capacity, so subtraction is safe.
        // Compare remaining capacity: address + count could overflow for a large count.
        if ( count > ( _capacity - address ) )
        {
            count = _capacity - address;
        }

        // Set the offset to the initial address
        // We only support 32 bit addressing
        SetFilePointer( pfile, address, NULL, FILE_BEGIN );

        while ( bytesErased < count )
        {
            DWORD _bytesErased;
            BOOL success;
            success = WriteFile( pfile, &EraseValue, 1, &_bytesErased, NULL );
            if ( success )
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
        CloseHandle( pfile );
    }
    return bytesErased;
}

uint32_t Win32NVDriver::Write( uint32_t address, const uint8_t* pbuffer, uint32_t count )
{
    // Reject invalid starts before subtraction. No-op requests leave the file and status alone.
    if ( ( address >= _capacity ) || ( count == 0 ) )
    {
        return 0;
    }
    uint32_t bytesWritten = 0;
    if ( pbuffer == nullptr )
    {
        // Invalid data, do nothing
    }
    else
    {
        HANDLE pfile = OpenFile( GENERIC_WRITE, false );
        if ( pfile == INVALID_HANDLE_VALUE )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Write: Non-Volatile storage file open failed with Error %u: %s", GetLastError(), _filename );
            _status = ErrorNo::ErrorDevice;
        }
        else
        {
            // The earlier guard established that address is less than capacity, so subtraction is safe.
            // Compare remaining capacity: address + count could overflow for a large count.
            if ( count > ( _capacity - address ) )
            {
                count = _capacity - address;
            }
            // Set the offset to the initial address
            // We only support 32 bit addressing
            SetFilePointer( pfile, address, NULL, FILE_BEGIN );

            DWORD _bytesWritten;
            BOOL success;
            success = WriteFile( pfile, pbuffer, count, &_bytesWritten, NULL );
            bytesWritten = _bytesWritten;
            CloseHandle( pfile );
            if ( success )
            {
                _status = ErrorNo::ErrorOK;
            }
            else
            {
                _status = ErrorNo::ErrorDevice;
            }
        }
    }
    return bytesWritten;
}

uint32_t Win32NVDriver::Read( uint32_t address, uint8_t* pbuffer, uint32_t count )
{
    // Reject invalid starts before subtraction. No-op requests leave the file and status alone.
    if ( ( address >= _capacity ) || ( count == 0 ) )
    {
        return 0;
    }
    uint32_t bytesRead = 0;
    if ( pbuffer == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return 0;
    }
    else
    {
        HANDLE pfile = OpenFile( GENERIC_READ, false );
        if ( pfile == INVALID_HANDLE_VALUE )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Read: Non-Volatile storage file open failed with Error %u: %s", GetLastError(), _filename );
            _status = ErrorNo::ErrorDevice;
        }
        else
        {
            // The earlier guard established that address is less than capacity, so subtraction is safe.
            // Compare remaining capacity: address + count could overflow for a large count.
            if ( count > ( _capacity - address ) )
            {
                count = _capacity - address;
            }

            // Set the offset to the initial address
            // We only support 32 bit addressing
            SetFilePointer( pfile, address, NULL, FILE_BEGIN );

            DWORD _bytesRead;
            BOOL success;
            success = ReadFile( pfile, pbuffer, count, &_bytesRead, NULL );
            bytesRead = _bytesRead;
            CloseHandle( pfile );
            if ( success )
            {
                _status = ErrorNo::ErrorOK;
            }
            else
            {
                _status = ErrorNo::ErrorDevice;
            }
        }
    }
    return bytesRead;
}

bool Win32NVDriver::Verify( uint32_t address, const uint8_t* pbuffer, uint32_t count )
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

bool Win32NVDriver::CheckDevice()
{
    // Test opening the file for read and write access
    HANDLE pfile = OpenFile( ( GENERIC_READ | GENERIC_WRITE ), false );
    // Get last error will tell us whether the file already existed or not
    uint32_t err = GetLastError();
    if ( pfile == INVALID_HANDLE_VALUE )
    {
        _status = ErrorNo::ErrorDevice;
    }
    else
    {   // Close the handle, we want to only open the file when we are writing or reading from it
        CloseHandle( pfile );
        _status = ErrorNo::ErrorOK;
    }

    return (_status == ErrorNo::ErrorOK );
}

HANDLE Win32NVDriver::OpenFile( DWORD desiredAccess, bool createIfNonExistent )
{
    // OPEN_EXISTING: If the specified file or device does not exist, the function fails and the last-error code is set to ERROR_FILE_NOT_FOUND (2).
    DWORD openType = OPEN_EXISTING;
    if ( createIfNonExistent )
    {
        // OPEN_ALWAYS: If the specified file exists, the function succeeds and the last - error code is set to ERROR_ALREADY_EXISTS( 183 ).
        // If the specified file does not exist and is a valid path to a writable location, the function creates a file and the last - error code is set to zero.
        openType = OPEN_ALWAYS;
    }

    // CreateFile with options:
    // _filename: obvious
    // desiredAccess: obvious
    // Read only for other processes
    // No Security Attributes
    // openType: as above
    // Normal File Attribute. Optimise caching for random access as we are emulating FRAM.
    // PENDING: If the application ends up doing mostly sequential reads FILE_FLAG_SEQUENTIAL_SCAN may be faster
    // No template file
    HANDLE pfile = CreateFile(
        _filename,
        desiredAccess,
        FILE_SHARE_READ,
        NULL,
        openType,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS,
        NULL
        );
    return pfile;
}