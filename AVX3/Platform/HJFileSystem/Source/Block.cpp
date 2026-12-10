/// A fixed size Block in HJFileSystem. A block holds many files. A file can only belong to one block.
/// Not currently power safe.
/// @file   Block.cpp
/// @date   16/08/2016
///

// Includes
#include "HJFileSystem/Block.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Utilities;
// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace DataAccess
{

Block::Block() :
    _dataIsValid( false )
{
    for ( BlockAddress i = 0; i < BlockCapacity; i++ )
    {
        _data.Data[i] = 0xFF;
    }
    _overflow = 0;
}

Block::Block( BlockHeader& header ) :
_header( header )
{
    for ( BlockAddress i = 0; i < BlockCapacity; i++ )
    {
        _data.Data[i] = 0xFF;
    }
    _data.DataCRC = CalculateCRC();
    _overflow = 0;
}

void Block::Wipe()
{
    for ( BlockAddress i = 0; i < BlockCapacity; i++ )
    {
        _data.Data[i] = 0x00;
    }
    // Keep in the same place, just wipe the data
    _header.Update( _header.BlockIndex(), 0 );
}

const BlockHeader& Block::Header() const
{
    return _header;
}

BlockHeader& Block::Header()
{
    return _header;
}

uint32_t Block::BlockIndex() const
{
    return _header.BlockIndex();
}

uint32_t Block::HeaderAddress() const
{
    return _header.Address();
}

uint32_t Block::DataAddress() const
{
    return HeaderAddress() + BlockHeader::HeaderSize;
}

bool Block::FileExists( const File& file ) const
{
    if ( !_dataIsValid )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    BlockAddress addr = Find( file.Key() );
    if ( addr == BlockCapacity )
    {
        // File doesn't exist in this block
        return false;
    }
    else
    {
        return true;
    }
}

ErrorNo Block::GetFile( File& file, bool getNext /*= false */ )
{
    bool truncated = false;
    if ( !_dataIsValid )
    {
        _DEBUG_ASSERT_( false );
        return ErrorNo::ErrorInvalid;
    }
    BlockAddress addr = (getNext == false) ? Find(file.Key()) : FindNext(file.Key());

    if ( addr == BlockCapacity )
    {
        // File doesn't exist in this block
        return ErrorNo::ErrorNoEntry;
    }
    BlockAddress maxFileSize = file.Header().DataLength;

    uint8_t* headerBytes = reinterpret_cast<uint8_t*>( &file.Header() );
    uint8_t* dataBytes = file.Data();
    for ( uint32_t i = 0; i < File::HeaderSize; i++ )
    {
        headerBytes[i] = _data.Data[addr + i];
    }
    // We support a file that has no place to store data as a means of reading only the header
    if ( dataBytes != nullptr )
    {
        uint16_t fileSize = file.Header().DataLength;
        if ( fileSize > maxFileSize )
        {
            truncated = true;
            fileSize = maxFileSize;
        }
        addr += File::HeaderSize;
        for ( uint32_t i = 0; i < fileSize; i++ )
        {
            dataBytes[i] = _data.Data[addr + i];
        }
    }
    if ( truncated )
    {
        return ErrorNo::ErrorTruncated;
    }
    else
    {
        return ErrorNo::ErrorOK;
    }
}

bool Block::Insert( Block* pinput, const File& file, bool& inserted, bool& overflow, uint32_t newIndex )
{
    inserted = false;
    overflow = false;
    bool firstFile = true;
    BlockAddress outputWrite = 0;
    const uint8_t* insertFileHeader = reinterpret_cast<const uint8_t*>( &file.Header() );
    const uint8_t* insertFileData = file.Data();
    uint64_t insertFileKey = file.Key();

    BlockAddress insertFileDataLength = file.Header().DataLength;

    if ( pinput == this )
    {
        // Can't copy from ourselves!
        _DEBUG_ASSERT_( false );
        _dataIsValid = false;
        return false;
    }
    if ( pinput == nullptr )
    {
        // New block: just copy in the file
        if ( outputWrite + File::HeaderSize + insertFileDataLength > BlockCapacity )
        {
            inserted = false;
        }
        else
        {
            outputWrite = CopyNewFile( insertFileKey, insertFileHeader, insertFileData, insertFileDataLength, outputWrite, &firstFile );
            inserted = true;
        }
    }
    else
    {
        // Copy the input block to this block, inserting or updating where required
        if ( pinput->BlockIndex() == newIndex )
        {
            // We can't write to the same block index as the input block
            // This operation if completed would violate copy on write power safety
            _DEBUG_ASSERT_( false );
            return false;
        }
        // Copy file by file from the input block into this block,
        // inserting the new/updated file where appropriate to maintain ascending file key order.
        // If the operation does not modify the block at all, return false to let the caller know
        // not to commit the block.
        // An Insert operation may fail and/or cause files after the file to insert to no longer belong
        // in this block. Setting the inserted and overflow flags allows the caller to handle these cases.
        // Attempting to Insert a file at the top of a block where this would result in overflow
        // is not allowed, as this may rapidly and unnecessarily increase fragmentation.

        bool allowOverflow = false;
        uint64_t inputFirstFileKey = File::FileKey( pinput->Header().FirstDirectory(), pinput->Header().FirstFileID() );
        if ( insertFileKey >= inputFirstFileKey )
        {
            allowOverflow = true;
        }

        // There's a special case for when an existing file is resized too large to fit so it is skipped
        // If this is the last file then we will think that this block hasn't been modified
        // (We got to the end without inserting, and the file to insert is too large)
        // We really need to write out this block without this file, otherwise we will duplicate it!
        bool skippedExisting = false;

        // Skip reading the CRC by counting it in the total size but then starting past it
        BlockAddress inputSize = pinput->Header().UsedSpace() + DataStart;
        BlockAddress inputRead = DataStart;
        const uint8_t* inputData = pinput->DataOut();
        if ( inputData == nullptr )
        {
            _DEBUG_ASSERT_( false );
            // Invalid input data
            // Give up right now
            _dataIsValid = false;
            return false;
        }
        // Main copy loop
        while ( inputRead < inputSize )
        {
            const File::FileHeader* existingFileHeader = reinterpret_cast<const File::FileHeader*>( inputData + inputRead );
            uint64_t existingFileKey = File::FileKey( existingFileHeader->Directory, existingFileHeader->File );
            BlockAddress existingFileTotalLength = File::HeaderSize + existingFileHeader->DataLength;

            if ( existingFileKey < insertFileKey )
            {
                // These should all go above our inserted file
                // They should also always fit because they were in the block to start with
                _DEBUG_ASSERT_( inserted == false );
                CopyExistingFile( existingFileKey, inputData, existingFileTotalLength, &outputWrite, &inputRead, &firstFile );
            }
            else if ( ( existingFileKey == insertFileKey ) )
            {
                // If the file key of the existing file is the same, overwrite it
                // Check if the new/updated file will fit in the space left. If not, don't insert
                // Anything past this file MUST overflow to maintain order
                // Skip the inputRead to the next file. Do this first as if we can't insert we want the overflow
                // to start after this overwritten file
                inputRead += existingFileTotalLength;
                if ( outputWrite + File::HeaderSize + insertFileDataLength > BlockCapacity )
                {
                    inserted = false;
                    skippedExisting = true;
                    break;
                }
                else
                {
                    outputWrite = CopyNewFile( insertFileKey, insertFileHeader, insertFileData, insertFileDataLength, outputWrite, &firstFile );
                    inserted = true;
                }
            }
            else
            {
                if ( inserted == false )
                {
                    if ( outputWrite + File::HeaderSize + insertFileDataLength > BlockCapacity )
                    {
                        // The file to insert won't fit in this block
                        inserted = false;
                        // end the copying loop here
                        break;
                    }
                    else
                    {
                        // Write the file in
                        outputWrite = CopyNewFile( insertFileKey, insertFileHeader, insertFileData, insertFileDataLength, outputWrite, &firstFile );
                        inserted = true;
                    }
                }
                else
                {
                    // Check if this file will fit in the space left. If not, stop
                    if ( ( outputWrite + existingFileTotalLength > BlockCapacity ) )
                    {
                        // end the copying loop here
                        break;
                    }
                    // Copy the rest
                    CopyExistingFile( existingFileKey, inputData, existingFileTotalLength, &outputWrite, &inputRead, &firstFile );
                }
            }
        }

        // Insert file at end if all data copied and not done already and we didn't skip inserting an existing file
        if ( ( inputRead == inputSize ) && ( inserted == false ) && ( skippedExisting == false ) )
        {
            if ( outputWrite + File::HeaderSize + insertFileDataLength > BlockCapacity )
            {
                inserted = false;
                // This block is just a carbon copy of the input block.
                // Do not commit it to storage
                _dataIsValid = false;
                return false;
            }
            else
            {
                // Write the file in
                outputWrite = CopyNewFile( insertFileKey, insertFileHeader, insertFileData, insertFileDataLength, outputWrite, &firstFile );
                inserted = true;
            }
        }

        // Check for overflow
        if ( inputRead < inputSize )
        {
            // Stopped copying at some point before we were done
            // if the file we've inserted isn't allowed to cause overflow quit and don't modify the block
            if ( allowOverflow )
            {
                overflow = true;
                // Set the overflow variable of the input Block to keep track of where the overflow starts
                pinput->_overflow = inputRead;
            }
            else
            {
                inserted = false;
                _dataIsValid = false;
                return false;
            }
        }
    }
    _header.Update( newIndex, outputWrite );
    // If we got here, we made a valid modification to the input block
    _dataIsValid = true;
    return true;
}

bool Block::Delete( Block& input, const File& file, uint32_t newIndex )
{
    return Delete( input, file.Header().Directory, file.Header().File, newIndex);
}

bool Block::Delete( Block& input, File::DirectoryID directory, uint32_t newIndex)
{
    return Delete(input, directory, File::FileID::None, newIndex);
}

bool Block::Delete( Block& input, File::DirectoryID directoryID, File::FileID fileID, uint32_t newIndex)
{
    bool firstFile = true;
    BlockAddress outputWrite = 0;

    // Skip reading the CRC by counting it in the total size but then starting past it
    BlockAddress inputSize = input.Header().UsedSpace() + DataStart;
    BlockAddress inputRead = DataStart;
    const uint8_t* inputData = input.DataOut();
    if ( inputData == nullptr )
    {
        _DEBUG_ASSERT_( false );
        // Invalid input data
        // Give up right now
        return false;
    }
    if ( input.BlockIndex() == newIndex )
    {
        // We can't write to the same block index as the input block
        // This operation if completed would violate copy on write power safety
        _DEBUG_ASSERT_( false );
        return false;
    }

    while ( inputRead < inputSize )
    {
        const File::FileHeader* existingFileHeader = reinterpret_cast<const File::FileHeader*>( inputData + inputRead );
        BlockAddress existingFileTotalLength = File::HeaderSize + existingFileHeader->DataLength;

        // Don't delete the file if it's in a different directory to the one we care about
        // or it isn't the fileID we want, unless fileID is None in which case we're deleting all files in the directory
        if ( ( directoryID != existingFileHeader->Directory ) ||
             ( ( fileID != File::FileID::None ) &&
               ( fileID != existingFileHeader->File ) ) )
        {
            uint64_t existingFileKey = File::FileKey( existingFileHeader->Directory, existingFileHeader->File );
            CopyExistingFile( existingFileKey, inputData, existingFileTotalLength, &outputWrite, &inputRead, &firstFile );
        }
        else
        {
            // Don't copy this file
            inputRead += existingFileTotalLength;
        }
    }

    _header.Update( newIndex, outputWrite );
    // If we've copied valid data then our data is valid
    _dataIsValid = true;
    // If we copied any data we need to write the block in
    // otherwise this whole block can be deleted
    return true;
}

bool Block::ProcessOverflow( Block& input, uint32_t newIndex )
{
    bool firstFile = false;
    BlockAddress outputWrite = 0;
    BlockAddress inputSize = input.Header().UsedSpace() + DataStart;
    BlockAddress inputRead = input._overflow;
    const uint8_t* inputData = input.DataOut();
    if ( inputData == nullptr )
    {
        _DEBUG_ASSERT_( false );
        // Invalid input data
        // Give up right now
        return false;
    }
    if ( input.BlockIndex() == newIndex )
    {
        // We can't write to the same block index as the input block
        // This operation if completed would violate copy on write power safety
        _DEBUG_ASSERT_( false );
        return false;
    }
    // This block may have already had a file inserted into it
    // Or it may be fresh.
    if ( _header.UsedSpace() == 0 )
    {
        // Fresh block - we need the first call to CopyExistingFile to set the firstFileId in the header
        firstFile = true;
        if ( _header.BlockIndex() == newIndex )
        {
            // We can't write a fresh block to the same block index as the current block index of this block
            _DEBUG_ASSERT_( false );
            return false;
        }
    }
    else
    {
        if ( _header.BlockIndex() != newIndex )
        {
            // There is already data in this Block which means somebody already called
            // Insert on a fresh Block, and we want to keep the index from that operation.
            // Alternatively someone is re-using a Block with a new index, desiring a fresh block but they haven't wiped it first.
            // Both of these situations is a coding error.
            _DEBUG_ASSERT_( false );
            return false;
        }
    }

    // We need to copy the input data in AFTER any data (if there is any)
    outputWrite = _header.UsedSpace();
    while ( inputRead < inputSize )
    {
        const File::FileHeader* existingFileHeader = reinterpret_cast<const File::FileHeader*>( inputData + inputRead );
        uint64_t existingFileKey = File::FileKey( existingFileHeader->Directory, existingFileHeader->File );
        BlockAddress existingFileTotalLength = File::HeaderSize + existingFileHeader->DataLength;
        // Check if this file will fit in the space left. If not, overflow
        if ( outputWrite + existingFileTotalLength > BlockCapacity )
        {
            // This file (and all files afterwards) are too large to fit in the block now
            // End this loop, we can't copy any more in
            break;
        }
        CopyExistingFile( existingFileKey, inputData, existingFileTotalLength, &outputWrite, &inputRead, &firstFile );
    }
    // Set the overflow address to where we got to.
    input._overflow = inputRead;
    // If we've copied valid data then our data is valid
    _dataIsValid = true;
    _header.Update( newIndex, outputWrite );
    // Return whether all the overflow has been handled
    return ( inputRead == inputSize );
}

bool Block::Append( Block& input, bool& overflow, uint32_t newIndex )
{
    bool firstFile = true;
    if ( _header.UsedSpace() != 0 )
    {
        // There are already files in here!
        firstFile = false;
    }
    bool appended = false;
    BlockAddress outputWrite = 0;
    BlockAddress inputSize = input.Header().UsedSpace() + DataStart;
    BlockAddress inputRead = input.DataStart;
    const uint8_t* inputData = input.DataOut();
    if ( inputData == nullptr )
    {
        _DEBUG_ASSERT_( false );
        // Invalid input data
        // Give up right now
        return false;
    }
    if ( input.BlockIndex() == newIndex )
    {
        // We can't write to the same block index as the input block
        // This operation if completed would violate copy on write power safety
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( input.BlockIndex() == BlockIndex() )
    {
        // We're trying to append to ourselves?
        // This is bad
        _DEBUG_ASSERT_( false );
        return false;
    }

    // Find the last file key of this block
    BlockAddress i = 0;
    uint64_t lastFileKey = File::FileKey( _header.FirstDirectory(), _header.FirstFileID() );
    while ( i < _header.UsedSpace() )
    {
        File::FileHeader* fheader = reinterpret_cast<File::FileHeader*>( _data.Data + i );
        lastFileKey = File::FileKey( fheader->Directory, fheader->File );
        i += ( File::HeaderSize + fheader->DataLength );
    }
    // This block MUST have a lower first file key than the input block
    // We need to copy the input data in AFTER any data
    outputWrite = _header.UsedSpace();
    while ( inputRead < inputSize )
    {
        const File::FileHeader* existingFileHeader = reinterpret_cast<const File::FileHeader*>( inputData + inputRead );
        uint64_t existingFileKey = File::FileKey( existingFileHeader->Directory, existingFileHeader->File );
        BlockAddress existingFileTotalLength = File::HeaderSize + existingFileHeader->DataLength;
        // Check if this file will fit in the space left. If not, overflow
        if ( outputWrite + existingFileTotalLength > BlockCapacity )
        {
            // This file (and all files afterwards) are too large to fit in the block now
            // End this loop, we can't copy any more in
            break;
        }
        if ( existingFileKey <= lastFileKey )
        {
            // This is really, really bad
            // Stop copying here
            _DEBUG_ASSERT_( false );
            break;
        }
        CopyExistingFile( existingFileKey, inputData, existingFileTotalLength, &outputWrite, &inputRead, &firstFile );
        appended = true;
    }
    // Set the overflow address to where we got to.
    if ( inputRead < inputSize )
    {
        overflow = true;
    }
    else
    {
        overflow = false;
    }
    input._overflow = inputRead;
    // If we've copied valid data then our data is valid
    _dataIsValid = true;
    _header.Update( newIndex, outputWrite );
    // Return whether any data from the input file was appended
    return appended;
}

uint8_t* Block::DataIn()
{
    // We're expecting some new data to come in so assume the worst
    _dataIsValid = false;
    // This pointer should just go straight into the read function
    return reinterpret_cast<uint8_t*>( &_data );
}

const uint8_t* Block::DataOut()
{
    if ( _dataIsValid )
    {
        // The header was valid when it came in, but may have been modified since
        _data.DataCRC = CalculateCRC();
        // This pointer should just go straight into the write function
        return reinterpret_cast<const uint8_t*>( &_data );
    }
    else
    {
        // The data wasn't valid when it came in, we're not going to validate invalid data by
        // putting a good CRC on it and letting it be written out!
        _DEBUG_ASSERT_( false );
        return nullptr;
    }
}

uint32_t Block::DataSize()
{
    return BlockDataSize;
}

bool Block::Validate()
{
    // The data is good and ready to use if the CRCs match
    _dataIsValid = ( _data.DataCRC == CalculateCRC() );

    return _dataIsValid;
}

uint32_t Block::CalculateCRC() const
{
    // CRC is over all the data following the DataCRC
    CRC32STM crc( reinterpret_cast<const uint8_t*>( &_data ), BlockDataSize, DataStart );
    return crc.Hash();
}

BlockAddress Block::CopyNewFile( uint64_t fileKey, const uint8_t* pheader, const uint8_t* pdata, BlockAddress datalength, BlockAddress startPos, bool* firstFile )
{
    BlockAddress write = startPos;
    for ( BlockAddress i = 0; i < ( File::HeaderSize ); i++ )
    {
        _data.Data[write++] = pheader[i];
    }
    for ( BlockAddress i = 0; i < ( datalength ); i++ )
    {
        if ( pdata == nullptr )
        {
            // This file has a size but no data
            // Reserve space (use 0x00 to contrast with 0xFF for unused space)
            _data.Data[write++] = 0x00;
        }
        else
        {
            _data.Data[write++] = pdata[i];
        }
    }
    if ( *firstFile )
    {
        _header.SetFirstFile( fileKey );
        *firstFile = false;
    }
    return write;
}

void Block::CopyExistingFile( uint64_t fileKey, const uint8_t* pinput, BlockAddress length, BlockAddress* writePos, BlockAddress* readPos, bool* firstFile )
{
    BlockAddress write = *writePos;
    BlockAddress readStart = *readPos;
    BlockAddress read = readStart;
    while ( read < ( readStart + length ) )
    {
        _data.Data[write++] = pinput[read++];
    }
    if ( *firstFile )
    {
        _header.SetFirstFile( fileKey );
        *firstFile = false;
    }
    *writePos = write;
    *readPos = read;
}

BlockAddress Block::Find( uint64_t fileKey ) const
{
    BlockAddress foundAt = BlockCapacity;
    BlockAddress i = 0;
    while ( i < _header.UsedSpace() )
    {
        const File::FileHeader* fheader = reinterpret_cast<const File::FileHeader*>( _data.Data + i );
        uint64_t existingFileKey = File::FileKey( fheader->Directory, fheader->File );
        if ( existingFileKey == fileKey )
        {
            foundAt = i;
            break;
        }
        i += ( File::HeaderSize + fheader->DataLength );
    }

    return foundAt;
}

BlockAddress Block::FindNext( uint64_t fileKey ) const
{
    BlockAddress foundAt = BlockCapacity;
    BlockAddress i = 0;
    while ( i < _header.UsedSpace() )
    {
        const File::FileHeader* fheader = reinterpret_cast<const File::FileHeader*>( _data.Data + i );
        uint64_t existingFileKey = File::FileKey( fheader->Directory, fheader->File );
        if ( existingFileKey > fileKey )
        {
            // This is the first file with key bigger than fileKey
            foundAt = i;
            break;
        }
        i += ( File::HeaderSize + fheader->DataLength );
    }

    return foundAt;
}

}
}
