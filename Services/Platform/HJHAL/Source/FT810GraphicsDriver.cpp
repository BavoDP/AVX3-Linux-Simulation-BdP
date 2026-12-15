/// Driver for a FT810 Graphics chip, connected to a NV3035C *OR* ST7272A driving a 320x240 LCD
///

#include "HJHAL/FT810GraphicsDriver.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/Packer.h"
#include "HamRTime/Math/Math.h"

#include "HamRTime/Diagnostics/Debug.h"
// StringHelper is only used in _DEBUG_ASSERT_() calls...
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;


enum FT8XXOpCode : uint8_t
{
    MemoryRead = 0x00,
    MemoryWrite = 0x80,
    HostCommand = 0x40,
};

// Helpers for formating up the FT810 DL items
// These names match those used in the FT81x Series Programmers Guide (Excluding the FT81XCmd prefix)
// https://brtchip.com/wp-content/uploads/Support/Documentation/Programming_Guides/ICs/EVE/FT81X_Series_Programmer_Guide.pdf
//
constexpr uint32_t FT81XCmdClearColorRGB( uint8_t red, uint8_t green, uint8_t blue )
{
    return ( ( 2 << 24 ) | ( ( red & 0xFF ) << 16 ) | ( ( green & 0xFF ) << 8 ) | ( ( blue & 0xFF ) << 0 ) );
}
constexpr uint32_t FT81XCmdColorRGB( uint8_t red, uint8_t green, uint8_t blue )
{
    return ( ( 4 << 24 ) | ( ( red & 0xFF ) << 16 ) | ( ( green & 0xFF ) << 8 ) | ( ( blue & 0xFF ) << 0 ) );
}
constexpr uint32_t FT81XCmdClear( uint8_t c, uint8_t s, uint8_t t )
{
    return ( ( 38 << 24 ) | ( ( c & 0x01 ) << 2 ) | ( ( s & 0x01 ) << 1 ) | ( ( t & 0x01 ) << 0 ) );
}
constexpr uint32_t FT81XCmdLineWidth( uint16_t width )
{
    return ( ( 0x0E << 24 ) | ( ( width & 0x0FFF ) << 0 ) );
}
constexpr uint32_t FT81XCmdPointSize( uint16_t size )
{
    return ( ( 0x0D << 24 ) | ( ( size & 0x1FFF ) << 0 ) );
}
constexpr uint32_t FT81XCmdVertEx2II( int16_t x, int16_t y, uint8_t handle = 0, uint8_t cell = 0 )
{
    return ( ( 2 << 30 ) | ( ( x & 0x1FF ) << 21 ) | ( ( y & 0x1FF ) << 12 ) | ( ( handle & 0x1F ) << 7 ) | ( ( cell & 0x7F ) << 0 ) );
}
constexpr uint32_t FT81XCmdVertEx2F( int16_t x, int16_t y )
{
    return ( ( 1 << 30 ) | ( ( x & 0x7FFF ) << 15 ) | ( ( y & 0x7FFF ) << 0 ) );
}

enum BitmapFormat : uint8_t
{
    ARGB1555 = 0,
    L1 = 1,
    RGB332 = 4,
    ARGB2 = 5,
    L2 = 17,
};
enum BitmapFilter : uint8_t
{
    Nearest = 0,
    Bilinear = 1
};
enum BitmapWrapMode : uint8_t
{
    Border = 0,
    Repeat = 1
};

constexpr uint32_t FT81XCmdBitmapSource( uint32_t address )
{
    return ( ( 1 << 24 ) | ( ( address & 0x3FFFFF ) ) );
}
constexpr uint32_t FT81XCmdBitmapLayout( BitmapFormat format, uint16_t lineStride, uint16_t height )
{
    return ( ( 0x07 << 24 ) | ( ( format & 0x1F ) << 19 ) | ( ( lineStride & 0x1FF ) << 9 ) | ( ( height & 0x1FF ) << 0 ) );
}
constexpr uint32_t FT81XCmdBitmapSize( BitmapFilter filter, BitmapWrapMode wrapX, BitmapWrapMode wrapY, uint16_t width, uint16_t height )
{
    return ( ( 0x08 << 24) | ( ( filter & 0x03) << 21 ) | ( ( wrapX && 0x01 ) << 20 ) | ( ( wrapY && 0x01 ) << 19 ) |
             ( ( width & 0x1FF ) << 9 ) | ( ( height & 0x1FF ) << 0 ) );
}

enum Primitive : uint8_t
{
    Bitmaps = 1,
    Points = 2,
    Lines = 3,
    Rects = 9,
};
constexpr uint32_t FT81XCmdBegin( Primitive prim )
{
    return ( ( 31 << 24 ) | ( ( prim & 0x0F ) << 0 ) );
}
constexpr uint32_t FT81XCmdDisplay()
{
    return 0;
}

// Coprocessor commands
constexpr uint32_t FT81XCmdDLStart = 0xFFFFFF00;
constexpr uint32_t FT81XCmdSwap = 0xFFFFFF01;
constexpr uint32_t FT81XCmdBGColor = 0xFFFFFF09;
constexpr uint32_t FT81XCmdFGColor = 0xFFFFFF0A;
constexpr uint32_t FT81XCmdText = 0xFFFFFF0C;
constexpr uint32_t FT81XCmdScrollbar = 0xFFFFFF11;
constexpr uint32_t FT81XCmdToggle = 0xFFFFFF12;
constexpr uint32_t FT81XCmdInflate = 0xFFFFFF22;
constexpr uint32_t FT81XCmdNumber = 0xFFFFFF2E;

// options
constexpr uint32_t FT81XOptFlat = 0x100;
constexpr uint32_t FT81XOptSigned = 0x100;
constexpr uint32_t FT81XOptCenterX = 0x200;
constexpr uint32_t FT81XOptCenterY = 0x400;
constexpr uint32_t FT81XOptCenter = FT81XOptCenterX | FT81XOptCenterY;
constexpr uint32_t FT81XOptRightX = 0x800;

// DLSWAP register values
constexpr uint32_t FT81XDLSwapFrame = 2;

// This array is intended to be indexed with `InitialisationSequenceSteps` - and the corresponding values are in `_InitialisationRegisterValues`
const uint32_t FT810GraphicsDriver::_InitialisationRegisterAddresses[] =
{
    // Initialisation Sequence
    // https://brtchip.com/wp-content/uploads/Support/Documentation/Programming_Guides/ICs/EVE/FT81X_Series_Programmer_Guide.pdf
    // Page 11. Section 2.3

    // Configure display registers
    FT810MemoryMapAddress::REG_VSIZE,
    FT810MemoryMapAddress::REG_HSIZE,
    FT810MemoryMapAddress::REG_HCYCLE,
    FT810MemoryMapAddress::REG_HOFFSET,
    FT810MemoryMapAddress::REG_HSYNC0,
    FT810MemoryMapAddress::REG_HSYNC1,
    FT810MemoryMapAddress::REG_VCYCLE,
    FT810MemoryMapAddress::REG_VOFFSET,
    FT810MemoryMapAddress::REG_VSYNC0,
    FT810MemoryMapAddress::REG_VSYNC1,
    // REG_SWIZZLE controls the arrangement of the output colour pins, to help the PCB route different LCD panel arrangements
    // https://brtchip.com/wp-content/uploads/Support/Documentation/Datasheets/ICs/EVE/DS_FT81x.pdf
    FT810MemoryMapAddress::REG_SWIZZLE,
    FT810MemoryMapAddress::REG_PCLK_POL,
    // Power-on default values used for:
    //  - REG_CSPREAD = 1 (Enabled)
    //  - REG_DITHER = 1 (Enabled)
    // Dithering enabled gives us 8 bit per channel colour depth, with only 6 signals (per channel) connected

    // Write first display list - Initial Black Screen background
    FT810MemoryMapAddress::RAM_DL + 0,
    FT810MemoryMapAddress::RAM_DL + 4,
    FT810MemoryMapAddress::RAM_DL + 8,
    // Display List swap
    FT810MemoryMapAddress::REG_DLSWAP,
    // After this display is visible on the LCD (or would be if the Backlight was on...)
    FT810MemoryMapAddress::REG_PCLK
};

// This array is intended to be indexed with `InitialisationSequenceSteps` - and MUST MATCH the corresponding addresses in `_InitialisationRegisterAddresses`
uint32_t FT810GraphicsDriver::_InitialisationRegisterValues[] =
{
    // REG_VSIZE - Will be read from Hardware Table - Reset Value = 0x110
    0x110uL,
    // REG_HSIZE - Will be read from Hardware Table - Reset Value = 0x1E0
    0x1E0uL,
    // REG_HCYCLE - Will be read from Hardware Table - Reset Value = 0x224
    0x224uL,
    // REG_HOFFSET - Will be read from Hardware Table - Reset Value = 0x2B
    0x2BuL,
    // REG_HSYNC0 - Will be read from Hardware Table - Reset Value = 0
    0uL,
    // REG_HSYNC1 - Will be read from Hardware Table - Reset Value = 0x029
    0x029uL,
    // REG_VCYCLE - Will be read from Hardware Table - Reset Value = 0x124
    0x124uL,
    // REG_VOFFSET - Will be read from Hardware Table - Reset Value = 0x00C
    0x00CuL,
    // REG_VSYNC0 - Will be read from Hardware Table - Reset Value = 0
    0uL,
    // REG_VSYNC1 - Will be read from Hardware Table - Reset Value = 0x00A
    0x00AuL,
    // REG_SWIZZLE - Will be read from Hardware Table - Reset Value = 0
    0uL,
    // REG_PCLK_POL - Will be read from Hardware Table - Reset Value = 0
    0uL,
    // RAM_DL + 0 - These values are hard-coded to set the initial Black Screen background
    FT81XCmdClearColorRGB( 0, 0, 0 ),
    // RAM_DL + 4
    FT81XCmdClear( 1, 1, 1 ),
    // RAM_DL + 8
    FT81XCmdDisplay(),
    // REG_DLSWAP
    FT81XDLSwapFrame,
    // REG_PCLK - Will be read from Hardware Table - Reset Value = 0
    0uL
};

// Delay before turning on Backlight is configurable for different Driver ICs
// NV3035 datasheet (7.1 Power-On Timing Sequence) specifies 8 VSD before turning on backlight => 8/55Hz = 145ms
uint32_t FT810GraphicsDriver::_initBacklightDelayInMs = 150;


FT810GraphicsDriver::FT810GraphicsDriver( SPIMasterDriver& spi,
                                          GPIODriver& ldEnPort, uint32_t ldEnPin,
                                          GPIODriver& csPort, uint32_t csPin,
                                          GPIODriver& pdPort, uint32_t pdPin ) :
    _spi( spi ),
    _csPort( csPort ), _csPin( csPin ),
    _pdPort( pdPort ), _pdPin( pdPin ),
    _spiWriteOperationCompleteCallback( this, &FT810GraphicsDriver::HandleSPIWriteOperationComplete ),
    _spiReadOperationCompleteCallback( this, &FT810GraphicsDriver::HandleSPIReadOperationComplete ),
    _spiCommandBufferWriteOperationCompleteCallback ( this, &FT810GraphicsDriver::HandleCommandBufferWriteOperationComplete ),
    _commandBufferWritePointer( 0 )
{
    // Enable SPI mux to FT810 so we can talk to it.
    // (ldEnPin = low for FT810 and high for LCD)
    // permanently set for FT810 as the LCD SPI bus switch (U5) is not fitted
    ldEnPort.Write( ldEnPin, false );

    // Power OFF (pdPin is active low)
    _pdPort.Write( pdPin, false );
    _driverStatus = DriverStatus::PoweredDown;

    _initialisationDelayTimer.Start( _TogglePowerWaitTimeInMs );

    // There is still a LOT of initialisation to do, but we can't do that before device is powered up,
    // which takes up to 20ms.
    // Init() needs to be called in order to execute the remaining initialisation sequence.
}

void FT810GraphicsDriver::Configure( const FT810ScreenConfiguration& config )
{
    static_assert( NUM_ELEMS( _InitialisationRegisterAddresses ) == NUM_ELEMS( _InitialisationRegisterValues ) );
    // The compiler will tell us if we have too many - but not if we have too few!
    static_assert( NUM_ELEMS( _InitialisationRegisterAddresses ) == InitialisationSequenceSteps::Count );

    _InitialisationRegisterValues[InitialisationSequenceSteps::VSIZE] = (uint32_t)config.LCDHeight;
    _InitialisationRegisterValues[InitialisationSequenceSteps::HSIZE] = (uint32_t)config.LCDWidth;
    _InitialisationRegisterValues[InitialisationSequenceSteps::HCYCLE] = (uint32_t)config.LCDHCycle;
    _InitialisationRegisterValues[InitialisationSequenceSteps::HOFFSET] = (uint32_t)config.LCDHOffset;
    _InitialisationRegisterValues[InitialisationSequenceSteps::HSYNC0] = (uint32_t)config.LCDHSync0;
    _InitialisationRegisterValues[InitialisationSequenceSteps::HSYNC1] = (uint32_t)config.LCDHsync1;
    _InitialisationRegisterValues[InitialisationSequenceSteps::VCYCLE] = (uint32_t)config.LCDVCycle;
    _InitialisationRegisterValues[InitialisationSequenceSteps::VOFFSET] = (uint32_t)config.LCDVOffset;
    _InitialisationRegisterValues[InitialisationSequenceSteps::VSYNC0] = (uint32_t)config.LCDVSync0;
    _InitialisationRegisterValues[InitialisationSequenceSteps::VSYNC1] = (uint32_t)config.LCDVSync1;
    _InitialisationRegisterValues[InitialisationSequenceSteps::SWIZZLE] = (uint32_t)config.LCDRGBSwizzle;
    _InitialisationRegisterValues[InitialisationSequenceSteps::PCLK_POL] = (uint32_t)config.LCDPixelClockPolarity;
    // Power-on default values used for:
    //  - REG_CSPREAD = 1 (Enabled)
    //  - REG_DITHER = 1 (Enabled)
    _InitialisationRegisterValues[InitialisationSequenceSteps::PCLK] = (uint32_t)config.LCDPixelClockDivider;

    _initBacklightDelayInMs = config.LCDBacklightOnDelay;
}


ErrorNo FT810GraphicsDriver::Status() const
{
    ErrorNo errorNo = ErrorNo::ErrorUnknown;
    switch ( _driverStatus )
    {
        case DriverStatus::PoweredDown:
        case DriverStatus::WaitingOnPowerUp:
        case DriverStatus::SendingActiveCommand:
        case DriverStatus::CheckingDeviceID:
        case DriverStatus::SendingInitialisationSequence:
        case DriverStatus::InitDelay:
            errorNo = ErrorNo::ErrorNotInitialised;
            break;

        case DriverStatus::Ready:
        case DriverStatus::WritingCommandBuffer:
            errorNo = ErrorNo::ErrorOK;
            break;

        case DriverStatus::Unknown:
        default:
            // Leave it as Unknown.
            break;
    }
    return errorNo;
}

ErrorNo FT810GraphicsDriver::Init()
{
    if ( _driverStatus == DriverStatus::PoweredDown )
    {
        if ( _initialisationDelayTimer.IsExpired() )
        {
            _initialisationDelayTimer.Stop();

            // turn it on and start the timer! (pdPin is active low)
            _pdPort.Write( _pdPin, true );
            _initialisationDelayTimer.Start( _TogglePowerWaitTimeInMs );

            // Move on to the next initialisation step!
            _driverStatus = DriverStatus::WaitingOnPowerUp;
            HandleDriverOperationComplete();
        }
    }
    else if ( _driverStatus == DriverStatus::WaitingOnPowerUp )
    {
        if ( _initialisationDelayTimer.IsExpired() )
        {
            _initialisationDelayTimer.Stop();

            // Move on to the next initialisation step!
            _driverStatus = DriverStatus::SendingActiveCommand;
            HandleDriverOperationComplete();
        }
    }
    else if ( _driverStatus == DriverStatus::InitDelay )
    {
        if ( _initialisationDelayTimer.IsExpired() )
        {
            _initialisationDelayTimer.Stop();

            // Move on to the next initialisation step!
            _driverStatus = DriverStatus::Ready;
        }
    }
    else if ( _driverStatus == DriverStatus::CheckingDeviceID )
    {
        SendMemoryRead( (uint32_t)FT810MemoryMapAddress::REG_ID );
    }
    else
    {
        // Do nothing.
    }

    return Status();
}

bool FT810GraphicsDriver::BeginUpdate()
{
    if ( _driverStatus != DriverStatus::Ready )
    {
        return false;
    }

    EnqueueCoProcessorCommand32( FT81XCmdDLStart );
    EnqueueCoProcessorCommand32( FT81XCmdClearColorRGB(0, 0, 0) );
    EnqueueCoProcessorCommand32( FT81XCmdClear(1, 1, 1) );

    // CLEAR(1,1,1) clears the full FT810 graphics context
    _graphicsContext = GraphicsContext();

    return true;
}

bool FT810GraphicsDriver::EndUpdate()
{
    if ( _driverStatus != DriverStatus::Ready )
    {
        return false;
    }

    // Add the closing commands to the display list
    EnqueueCoProcessorCommand32( FT81XCmdDisplay() );
    EnqueueCoProcessorCommand32( FT81XCmdSwap );

    // Send them
    SendNextCoProcessorCommand();

    return true;
}

void FT810GraphicsDriver::DrawText( const RGBColour& colour, int32_t x, int32_t y,
                                    TextAnchor anchor, TextFont font, const char* ptext, uint32_t textLength )
{
    SetColour( colour );

    _DEBUG_ASSERT_( textLength == StringHelper::Length(ptext, MaxTextLength) );
    _DEBUG_ASSERT_( textLength <= MaxTextLength );

    // truncate strings that are too long
    textLength = Min( textLength, MaxTextLength );

    uint8_t buffer[_TxRxBufferSize];
    uint32_t commandLength = 4 + 2 + 2 + 2 + 2 + textLength + 1;

    _DEBUG_ASSERT_( commandLength <= _MaxCommandLength );

    if ( commandLength > _MaxCommandLength )
    {
        // Ouch! - there is not enough space in our buffers to add the command
        _DEBUG_ASSERT_( false );
    }
    else if ( ( textLength == 0 ) || ( ptext == nullptr ) )
    {
        // No text so don't bother drawing anything
    }
    else
    {
        HamJet::Data::Utilities::Packer packer( buffer, sizeof(buffer) );

        // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
        packer.AddUInt8( commandLength );

        // Build the SPI coprocessor command payload
        packer.AddUInt32( FT81XCmdText );
        packer.AddUInt16( x );
        packer.AddUInt16( y );
        packer.AddUInt16( font );
        packer.AddUInt16( AnchorToOptions( anchor ) );

        // encode our string
        while ( textLength-- )
        {
            packer.AddUInt8( *ptext++ );
        }

        // add a null terminator
        packer.AddUInt8( '\0' );

        _DEBUG_ASSERT_( commandLength + 1 == packer.Size() );
        EnqueueCoProcessorCommand( buffer );
    }
}

void FT810GraphicsDriver::DrawNumber( const RGBColour& colour, int32_t x, int32_t y,
                                      TextAnchor anchor, TextFont font, int32_t number )
{
    SetColour( colour );

    constexpr uint32_t commandSize = 4 + 2 + 2 + 2 + 2 + 4;
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer( buffer, sizeof(buffer) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer.AddUInt8( commandSize );

    // Build the SPI coprocessor command payload
    packer.AddUInt32( FT81XCmdNumber );
    packer.AddUInt16( x );
    packer.AddUInt16( y );
    packer.AddUInt16( font );
    packer.AddUInt16( FT81XOptSigned | AnchorToOptions( anchor ) );

    packer.AddUInt32( number );

    _DEBUG_ASSERT_( bufferSize == packer.Size() );
    EnqueueCoProcessorCommand( buffer );
}

void FT810GraphicsDriver::DrawLine( const RGBColour& colour, int32_t x1, int32_t y1,
                                    int32_t x2, int32_t y2, uint32_t lineWidth )
{
    SetColour( colour );
    SetLineWidth( lineWidth );

    constexpr uint32_t commandSize = 4 + 4 + 4;
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer( buffer, sizeof(buffer) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer.AddUInt8( commandSize );

    // Build the SPI coprocessor command payload
    packer.AddUInt32( FT81XCmdBegin( Primitive::Lines ) );
    packer.AddUInt32( FT81XCmdVertEx2II( x1, y1 ) );
    packer.AddUInt32( FT81XCmdVertEx2II( x2, y2 ) );

    _DEBUG_ASSERT_( bufferSize == packer.Size() );
    EnqueueCoProcessorCommand( buffer );
}

void FT810GraphicsDriver::DrawRectangle( const RGBColour& colour, int32_t x1, int32_t y1,
                                         int32_t x2, int32_t y2, uint32_t radius )
{
    SetColour( colour );
    SetLineWidth( radius );

    constexpr uint32_t commandSize = 4 + 4 + 4;
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer( buffer, sizeof( buffer ) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer.AddUInt8( commandSize );

    // Build the SPI coprocessor command payload
    packer.AddUInt32( FT81XCmdBegin( Primitive::Rects ) );
    packer.AddUInt32( FT81XCmdVertEx2II( x1, y1 ) );
    packer.AddUInt32( FT81XCmdVertEx2II( x2, y2 ) );

    _DEBUG_ASSERT_( bufferSize == packer.Size() );
    EnqueueCoProcessorCommand( buffer );
}

void FT810GraphicsDriver::DrawCircle( const RGBColour& colour, int32_t x, int32_t y, uint32_t radius )
{
    SetColour( colour );
    SetPointSize( radius );

    constexpr uint32_t commandSize = 4 + 4;
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer( buffer, sizeof( buffer ) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer.AddUInt8( commandSize );

    // Build the SPI coprocessor command payload
    packer.AddUInt32( FT81XCmdBegin( Primitive::Points ) );
    packer.AddUInt32( FT81XCmdVertEx2II( x, y ) );

    _DEBUG_ASSERT_( bufferSize == packer.Size() );
    EnqueueCoProcessorCommand( buffer );
}

void FT810GraphicsDriver::DrawScrollbar( const RGBColour& sliderColour,
                                         const RGBColour& backgroundColour,
                                         int32_t x, int32_t y, uint32_t width, uint32_t height,
                                         uint16_t value, uint32_t size, uint16_t range )
{
    SetForegroundColour( sliderColour );
    SetBackgroundColour( backgroundColour );

    constexpr uint32_t commandSize = 4 + ( 8 * 2 );
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer( buffer, sizeof( buffer ) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer.AddUInt8( commandSize );

    // FT810 scroll bar locations are slightly screwy since the radius of the
    // ends/thumb is not accounted for in the x/y/width/height.
    if ( width < height )
    {
        // Vertical Scrollbar, adjust y coordinates by radius (=width/2)
        y += width / 2;
        height -= width;
    }
    else
    {
        // Horizontal scrollbar, adjust x coordinates by radius (=height/2)
        x += height / 2;
        width -= height;
    }

    // Build the SPI coprocessor command payload
    packer.AddUInt32( FT81XCmdScrollbar );
    packer.AddUInt16( x );
    packer.AddUInt16( y );
    packer.AddUInt16( width );
    packer.AddUInt16( height );
    packer.AddUInt16( FT81XOptFlat );
    packer.AddUInt16( Min(value, range) );
    packer.AddUInt16( size );
    packer.AddUInt16( range + size );

    _DEBUG_ASSERT_( bufferSize == packer.Size() );
    EnqueueCoProcessorCommand( buffer );
}

void FT810GraphicsDriver::DrawToggle( const RGBColour& textColour,
                                      const RGBColour& knobColour,
                                      const RGBColour& backgroundColour,
                                      int32_t x, int32_t y, uint32_t width, TextFont font, bool on,
                                      const char* ponLabel, uint32_t onLabelLength,
                                      const char* poffLabel, uint32_t offLabelLength )
{
    SetColour( textColour );
    SetForegroundColour( knobColour );
    SetBackgroundColour( backgroundColour );

    _DEBUG_ASSERT_( onLabelLength == StringHelper::Length( ponLabel, MaxLabelLength ) );
    _DEBUG_ASSERT_( onLabelLength <= MaxLabelLength );
    _DEBUG_ASSERT_( offLabelLength == StringHelper::Length( poffLabel, MaxLabelLength ) );
    _DEBUG_ASSERT_( offLabelLength <= MaxLabelLength );

    // Small optimisation - there is no need to send the off label when the toggle is on,
    // and no need to send the on label when the toggle is off
    // Otherwise, we truncate to MaxLabelLength
    onLabelLength = on ? Min( onLabelLength, MaxLabelLength ) : 0;
    offLabelLength = on ? 0 : Min( offLabelLength, MaxLabelLength );

    uint32_t commandLength = 4 + ( 6 * 2 ) + onLabelLength + 1 + offLabelLength + 1;

    _DEBUG_ASSERT_( commandLength <= _MaxCommandLength );

    if ( ( commandLength > _MaxCommandLength ) )
    {
        // Ouch! - there is not enough space in our buffer to add the command
        _DEBUG_ASSERT_( false );
    }
    else
    {
        uint8_t buffer[_TxRxBufferSize];
        HamJet::Data::Utilities::Packer packer( buffer, sizeof( buffer ) );

        // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
        packer.AddUInt8( commandLength );

        // Build the SPI coprocessor command payload
        packer.AddUInt32( FT81XCmdToggle );
        packer.AddUInt16( x );
        packer.AddUInt16( y );
        packer.AddUInt16( width );
        packer.AddUInt16( font );
        packer.AddUInt16( FT81XOptFlat );
        packer.AddUInt16( on ? 0xFFFF : 0 );

        // encode the off label
        while ( offLabelLength-- )
        {
            packer.AddUInt8( *poffLabel++ );
        }

        // add the separator
        packer.AddUInt8( 0xFF );

        // encode the on label
        while ( onLabelLength-- )
        {
            packer.AddUInt8( *ponLabel++ );
        }

        // add a null terminator
        packer.AddUInt8( '\0' );

        _DEBUG_ASSERT_( commandLength + 1 == packer.Size() );
        EnqueueCoProcessorCommand( buffer );
    }
}

void FT810GraphicsDriver::LoadImage( uint_fast8_t id, const uint8_t* pdata, uint32_t ndata )
{
    // Load the Image into RAM:
    uint32_t commandLength = 4 + 4 + ndata;
    _DEBUG_ASSERT_( commandLength <= _MaxCommandLength );

    if ( ( commandLength > _MaxCommandLength ) )
    {
        // Ouch! - there is not enough space in our buffer to add the command
        _DEBUG_ASSERT_INFO_( false, "FT810GraphicsDriver: FAILED TO LOAD IMAGE! Too much data.");
    }
    else
    {
        uint8_t buffer[_TxRxBufferSize];
        HamJet::Data::Utilities::Packer packer( buffer, sizeof( buffer ) );

        // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
        packer.AddUInt8( commandLength );

        // Build the SPI coprocessor command payload
        // decompress the .binh contents using CMD_INFLATE
        packer.AddUInt32( FT81XCmdInflate );
        //specify starting address in graphics RAM
        uint32_t address = ImageAddress( id );
        packer.AddUInt32( address );
        // write the .binh contents to the FT800 FIFO command buffer
        for ( uint32_t i = 0; i < ndata; i++ )
        {
            packer.AddUInt8( pdata[i] );
        }

        _DEBUG_ASSERT_( commandLength + 1 == packer.Size() );
        EnqueueCoProcessorCommand( buffer );
    }
}

void FT810GraphicsDriver::DrawImage( const RGBColour& colour, uint_fast8_t id, int32_t x, int32_t y, uint16_t width, uint16_t height )
{
    // The bitmap will have the "white" pixels drawn with the given colour,
    // and "black" will be transparent.
    SetColour( colour );

    constexpr uint32_t commandSize = 5 * 4;
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer2( buffer, sizeof( buffer ) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer2.AddUInt8( commandSize );

    // Build the SPI coprocessor command payload
    packer2.AddUInt32( FT81XCmdBegin( Primitive::Bitmaps ) );
    // Specify the starting address of the bitmap in graphics RAM
    uint32_t address = ImageAddress( id );
    packer2.AddUInt32( FT81XCmdBitmapSource( address ) );

    // Specify the bitmap format, LineStride and height
    // The LineStride is the number of bytes per "line", so in the case of L1 with 1 bit per pixel, it's width/8 (rounded up)
    uint16_t lineStride = Ceil<uint16_t>( width, 8 );
    packer2.AddUInt32( FT81XCmdBitmapLayout( BitmapFormat::L1, lineStride, height ) );
    // Set filtering, wrapping and on-screen size
    packer2.AddUInt32( FT81XCmdBitmapSize( BitmapFilter::Bilinear, BitmapWrapMode::Border, BitmapWrapMode::Border, width, height ) );
    // Set top left corner to the given coordinates
    packer2.AddUInt32( FT81XCmdVertEx2II( x, y ) );

    _DEBUG_ASSERT_( bufferSize == packer2.Size() );
    EnqueueCoProcessorCommand( buffer );
}

void FT810GraphicsDriver::SetColour( const RGBColour& colour )
{
    if ( colour != _graphicsContext.Colour )
    {
        _graphicsContext.Colour = colour;

        EnqueueCoProcessorCommand32( FT81XCmdColorRGB( colour.Red, colour.Green, colour.Blue ) );
    }
}

void FT810GraphicsDriver::SetForegroundColour( const RGBColour& foregroundColour )
{
    if ( foregroundColour != _graphicsState.ForegroundColour )
    {
        _graphicsState.ForegroundColour = foregroundColour;

        EnqueueCoProcessorSetColour( true, foregroundColour );
    }
}

void FT810GraphicsDriver::SetBackgroundColour( const RGBColour& backgroundColour )
{
    if ( backgroundColour != _graphicsState.BackgroundColour )
    {
        _graphicsState.BackgroundColour = backgroundColour;

        EnqueueCoProcessorSetColour( false, backgroundColour );
    }
}

void FT810GraphicsDriver::SetLineWidth( uint32_t lineWidth )
{
    // Our API has line width, radius, etc in pixels, but the FT810 expects it to be in 1/16 of a pixel units
    lineWidth *= 16;

    if ( lineWidth != _graphicsContext.LineWidth )
    {
        _graphicsContext.LineWidth = lineWidth;

        EnqueueCoProcessorCommand32( FT81XCmdLineWidth( lineWidth ) );
    }
}

void FT810GraphicsDriver::SetPointSize( uint32_t pointSize )
{
    // Our API has line width, radius, etc in pixels, but the FT810 expects it to be in 1/16 of a pixel units
    pointSize *= 16;

    if ( pointSize != _graphicsContext.PointSize )
    {
        _graphicsContext.PointSize = pointSize;

        EnqueueCoProcessorCommand32( FT81XCmdPointSize( pointSize ) );
    }
}

uint16_t FT810GraphicsDriver::AnchorToOptions( TextAnchor anchor )
{
    switch ( anchor )
    {
        default:
        case TopLeft:
            return 0;
        case TopCenter:
            return FT81XOptCenterX;
        case TopRight:
            return FT81XOptRightX;
        case CenterLeft:
            return FT81XOptCenterY;
        case CenterCenter:
            return FT81XOptCenterY | FT81XOptCenterX;
        case CenterRight:
            return FT81XOptCenterY | FT81XOptRightX;
    }
}

void FT810GraphicsDriver::SendMemoryWrite( uint32_t address, uint32_t value )
{
    _txRxBuffer[0] = FT8XXOpCode::MemoryWrite | ( address >> 16 );
    _txRxBuffer[1] = address >> 8;
    _txRxBuffer[2] = address >> 0;
    _txRxBuffer[3] = value >> 0;
    _txRxBuffer[4] = value >> 8;
    _txRxBuffer[5] = value >> 16;
    _txRxBuffer[6] = value >> 24;
    constexpr uint32_t messageLength = 7;

    // Do the SPI transfer! (_csPin is active low)
    _csPort.Write( _csPin, false );
    _spi.Tx( _txRxBuffer, messageLength, &_spiWriteOperationCompleteCallback );
}

void FT810GraphicsDriver::SendHostCommand( HostCommand hostCommand )
{
    // 'Active' is a special case
    _txRxBuffer[0] = (hostCommand == HostCommand::Active) ? 0x00 : FT8XXOpCode::HostCommand;
    _txRxBuffer[1] = 0x00;
    _txRxBuffer[2] = (uint8_t)hostCommand;
    constexpr uint32_t messageLength = 3;

    // Do the SPI transfer! (_csPin is active low)
    _csPort.Write( _csPin, false );
    _spi.Tx( _txRxBuffer, messageLength, &_spiWriteOperationCompleteCallback );
}

void FT810GraphicsDriver::SendMemoryRead( uint32_t address )
{
    _txRxBuffer[0] = FT8XXOpCode::MemoryRead | ( address >> 16 );
    _txRxBuffer[1] = address >> 8;
    _txRxBuffer[2] = address >> 0;
    // Dummy
    _txRxBuffer[3] = 0;
    // Placeholder for result
    _txRxBuffer[4] = 0;
    constexpr uint32_t messageLength = 5;

    // Do the SPI transfer! (_csPin is active low)
    _csPort.Write( _csPin, false );
    // PENDING - Assumes that the SPI driver won't call the callback
    // in this context, otherwise this can lead to stack overflow!
    _spi.TxRx( _txRxBuffer, _txRxBuffer, messageLength, &_spiReadOperationCompleteCallback );
}

void FT810GraphicsDriver::EnqueueCoProcessorCommand32( uint32_t cmd )
{
    uint8_t buffer[5];

    if ( _coProcessorCommandQueue.Available() < NUM_ELEMS( buffer ) )
    {
        // Ouch! - there is not enough space in our buffer to add the command
        _DEBUG_ASSERT_( false );
    }
    else
    {
        // prefix the SPI data with the length, for our SendNextCoProcessorCommand() consumer
        buffer[0] = 4;
        buffer[1] = cmd & 0xFF;
        buffer[2] = ( cmd >> 8 ) & 0xFF;
        buffer[3] = ( cmd >> 16 ) & 0xFF;
        buffer[4] = ( cmd >> 24 ) & 0xFF;

        // Note that this needs to done with a single .Add in order to remain thread safe
        _coProcessorCommandQueue.Add( buffer, NUM_ELEMS( buffer ) );
    }
}

void  FT810GraphicsDriver::EnqueueCoProcessorSetColour( bool isForeground, const RGBColour& colour )
{
    constexpr uint32_t commandSize = 4 + 3;
    constexpr uint32_t bufferSize = commandSize + 1;
    uint8_t buffer[bufferSize];

    HamJet::Data::Utilities::Packer packer( buffer, sizeof( buffer ) );

    // Prefix the SPI data with the length, for EnqueueCoProcessorCommand()
    packer.AddUInt8( commandSize );

    // Build the SPI coprocessor command payload
    packer.AddUInt32( isForeground ? FT81XCmdFGColor : FT81XCmdBGColor );

    packer.AddUInt8( colour.Blue );
    packer.AddUInt8( colour.Green );
    packer.AddUInt8( colour.Red );

    _DEBUG_ASSERT_( bufferSize == packer.Size() );
    EnqueueCoProcessorCommand( buffer );
}

// This method expects the passed buffer to contain the CoProcessorCommand in pbuffer[1..(length+1)] and the length in pbuffer[0]
void FT810GraphicsDriver::EnqueueCoProcessorCommand( uint8_t* pbuffer )
{
    uint32_t totalLength = pbuffer[0] + 1;
    if ( _coProcessorCommandQueue.Available() < totalLength )
    {
        // Ouch! - there is not enough space in our buffer to add the command
        _DEBUG_ASSERT_( false );
    }
    else
    {
        // Note that this needs to done with a single .Add in order to remain thread safe
        // Specifically, we don't want a partial SPI transaction to appear in the _coProcessorCommandQueue
        // as the consumer will trip up on it
        _coProcessorCommandQueue.Add( pbuffer, totalLength );
    }
}

void FT810GraphicsDriver::SendNextCoProcessorCommand()
{
    if ( !_coProcessorCommandQueue.IsEmpty() )
    {
        _driverStatus = DriverStatus::WritingCommandBuffer;

        // fetch the number of bytes in the next queued SPI transfer
        uint8_t count;
        _coProcessorCommandQueue.Remove( &count, 1 );

        // fetch the SPI command into our buffer
        _TRACE_ASSERT_( count < _TxRxBufferSize - _WriteHeaderSize );
        uint32_t removed = _coProcessorCommandQueue.Remove( &_txRxBuffer[_WriteHeaderSize], count );
        _TRACE_ASSERT_( count == removed );

        // setup the SPI buffer with a memory write command
        uint32_t address = FT810MemoryMapAddress::RAM_CMD + _commandBufferWritePointer;
        _txRxBuffer[0] = FT8XXOpCode::MemoryWrite | ( address >> 16 );
        _txRxBuffer[1] = address >> 8;
        _txRxBuffer[2] = address >> 0;

        // Update the Coprocessor ring-buffer write address - ensuring the address
        // remains 4-byte aligned (which is a requirement of the FT810)
        _commandBufferWritePointer += ( count + _WriteHeaderSize ) & 0xFC;
        if ( _commandBufferWritePointer >= _CoprocessorCommandBufferLength )
        {
            _commandBufferWritePointer %= _CoprocessorCommandBufferLength;
        }

        // Do the SPI transfer! (_csPin is active low)
        _csPort.Write( _csPin, false );

        _spi.Tx( _txRxBuffer, count + _WriteHeaderSize, &_spiCommandBufferWriteOperationCompleteCallback );
    }
}

void FT810GraphicsDriver::HandleSPIWriteOperationComplete( bool success )
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    // First off pull the CS high to signal end of operation (_csPin is active low)
    _csPort.Write( _csPin, true );

    HandleDriverOperationComplete();
}

void FT810GraphicsDriver::HandleSPIReadOperationComplete( bool success )
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    // First off pull the CS high to signal end of operation (_csPin is active low)
    _csPort.Write( _csPin, true );

    if ( _driverStatus == DriverStatus::CheckingDeviceID )
    {
        if ( success && ( _txRxBuffer[4] == _ExpectedDeviceID ) )
        {
            _driverStatus = DriverStatus::SendingInitialisationSequence;
            HandleDriverOperationComplete();
        }
        else
        {
            // Check it again!
            SendMemoryRead( FT810MemoryMapAddress::REG_ID );
        }
    }
}

void FT810GraphicsDriver::HandleCommandBufferWriteOperationComplete( bool success )
{
    // NOTE - This method is called from an interrupt.
    // Must return quickly!

    // First off pull the CS high to signal end of operation (_csPin is active low)
    _csPort.Write ( _csPin, true );

    if ( _driverStatus == DriverStatus::WritingCommandBuffer )
    {
        HandleDriverOperationComplete();
    }
}

void FT810GraphicsDriver::HandleDriverOperationComplete()
{
    switch ( _driverStatus )
    {
        case DriverStatus::Unknown:
            // Should never happen
            break;

        case DriverStatus::PoweredDown:
            // Handled in Init()
            break;

        case DriverStatus::WaitingOnPowerUp:
            // Handled in Init()
            break;

        case DriverStatus::SendingActiveCommand:
            // Will move on to the next step after this.
            _driverStatus = DriverStatus::CheckingDeviceID;

            SendHostCommand( HostCommand::Active );
            break;

        case DriverStatus::CheckingDeviceID:
            // Handled in Init()
            break;

        case DriverStatus::SendingInitialisationSequence:
            ConfigureDisplay();
            break;

        case DriverStatus::InitDelay:
            // Handled in Init()
            break;

        case DriverStatus::Ready:
            break;

        case DriverStatus::WritingCommandBuffer:
            if ( _coProcessorCommandQueue.IsEmpty() )
            {
                // we have sent the command buffer to the FT810
                _driverStatus = DriverStatus::Ready;

                // Update the Coprocessor ring-buffer write address - which will cause it to execute the commands we just sent it!
                SendMemoryWrite( FT810MemoryMapAddress::REG_CMD_WRITE, _commandBufferWritePointer );
            }
            else
            {
                // There is more data to send ... send it!
                SendNextCoProcessorCommand();
            }
            break;

        default:
            break;
    }
}

void FT810GraphicsDriver::ConfigureDisplay()
{
    static uint_fast8_t initStep = InitialisationSequenceSteps::First;
    if ( initStep < InitialisationSequenceSteps::Count )
    {
        SendMemoryWrite( _InitialisationRegisterAddresses[initStep], _InitialisationRegisterValues[initStep] );
        initStep++;
    }
    else
    {
        // Yay! We have finished all the initialisation steps!
        _driverStatus = DriverStatus::InitDelay;
        _initialisationDelayTimer.Start( _initBacklightDelayInMs );
    }
}

uint32_t FT810GraphicsDriver::ImageAddress( uint_fast8_t id )
{
    return FT810MemoryMapAddress::RAM_G + ( (uint32_t)id * _GraphicsRAMImageSize );
}
