/// Static class for managing all the FileSystems in use in this product.
///

// Includes
#include "HJFileSystem/FileSystemManager.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Types;
using namespace HamJet::Protocols;

using namespace HamJet::RTE::Diagnostics;


namespace HamJet {
namespace DataAccess
{

// Local Data
NVFileSystem FileSystemManager::_nvFileSystem;
bool FileSystemManager::_nvIsGo;
bool FileSystemManager::_nvIsEraseProtected;


// Class Implementation

void FileSystemManager::Init( HamJet::Drivers::NVDriver* pdriver,
                              HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTimeDiagnostic )
{
    if ( pdriver != nullptr )
    {
        _nvFileSystem.Init( pdriver, fileSaveTimeDiagnostic );
        _nvIsGo = true;
        // PENDING: Default to protected? Force the User to un-protect it?
        _nvIsEraseProtected = true;
    }
}

HamJet::DataAccess::NVFileSystem* FileSystemManager::NVFileSystem()
{
    if ( _nvIsGo )
    {
        return &_nvFileSystem;
    }
    return nullptr;
}

bool FileSystemManager::WriteOrCreateFile( File::DirectoryID directory, File::FileID fileID, uint32_t size, const void* pdata )
{
    if ( !_nvIsGo )
    {
        return false;
    }

    if ( ErrorNo result = _nvFileSystem.WriteFile( directory, fileID, size, pdata );
         result == ErrorOK )
    {
        return true;
    }
    else if ( ( result == ErrorNoEntry ) &&
              ( _nvFileSystem.CreateFile( directory, fileID, size, pdata ) == ErrorOK ) )
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool FileSystemManager::HandleNVEraseDirectoryCommand( const HJProtocol::NVEraseDirectoryParameterPairs& fields,
                                                       ISO11783Protocol::Address destinationAddress,
                                                       NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    // NV Erase Directory Commands MUST be to a specific address - can't be to 'Broadcast' or 'Null Address'
    if ( destinationAddress > ISO11783Protocol::AddressLast )
    {
        // DO NOT ACKNOWLEDGE! Simply ignore it and hope it goes away...
        return false;
    }

    // if ( OperatingConditionManager::OperatingCondition() != AVX3Types::OperatingCondition::NonParticipating )
    if ( _nvIsEraseProtected )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Number() < fields.MaxNumber() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        // All good! Do that thang...
        switch ( _nvFileSystem.EraseDirectory( fields.Directory.GetValue() ) )
        {
            case ErrorNo::ErrorOK:
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
                break;
            case ErrorNo::ErrorIllegal:
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                break;
            default:
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
                break;
        }
        Trace::WriteLine( "%s: %u => %s", __FUNCTION__, (uint8_t)fields.Directory.GetValue(), ToString( ack.PGNErrorCode ) );
    }
    // This is a Command - we ALWAYS send an Ack (unless it was broadcast)
    return true;
}

bool FileSystemManager::ReformatNVFileSystem()
{
    // NOTE: This should only be called for a AVX node if its operating condition is Non Participating
    // it is assumed that the caller of this function will check this first
    ErrorNo ret = _nvFileSystem.FormatFileSystem();
    Trace::WriteLine( "%s: %s", __FUNCTION__, ret == ErrorOK ? "OK!" : "FAIL :-(" );
    bool ok = ( ErrorNo::ErrorOK == ret );
    if ( ok )
    {
        // Notify
        FileSystemReformatted();
    }
    return ok;
}

bool FileSystemManager::ProcessNVFileRequest( const HamJet::Protocols::HJProtocol::NVFileParameterPairs& fields,
                                              HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack,
                                              uint8_t (&content)[HamJet::DataAccess::Block::BlockCapacity],
                                              HJProtocol::NVFile& msg)
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    // PENDING: consider operating condition and other access control restrictions
    //if ( OperatingConditionManager::OperatingCondition() != AVX3Types::OperatingCondition::NonParticipating )

    if ( !_nvIsGo )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Directory.IsRelevant() &&
              fields.File.IsRelevant() )
    {
        File::DirectoryID directoryID = fields.Directory.GetValue();
        File::FileID fileID = fields.File.GetValue();
        bool readNextFile = fields.ReadNextFile.IsRelevant() ? fields.ReadNextFile.GetValue() : false;
        bool readFirstFile = ( ( fileID == File::FileID::None ) && readNextFile );

        Trace::WriteLineIf( _Trace, "%s: %u : 0x%08X", __FUNCTION__, (uint8_t)directoryID, fileID.BaseValue() );
        if ( readFirstFile || _nvFileSystem.FileExists( directoryID, fileID ) )
        {
            uint32_t contentSize = 0;
            ErrorNo error = readNextFile
                            ? _nvFileSystem.ReadNextFile( directoryID, fileID, fileID, HamJet::DataAccess::Block::BlockCapacity, content, &contentSize )
                            : _nvFileSystem.ReadFile( directoryID, fileID, HamJet::DataAccess::Block::BlockCapacity, content, &contentSize );

            if ( error == ErrorNo::ErrorOK )
            {
                // Prepare message so it is ready to send
                msg.Directory = fields.Directory.GetValue();
                msg.ReadNextFile = false;
                msg.File = fileID;
                msg.Content.Set( content, contentSize );

                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            }
            else
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
            }
        }
        else
        {
            // File doesn't exist - we NACK with CurrentlyUnavailable
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
        }
    }
    else
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }

    return true;
}


}
}
// namespace HamJet::DataAccess
