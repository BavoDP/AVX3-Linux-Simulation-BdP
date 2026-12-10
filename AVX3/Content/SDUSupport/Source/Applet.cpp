/// A helper class for the Applet Runner.
/// Models a uPRAMApplet Image we have loaded from a file, plus all the extra data,
/// such as the Data Image to program.
///

#include "Applet.h"
#include "ImageLoader.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types::HJTypes;

Image::Image() :
    _pdata( nullptr ),
    _size( 0 ),
    _offset( 0 ),
    _bytesSent( 0 ),
    _knownGoodBytesSent( 0 ),
    _bytesWaitingToBeSent( 0 )
{}

Image::Image( uint8_t* pdata, uint32_t size ) :
    _pdata( pdata ),
    _size( size ),
    _offset( 0 ),
    _bytesSent( 0 ),
    _knownGoodBytesSent( 0 ),
    _bytesWaitingToBeSent( 0 )
{}

void Image::StartWritingFrom( uint32_t offset )
{
    _offset = offset;
    _bytesSent = 0;
    _knownGoodBytesSent = 0;
    _bytesWaitingToBeSent = 0;
}

bool Image::HasDataToSend() const
{
    return ( ( _pdata != nullptr ) &&
             ( ( _offset + _bytesSent ) < _size ) );
}

void Image::ConfirmPacked( uint16_t byteCount )
{
    // Note, strictly = and not += here as we may pack the same bytes multiple times
    // in the scenario where we fail to send them.
    _bytesWaitingToBeSent = byteCount;
}

void Image::ConfirmSent()
{
    _bytesSent += _bytesWaitingToBeSent;
    _bytesWaitingToBeSent = 0;
}

void Image::AddToCRC( HamJet::RTE::Utilities::CRC32STM& crc ) const
{
    crc.ComputeHash( _pdata, _offset + _bytesSent, _offset );
}

void Image::ConfirmKnownGood()
{
    _knownGoodBytesSent = _bytesSent;
}

void Image::RollBackToLastKnownGood()
{
    // Note that once the entire Image has been sent and is known good, _knownGoodBytesSent will always
    // be equal to _size, and it won't be rolled back after that point.
    _bytesSent = _knownGoodBytesSent;
}

bool Applet::Setup( AppletType appletType, HamJet::Types::HJTypes::uPType nodeuPType, uint8_t* pextraInfo,
                    uint8_t* pdataImage, uint32_t imageSize, uint16_t writeSize )
{
    Type = appletType;
    NodeuPType = nodeuPType;
    // The Applet Image will be loaded on the call to LoadApplet, but in-case that fails reset it to the default, invalid state here.
    AppletImage = Image();
    ExtraInfoImage = Image( pextraInfo, ExtraProgrammingInfoLength );
    DataImage = Image( pdataImage, imageSize );

    const char* pfileName = FindAppletFileName();
    if ( pfileName != nullptr )
    {
        if ( !LoadApplet( pfileName ) )
        {
            Trace::WriteLine( "Failed to load applet" );
        }
    }

    SetWriteSize( writeSize );

    return AppletImage.HasDataToSend();
}

void Applet::SetWriteSize( uint16_t writeSize )
{
    _writeSize = writeSize;
    _totalWriteSize = CalculateTotalWriteSize();
}

bool Applet::IsReady() const
{
    return ( ( Type != AppletType::Unknown ) &&
             ( NodeuPType != uPType::Unknown ) );
}

uint16_t Applet::TotalWriteSize() const
{
    return _totalWriteSize;
}

uint16_t Applet::BytesSent() const
{
    return AppletImage.BytesSent() +
           ExtraInfoImage.BytesSent() +
           DataImage.BytesSent();
}

uint16_t Applet::BytesWaitingToBeSent() const
{
    return AppletImage.BytesWaitingToBeSent() +
           ExtraInfoImage.BytesWaitingToBeSent() +
           DataImage.BytesWaitingToBeSent();
}

uint16_t Applet::RemainingBytes() const
{
    return TotalWriteSize() - BytesSent();
}

uint32_t Applet::GetCRCOfBytesSent() const
{
    HamJet::RTE::Utilities::CRC32STM crc;
    AppletImage.AddToCRC( crc );
    ExtraInfoImage.AddToCRC( crc );
    DataImage.AddToCRC( crc );
    return crc.Hash();
}

uint16_t Applet::CalculateTotalWriteSize() const
{
    // Ensure uint32_t maths to handle overflow
    uint32_t total = 0;
    total += AppletImage.Size();
    total += ExtraInfoImage.Size();
    // Note: The WriteSize is used here rather than the DataImage.Size(),
    // so our Total Size is what we're actually allowed to write rather than the entire DataImage.
    total += _writeSize;

    // STM32 CRC must be over multiple of 4 bytes, so here is where we
    // make sure that we always download some whole number of DWORDs
    total += total % 4;
    if ( total > UINT16_MAX )
    {
        total = 0;
    }
    return total;
}

const char* Applet::FindAppletFileName() const
{
    if ( Type == AppletType::CRC )
    {
        if ( NodeuPType == uPType::STM32F3xx )
        {
            return _STM32F3XXCRC;
        }
        else if ( NodeuPType == uPType::STM32F4xx )
        {
            return _STM32F4XXCRC;
        }
        else
        {
            // Applet not found
            return nullptr;
        }
    }
    else if ( Type == AppletType::EraseAndProgram )
    {
        if ( NodeuPType == uPType::STM32F3xx )
        {
            return _STM32F3XXProgram;
        }
        else if ( NodeuPType == uPType::STM32F4xx )
        {
            return _STM32F4XXProgram;
        }
        else
        {
            // Applet not found
            return nullptr;
        }
    }
    else
    {
        // Applet not found
        return nullptr;
    }
}

bool Applet::LoadApplet( const char* pfilename )
{
    // Allocate the storage here as we just need a place to load the file.
    // Nobody else needs to know about this storage, and we don't need to support multiple Applets
    // being loaded at once.
    // The AppletImage will always either take a pointer to this, or be left null.
    static uint8_t appletImageStorage[_MaximumAppletImageSize];
    bool success = false;

    FILE* pappletImageFile = nullptr;
    if ( ImageLoader::OpenImageFile( &pappletImageFile, pfilename ) )
    {
        if ( pappletImageFile != nullptr )
        {
            fseek( pappletImageFile, 0, SEEK_END );
            uint32_t imageFileSize = ftell( pappletImageFile );
            fseek( pappletImageFile, 0, SEEK_SET );
            if ( imageFileSize <= _MaximumAppletImageSize )
            {
                fread( appletImageStorage, sizeof( uint8_t ), imageFileSize, pappletImageFile );
                AppletImage = Image( appletImageStorage, imageFileSize );
                success = true;
            }
            else
            {
                Trace::WriteLine( "%s, applet image too big", __FUNCTION__ );
            }
            fclose( pappletImageFile );
        }
    }
    return success;
}
