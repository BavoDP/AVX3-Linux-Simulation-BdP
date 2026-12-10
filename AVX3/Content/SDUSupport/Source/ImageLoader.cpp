/// Static class for scanning and loading the images for programming
///

// Includes
#include <cstring>
#include "ImageLoader.h"
#include "HJDataUtilities/Convert.h"

#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/BigEndianUnpacker.h"

#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Utilities/IntelHexDecoder.h"
#include "HamRTime/Utilities/Directory.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Characteristics::Identity;

// Using this namespace simply because uPInternalFlashLayout lives in HJHAL.
// Putting this comment here to clarify that we are not using any drivers in this class!
using namespace HamJet::Drivers;


// Class Implementation

uint8_t ImageLoader::_internalFlashData[_InternalFlashDataCapacity] = { 0xFF };
ImageLoader::ScanningState ImageLoader::_scanningState = ImageLoader::ScanningState::Inactive;

ImageLoader::ImageLookupTable ImageLoader::_imageTable;

PercentageShort ImageLoader::ScanningProgress()
{
    PercentageShort percentage;
    switch ( _scanningState )
    {
    case AVX3::ImageLoader::ScanningState::ScanningImages:
        // PENDING: Fake progress! Adam to define HMI.
        percentage = Convert::ConstantTo<PercentageShort>( 10 );
        break;
    case AVX3::ImageLoader::ScanningState::Ready:
        percentage = PercentageShort::OK;
        break;
    case AVX3::ImageLoader::ScanningState::Inactive:
    case AVX3::ImageLoader::ScanningState::Error:
    default:
        percentage = PercentageShort::Error;
        break;
    }
    return percentage;
}

void ImageLoader::ScanImages()
{
    _scanningState = ScanningState::ScanningImages;

    Trace::WriteLine( __FUNCTION__ );
    bool success = true;
    _imageTable.Clear();

    // Find all hex files!
    {
        ImageInfo imageData;
        while ( Directory::IGetNextFileName( ImageLoaderConfiguration::ImageDirectoryPath, _ImageFileExtension, imageData.FileName ) )
        {
            _imageTable.Add( imageData );
            memset( imageData.FileName, '\0', MaxImageFileNameLength );
        }

        if ( _imageTable.Count() == 0 )
        {
            Trace::WriteLine( "No hex files in %s", ImageLoaderConfiguration::ImageDirectoryPath );
            success = false;
        }
    }

    // Read image headers
    for ( uint_fast8_t i = 0; success && ( i < _imageTable.Count() ); i++ )
    {
        FILE* phexImageFile = nullptr;
        if ( OpenImageFile( &phexImageFile, _imageTable.Item( i )->FileName ) )
        {
            if ( phexImageFile != nullptr )
            {
                // One extra space to include the null terminator
                char lineBuffer[IntelHexDecoder::MaximumRawDataLineLength + 1] = { '\0' };
                IntelHexDecoder decoder;

                // Pack data into a CodeBlockHeader
                uint8_t codeBlockHeaderData[ sizeof( CodeBlockHeader ) ] = { '\0' };
                Packer packer( codeBlockHeaderData, sizeof( CodeBlockHeader ) );

                // Read until we have enough data.
                while ( success &&
                        ( fgets( lineBuffer, sizeof( lineBuffer ), phexImageFile ) != nullptr ) &&
                        ( packer.Size() < sizeof( CodeBlockHeader ) ) )
                {
                    success &= decoder.DecodeLine( lineBuffer, StringHelper::Length( lineBuffer ) );
                    if ( success &&
                         decoder.DecodedData.RecordType == IntelHexDecoder::StandardRecordType::Data )
                    {
                        packer.AddRange( decoder.DecodedData.Data, Min( (uint32_t) decoder.DecodedData.ByteCount,
                                                                        ( sizeof( CodeBlockHeader ) - packer.Size() ) ) );
                    }
                }

                // Record the important bits
                CodeBlockHeader* pheader;
                pheader = reinterpret_cast< CodeBlockHeader* >( &codeBlockHeaderData );
                if ( pheader != nullptr )
                {
                    _imageTable.Item(i)->AppType = ( AVX3Types::AppType )pheader->AppType;
                    for ( uint_fast8_t n = 0; n < MAX_APP_COMPATIBILITY_ENTRIES; n++ )
                    {
                        _imageTable.Item(i)->EnvironmentCompatibility[n] = ( AVX3Types::EnvironmentDescriptor )pheader->EnvironmentCompatibility[n];
                    }
                }
                else
                {
                    Trace::WriteLine( "The starting data cannot be read as CodeBlockHeader!" );
                    success = false;
                }

                // Done with this file for now. Close.
                fclose( phexImageFile );
            }
            else
            {
                Trace::WriteLine( "Failed to read image file." );
                success = false;
            }
        }
        else
        {
            Trace::WriteLine( "Failed to open image file: %s", _imageTable.Item( i )->FileName );
            success = false;
        }
    }

    _scanningState = success ? ScanningState::Ready : ScanningState::Error;
}

bool ImageLoader::FindAndPrepareMatchingImage( HJTypes::uPType nodeuPType,
                                               AVX3Types::AppType nodeAppType,
                                               AVX3Types::EnvironmentDescriptor nodeEnvironmentDescriptor,
                                               ImageData& imageData )
{
    if ( _scanningState != ScanningState::Ready )
    {
        // Images have not been scanned yet!
        return false;
    }

    bool success = false;
    // PENDING: Do we flag error if there are more than one matching image???
    // For now just find the first matching one.
    ImageInfo* pimageInfo = _imageTable.Find( MatchByNodeAppTypeAndEnvironmentDescriptor,
                                              nodeAppType, nodeEnvironmentDescriptor );
    if ( pimageInfo != nullptr )
    {
        Trace::WriteLine( "Found matching image: %s", pimageInfo->FileName );
        // Read in the image!
        if ( PrepareImage( pimageInfo->FileName, nodeuPType, imageData ) )
        {
            // YES!
            success = true;
        }
        else
        {
            // Failed.
            Trace::WriteLine( "Failed to prepare image!" );
        }
    }
    else
    {
        // Matching image not found!
        Trace::WriteLine( "No matching image found!" );
    }
    return success;
}

bool ImageLoader::OpenImageFile( FILE** pimageFile, const char* pimageFileName )
{
    // Construct full image path.
    char imagePath[_MaximumFullImagePath] = { '\0' };
    StringHelper::Copy( imagePath, _MaximumFullImagePath, ImageLoaderConfiguration::ImageDirectoryPath );
    StringHelper::Concatenate( imagePath, _MaximumFullImagePath, pimageFileName );
    *pimageFile = fopen( imagePath, "rb" );
    return ( *pimageFile != nullptr );
}

bool ImageLoader::PrepareImage( const char* pimageFileName, HJTypes::uPType nodeuPType, ImageData& imageData )
{
    Trace::WriteLine( __FUNCTION__ );
    bool success = true;

    // Clear out the residual data
    memset( _internalFlashData, 0xFF, _InternalFlashDataCapacity );

    FILE* phexImageFile = nullptr;
    if ( OpenImageFile( &phexImageFile, pimageFileName ) )
    {
        if ( phexImageFile != nullptr )
        {
            // One extra space to include the null terminator
            char lineBuffer[IntelHexDecoder::MaximumRawDataLineLength + 1] = { '\0' };
            IntelHexDecoder decoder;

            // Address high is the top 16 bits of the 32-bit address.
            uint32_t addressHigh = 0x00000000u;
            uint32_t dataCount = 0u;

            // Get the start address of the internal flash and we will use this later.
            uint32_t flashStartAddress = 0x00000000u;
            success &= uPInternalFlashLayout::FlashStartAddress( nodeuPType, flashStartAddress );

            // Read to the end
            bool fileIsComplete = false;
            while ( success && ( fgets( lineBuffer, sizeof( lineBuffer ), phexImageFile ) != nullptr ) )
            {
                if ( decoder.DecodeLine( lineBuffer, StringHelper::Length( lineBuffer ) ) )
                {
                    switch ( decoder.DecodedData.RecordType )
                    {
                        case IntelHexDecoder::StandardRecordType::Data:
                            {
                                uint32_t address32 = addressHigh + decoder.DecodedData.Address;

                                // Set the start address if this is our first data
                                if ( dataCount == 0 )
                                {
                                    imageData.StartAddress = address32;
                                    Trace::WriteLine( "Start address is: %08X", imageData.StartAddress );

                                    // Pad the empty page space before the data
                                    uint32_t offsetInPage = 0x00000000u;
                                    if ( uPInternalFlashLayout::CalculateOffset( nodeuPType, imageData.StartAddress, offsetInPage ) )
                                    {
                                        // No need to actually set the padding to 0xFF as it is the default value.
                                        // Instead we just move the pointer!
                                        imageData.StartAddress -= offsetInPage;
                                        Trace::WriteLine( "Page start address is: %08X", imageData.StartAddress );

                                        // Now we know where the page starts. Point the data to the correct place
                                        imageData.pData = _internalFlashData + ( imageData.StartAddress - flashStartAddress );
                                    }
                                    else
                                    {
                                        // Failed to calculate the start offset!
                                        success = false;
                                    }
                                }

                                if ( address32 >= flashStartAddress )
                                {
                                    // Store the data
                                    uint32_t dataIndex = address32 - flashStartAddress;
                                    // Check overflow
                                    if ( ( dataIndex + decoder.DecodedData.ByteCount ) < _InternalFlashDataCapacity )
                                    {
                                        memcpy( _internalFlashData + dataIndex, decoder.DecodedData.Data, decoder.DecodedData.ByteCount );
                                        dataCount += decoder.DecodedData.ByteCount;
                                    }
                                    else
                                    {
                                        // Image data buffer is full!
                                        success = false;
                                    }
                                }
                                else
                                {
                                    // Invalid address!
                                    success = false;
                                }
                            }
                            break;
                        case IntelHexDecoder::StandardRecordType::ExtenedLinearAddress:
                            {
                                BigEndianUnpacker unpacker( decoder.DecodedData.Data, decoder.DecodedData.ByteCount );
                                addressHigh = ( unpacker.GetUInt16() << 16 );
                            }
                            break;
                        case IntelHexDecoder::StandardRecordType::EndOfFile:
                            // File is not complete without this at the end!
                            fileIsComplete = true;

                            // Pad the image out to the nearest 4-byte boundary for the CRC
                            // We don't actually need to pad the data with 0xFF here. Just extend the data count.
                            dataCount += dataCount % 4;
                            Trace::WriteLine( "Data count: %u", dataCount );

                            imageData.DataCount = dataCount;

                            break;
                        case IntelHexDecoder::StandardRecordType::StartLinearAddress:
                            // Ignore.
                            break;
                        default:
                            // Other cases. Unsupported!
                            success = false;
                            break;
                    }
                }
                else
                {
                    // Failed decoding!
                    success = false;
                }
            }
            success &= fileIsComplete;

            // Done with this file. Close.
            fclose( phexImageFile );
        }
        else
        {
            Trace::WriteLine( "Failed to read image file." );
            success = false;
        }
    }
    else
    {
        Trace::WriteLine( "Failed to open image file: %s", pimageFileName );
        success = false;
    }

    return success;
}

bool ImageLoader::MatchByNodeAppTypeAndEnvironmentDescriptor( const ImageInfo& item, const AVX3Types::AppType & targetAppType,
                                                                                     const AVX3Types::EnvironmentDescriptor & targetDescriptor )
{
    bool compatible = false;
    for ( auto& entry : item.EnvironmentCompatibility )
    {
        if ( entry == targetDescriptor )
        {
            compatible = true;
        }
    }
    return ( compatible && ( item.AppType == targetAppType ) );
}
