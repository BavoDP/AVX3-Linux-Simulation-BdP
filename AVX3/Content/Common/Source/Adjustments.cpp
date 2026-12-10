/// Base class for managing Adjustments for the other classes in this Node.
///
/// @file   Adjustments.cpp
/// @date   07/08/2018
///

// Includes
#include "Adjustments.h"

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Utilities/CRC32.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::DataAccess;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

// Local Data
ErrorNo Adjustments::_status = ErrorNotInitialised;
NVFileSystem* Adjustments::_pfileSystem = nullptr;


// Class Implementation

void Adjustments::Init()
{
    // NOTE: There should be a NV File System available at this point!
    _TRACE_ASSERT_( FileSystemManager::NVFileSystem() != nullptr );
    _pfileSystem = FileSystemManager::NVFileSystem();
}


bool Adjustments::ItemValue( AdjustmentItemID itemID, uint8_t& value, AdjustmentsRecordID recordID /*=AdjustmentsRecordID::None*/ )
{
    AdjustmentItem* pitem = Instance().FindItem( recordID, itemID );
    if ( pitem != nullptr )
    {
        value = pitem->Value;
    }
    return ( pitem != nullptr );
}

void Adjustments::HandleNewVesselKeyDetected()
{
    // WIPE THE ADJUSTMENTS!!!
    // NOTE: This is called BEFORE the Trigger for 'NewNodeRecordLoaded' (see AVX3::Node::NewVesselKeyDetected()),
    // which is what Triggers the call to Adjustments<Owner/Backup/Cache>::Load().
    // So wiping here will cause the next reload from NV (on loading of the Node Record) to
    // fail and Adjustments will revert to defaults.
    if ( _pfileSystem != nullptr )
    {
        Trace::WriteLine( "%s: WIPING THE ADJUSTMENTS!!!", __FUNCTION__ );
        _pfileSystem->EraseDirectory( _NVDirectoryID );
    }
}


bool Adjustments::SyncItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
    HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t value )
{
    bool changed = false;
    AdjustmentItem* pitem = FindItem( recordID, itemID );
    if ( pitem != nullptr && AdjustmentValueIsValid( itemID, value ) )
    {
        changed = (pitem->Value != value);
        pitem->Value = value;
    }
    return changed;
}


uint8_t Adjustments::DetermineCRC( const AdjustmentsRecordHeader& record )
{
    CRC32 crc( &record.Generation, sizeof( AdjustmentsRecordHeader ) - offsetof( AdjustmentsRecordHeader, Generation )
                + (record.ItemCount * sizeof( AdjustmentItem )) );
    return crc.Hash8();
}

uint16_t Adjustments::DetermineCRC( const CachedAdjustmentsDataHeader& data )
{
    CRC32 crc( &data.ItemCount, sizeof( CachedAdjustmentsDataHeader ) - offsetof( CachedAdjustmentsDataHeader, ItemCount )
                + (data.ItemCount * sizeof( CachedAdjustmentItem )) );
    return crc.Hash16();
}

void Adjustments::UpdateCRC( AdjustmentsRecordHeader& record )
{
    record.RecordCRC = DetermineCRC( record );
}

void Adjustments::UpdateCRC( CachedAdjustmentsDataHeader& data )
{
    data.CacheCRC = DetermineCRC( data );
}


uint16_t Adjustments::NextGeneration( uint16_t generation )
{
    if ( ++generation == AdjustmentsRecordHeader::DefaultGeneration )
    {
        ++generation;
    }
    return generation;
}

uint16_t Adjustments::PreviousGeneration( uint16_t generation )
{
    if ( --generation == AdjustmentsRecordHeader::DefaultGeneration )
    {
        --generation;
    }
    return generation;
}

bool Adjustments::GenYIsNewerThanGenX( uint16_t genY, uint16_t genX )
{
    if ( genX == genY )
    {
        return false;
    }
    if ( genX == AdjustmentsRecordHeader::DefaultGeneration )
    {
        return true;
    }
    if ( genY == AdjustmentsRecordHeader::DefaultGeneration )
    {
        return false;
    }
    return (int16_t)(genY - genX) > 0;
}


File::FileID Adjustments::CreateFileID( AdjustmentsRecordID recordID )
{
    return ( HJ_FILEID_FROM_QUALIFIER( recordID ) );
}


bool Adjustments::ReadFile( AdjustmentsRecordHeader* pdata )
{
    _DEBUG_ASSERT_( pdata != nullptr );
    if ( pdata == nullptr )
    {
        return false;
    }
    File::FileID fileID = CreateFileID( pdata->RecordID );
    uint32_t fileSize = sizeof( AdjustmentsRecordHeader ) + (pdata->ItemCount * sizeof( AdjustmentItem ));

    return ReadFile( fileID, pdata, fileSize );
}

bool Adjustments::ReadFile( CachedAdjustmentsDataHeader* pdata )
{
    _DEBUG_ASSERT_( pdata != nullptr );
    if ( pdata == nullptr )
    {
        return false;
    }
    File::FileID fileID = CreateFileID( AdjustmentsRecordID::Cache );
    uint32_t fileSize = sizeof( CachedAdjustmentsDataHeader ) + (pdata->ItemCount * sizeof( CachedAdjustmentItem ));

    return ReadFile( fileID, pdata, fileSize );
}

bool Adjustments::SaveFile( const AdjustmentsRecordHeader* pdata )
{
    _DEBUG_ASSERT_( pdata != nullptr );
    if ( pdata == nullptr )
    {
        return false;
    }
    File::FileID fileID = CreateFileID( pdata->RecordID );
    uint32_t ndata = sizeof( AdjustmentsRecordHeader ) + ( pdata->ItemCount * sizeof( AdjustmentItem ) );

    Trace::WriteLineIf( _Trace, "%s: (ID 0x%08X; Gen %u)", __FUNCTION__, fileID.BaseValue(), pdata->Generation );
    return SaveFile( fileID, pdata, ndata );
}

bool Adjustments::SaveFile( const CachedAdjustmentsDataHeader* pdata )
{
    _DEBUG_ASSERT_( pdata != nullptr );
    if ( pdata == nullptr )
    {
        return false;
    }
    File::FileID fileID = CreateFileID( AdjustmentsRecordID::Cache );
    uint32_t ndata = sizeof( CachedAdjustmentsDataHeader ) + (pdata->ItemCount * sizeof( CachedAdjustmentItem ));

    Trace::WriteLineIf( _Trace, "%s: (ID 0x%08X)", __FUNCTION__, fileID );
    return SaveFile( fileID, pdata, ndata );
}


bool Adjustments::ReadFile( File::FileID fileID, void* pdata, uint32_t ndata )
{
    ErrorNo status = _pfileSystem->ReadFile( _NVDirectoryID, fileID, ndata, pdata, &ndata );
    if ( fileID == CreateFileID( AdjustmentsRecordID::Cache ) )
    {
        Trace::WriteLineIf( _Trace, "%s: (ID 0x%08X): %s", __FUNCTION__, fileID,
                                    (ErrorOK == status) || (ErrorTruncated == status) ? "SUCCESS" : "FAILURE" );
    }
    else
    {
        Trace::WriteLineIf( _Trace, "%s: (ID 0x%08X; Gen %u): %s", __FUNCTION__, fileID.BaseValue(),
                                    (static_cast<AdjustmentsRecordHeader*>(pdata))->Generation,
                                    (ErrorOK == status) || (ErrorTruncated == status) ? "SUCCESS" : "FAILURE" );
    }

    return (ErrorOK == status) || (ErrorTruncated == status);
}

bool Adjustments::SaveFile( File::FileID fileID, const void* pdata, uint32_t ndata )
{
    _DEBUG_ASSERT_( pdata != nullptr );
    if ( pdata == nullptr )
    {
        return false;
    }
    ErrorNo status = _pfileSystem->WriteFile( _NVDirectoryID, fileID, ndata, pdata );

    if ( status == ErrorNoEntry )
    {
        status = _pfileSystem->CreateFile( _NVDirectoryID, fileID, ndata, pdata );
    }

    if ( status != ErrorOK )
    {
        Trace::WriteLineIf( _Trace, "%s: Failed to Write or Create File (ID 0x%08X)", __FUNCTION__, fileID );

        // Do nothing, previous values are kept
    }
    return (status == ErrorOK);
}

} // namespace AVX3
