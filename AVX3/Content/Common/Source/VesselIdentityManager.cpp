/// Handles commands to store, and requests to retrieve, Vessel Identity.
///
/// NOTE that this is a *static* class. So the Vessel Identifier/GUID support will disappear altogether if not required ('cos of Linker magic).
///

// Includes
#include "VesselIdentityManager.h"
#include "MembershipManager.h"

#include "HamRTime/Utilities/Jenkins96.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms;
using namespace HamJet::DataAccess;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

    FileSystem* VesselIdentityManager::_pfileSystem = nullptr;
    Key32 VesselIdentityManager::_vesselKeyCache = Key32::None;

    /// Initialise the class
    ///
    void VesselIdentityManager::Init( FileSystem& fileSystem )
    {
        _pfileSystem = &fileSystem;
    }


    Key32 VesselIdentityManager::VesselKey()
    {
        if ( _vesselKeyCache == Key32::None )
        {
            uint8_t storedFileMajorVersion = 0;
            uint8_t storedFileMinorVersion = 0;

            ErrorNo err = _pfileSystem->ReadFile( _NVDirectoryID, _NVVesselKeyFileID,
                                                  sizeof( _vesselKeyCache ), &_vesselKeyCache,
                                                  nullptr, &storedFileMajorVersion, &storedFileMinorVersion );
            if ( (err != ErrorOK) ||
                 // We only have one supported version right now
                 (storedFileMajorVersion != _NVFileMajorVersion) ||
                 (storedFileMinorVersion != _NVFileMinorVersion) )
            {
                _vesselKeyCache = Key32::None;
            }

            Trace::WriteLineIf( _Trace, "%s: Value = 0x%08X", __FUNCTION__, ( uint32_t )_vesselKeyCache );
        }
        return _vesselKeyCache;
    }

    bool VesselIdentityManager::SetVesselKey( Key32 value )
    {
        ErrorNo err = ErrorOK;

        if ( _vesselKeyCache != value )
        {
            _vesselKeyCache = value;
            if ( !_pfileSystem->FileExists( _NVDirectoryID, _NVVesselKeyFileID ) )
            {
                // The file doesn't already exist, so create it
                err = _pfileSystem->CreateFile( _NVDirectoryID, _NVVesselKeyFileID,
                                                sizeof( value ), &value,
                                                _NVFileMajorVersion, _NVFileMinorVersion );
            }
            else
            {
                // Update existing file
                err = _pfileSystem->WriteFile( _NVDirectoryID, _NVVesselKeyFileID,
                                               sizeof( value ), &value,
                                               _NVFileMajorVersion, _NVFileMinorVersion );
            }
        }
        Trace::WriteLine( "%s: Value = 0x%08X - %s", __FUNCTION__, value, (err == ErrorOK) ? "OK!" : "Error" );
        return ( err == ErrorOK );
    }


    bool VesselIdentityManager::VesselIdentifier( VesselGUID& value )
    {
        // Try and read the Vessel GUID
        uint8_t storedFileMajorVersion = 0;
        uint8_t storedFileMinorVersion = 0;

        ErrorNo err = _pfileSystem->ReadFile( _NVDirectoryID, _NVVesselIdentifierFileID,
                                              sizeof( VesselGUID ), &value,
                                              nullptr, &storedFileMajorVersion, &storedFileMinorVersion );
        // We only have one supported version right now
        if ( storedFileMajorVersion != _NVFileMajorVersion )
        {
            err = ErrorVersion;
        }

        Trace::PrintIf( _Trace, "%s: ", __FUNCTION__ );
        if ( ( err == ErrorOK ) && _Trace )
        {
            for ( char dataByte : value )
            {
                Trace::Print( "%c", dataByte );
            }
        }
        Trace::WriteLineIf( _Trace, ": %s", (err == ErrorOK) ? "OK!" : "Error" );

        return ( err == ErrorOK );
    }

    bool VesselIdentityManager::SetVesselIdentifier( const VesselGUID& value )
    {
        ErrorNo err;
        // Firstly we need to ERASE the ENTIRE 'PersistentVariables' Directory - Nothing should survive changing the Vessel Identifier...
        _vesselKeyCache = Key32::None;
        (void)_pfileSystem->EraseDirectory( _NVDirectoryID );
        // Try and store the Vessel GUID - we know the file doesn't already exist (we just deleted it), so create it
        err = _pfileSystem->CreateFile( _NVDirectoryID, _NVVesselIdentifierFileID,
                                        sizeof( VesselGUID ), value,
                                        _NVFileMajorVersion, _NVFileMinorVersion );

        Trace::Print( "%s: ==> ", __FUNCTION__ );
        for ( char dataByte : value )
        {
            Trace::Print( "%c", dataByte );
        }
        Trace::WriteLine( ": %s", (err == ErrorOK) ? "OK!" : "Error" );

        return ( err == ErrorOK );
    }


    bool VesselIdentityManager::ConvertGUIDToByteArray( const VesselGUID& value, VesselGUIDByteArray& result )
    {
        uint32_t temp;
        // GUIDs actually go into Byte Arrays as a packed struct of:
        //  uint32_t
        //  uint16_t
        //  uint16_t
        //  uint8_t[8]
        //
        // I.e.:
        //   01234567            8 9012      3 4567      8 90123456789012345
        //  "6fc637fc            - 993c      - 45d2      - b222-7b1b79bf7f4e"
        // { 0xfc,0x37,0xc6,0x6f,  0x3c,0x99,  0xd2,0x45,  0xb2, 0x22, 0x7b, 0x1b, 0x79, 0xbf, 0x7f, 0x4e };
        //     0    1    2    3     4    5     6    7     8     9    10    11    12    13    14    15
        if ( !StringHelper::ConvertToIntegerFromHex( &value[0], temp ) )
        {
            return false;
        }
        // Avoid type-punning issues with memcpy() - we know exactly what we're doing here...
        memcpy( &result[0], &temp, sizeof( uint32_t ) );

        if ( !StringHelper::ConvertToIntegerFromHex( &value[9], temp ) )
        {
            return false;
        }
        // Avoid type-punning issues with memcpy() - we know exactly what we're doing here...
        memcpy( &result[sizeof( uint32_t )], &temp, sizeof( uint16_t ) );

        if ( !StringHelper::ConvertToIntegerFromHex( &value[14], temp ) )
        {
            return false;
        }
        // Avoid type-punning issues with memcpy() - we know exactly what we're doing here...
        memcpy( &result[sizeof( uint32_t ) + sizeof( uint16_t )], &temp, sizeof( uint16_t ) );

        uint_fast8_t resultIndex = sizeof( uint32_t ) + sizeof( uint16_t ) + sizeof( uint16_t );
        if ( !StringHelper::ParseHexDigits( &value[19], temp, 0, UINT8_MAX, 2 ) )
        {
            return false;
        }
        result[resultIndex++] = (uint8_t)temp;

        if ( !StringHelper::ParseHexDigits( &value[21], temp, 0, UINT8_MAX, 2 ) )
        {
            return false;
        }
        result[resultIndex++] = (uint8_t)temp;

        for ( uint_fast8_t i = resultIndex; i < sizeof( VesselGUIDByteArray); i++ )
        {
            if ( !StringHelper::ParseHexDigits( &value[(i * 2) + 4], temp, 0, UINT8_MAX, 2 ) )
            {
                return false;
            }
            result[i] = (uint8_t)temp;
        }
        // Finally!!!
        return true;
    }

    Key32 VesselIdentityManager::ComputeVesselKeyFromVesselIdentifier()
    {
        // NOTE that Field Support GUARANTEES a non-"None" value for the Vessel Key - so by defaulting to None we are defaulting to 'No Match'
        Key32 keyFromGUID = Key32::None;

        if ( VesselGUID guid;
             VesselIdentifier( guid ) )
        {
            // If this fails, we have a bung GUID - and we will report 'No Match'
            if ( VesselGUIDByteArray bytes;
                 ConvertGUIDToByteArray( guid, bytes ) )
            {
                keyFromGUID = Jenkins96{ &bytes, sizeof( bytes ) }.Hash();
                // Field Support GUARANTEES a non-"None" value - so match that here...
                if ( keyFromGUID == Key32::None )
                {
                    keyFromGUID = Key32::Maximum;
                }
            }
        }

        return keyFromGUID;
    }

    void VesselIdentityManager::HandleDirectoryErased( File::DirectoryID directoryID )
    {
        if ( (directoryID == _NVDirectoryID) && (_vesselKeyCache != Key32::None) )
        {
            // We need to maintain this over Measurements being erased...
            // The file no longer exists! Re-create it...
            (void)_pfileSystem->CreateFile( _NVDirectoryID, _NVVesselKeyFileID,
                                            sizeof( _vesselKeyCache ), &_vesselKeyCache,
                                            _NVFileMajorVersion, _NVFileMinorVersion );
        }
    }

}
// namespace AVX3
