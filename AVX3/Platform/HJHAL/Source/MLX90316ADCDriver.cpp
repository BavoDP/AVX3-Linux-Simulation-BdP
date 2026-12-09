/// Driver for the SPI-based MLX90316 Magnetic Sensor.
/// It masquerades as an ADC Driver.
///

// Includes
#include "HJHAL/MLX90316ADCDriver.h"
#include "HJHAL/uPDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"


// Defines
// Time between SSn LOW and first clock edge (t6: 2.3us)
#define MLX_SSn_LOW_DELAY_USEC      3
// The delay required by the MLX between bytes (max(t2, t7): 15us).
// Note that it already takes 32usec to send a byte so total time will be ~50us.
#define MLX_BYTE_DELAY_USEC         15
// Time to deactivate SSn to synchronize communication (t5: 300us).
#define MLX_SYNC_COMMS_DELAY_USEC   300

// Class Implementation
using namespace HamJet::Drivers;

/// MLX90316ADCDriver Constructor
///
MLX90316ADCDriver::MLX90316ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin ) :
    _spiDriver( spi ), _csPortDriver( csPort ), _CSPin( csPin )
{
    // SPI port should be initialised for the MLX by the SPI Driver as:
    //      1-Line Bi-directional Mode (Tx only)
    //      Data Frame Format = 8-bit
    //      CPOL = SCK to 0 when Idle
    //      CPHA = 2nd Clock Transition
    //      Baud Rate = 250KHz

    // All good
    _status = ErrorOK;
}

/// Reinitialise driver
/// @see    ADCDriver::Reinitialise()
///
bool MLX90316ADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}

/// Take a single reading from a single channel with the MLX Device.
/// @see    ADCDriver::Read()
///
bool MLX90316ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    // Don't bother checking '_status' - it cannot ever be 'ErrorNotInitialised' which
    // is the only thing that might stop us trying to read...
    // Only one channel on the MLX ADC device
    _DEBUG_ASSERT_( channel < _ChannelCapacity );

    uint16_t data = 0, ndata = 0;
    uint32_t frameEnd;

    // Select the chip (/SS = Low)
    if ( _csPortDriver.Write( _CSPin, false ) )
    {
        // t6 : The MLX in Fast mode requires 2.3usec between /SS = Low and 1st clock edge
        uPDriver::GetInstance()->Delay( MLX_SSn_LOW_DELAY_USEC );

        // Send Start bytes
        _spiDriver.Tx( 0xAA );
        // t2 : The MLX requires a delay between each byte (see the data sheet, section 16.8)
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        _spiDriver.Tx( 0xFF );
        // t7
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );

        // Get Data back
        data = _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        data <<= 8;
        data |= _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        // Get inverted version of Data back
        ndata = _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        ndata <<= 8;
        ndata |= _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );

        // Get the end of the frame
        frameEnd = _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        frameEnd <<= 8;
        frameEnd |= _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        frameEnd <<= 8;
        frameEnd |= _spiDriver.Rx();
        // t2
        uPDriver::GetInstance()->Delay( MLX_BYTE_DELAY_USEC );
        frameEnd <<= 8;
        frameEnd |= _spiDriver.Rx();
    }
    // Deselect the chip
    // t4
    //uPDriver::GetInstance()->Delay(MLX_SSn_LOW_DELAY_USEC);
    (void)_csPortDriver.Write( _CSPin, true );
    // Must be max 1us between setting /SS high and MISO pull-up, looks like the SPI driver takes care of this
    // t9
    // Ensure the MLX is left in a state where communication is synchronized.
    // t5 : This is 300us in fast mode according to section 16.8 in the data sheet.
    uPDriver::GetInstance()->Delay( MLX_SYNC_COMMS_DELAY_USEC );

    // Need to cast ndata or else it does 32-bit compare!
    if ( data != (uint16_t)~ndata )
    {
        // Communications Error
        if ( data == 0xFFFF && ndata == 0xFFFF )
        {
            // Saw nothing at all
            _status = ErrorNoDevice;
        }
        else
        {
            _status = ErrorDevice;
        }
        reading = 0;
    }
    else if ( ( data & static_cast<uint16_t>( StatusBits::SAMPLE_GOOD ) ) != 0 )
    {
        // Successful!!!
        _status = ErrorOK;
        // This is a 14-bit MSB-Justified ADC - normalise to 16-bit...
        reading = NormaliseToBaseFSD( data >> 2, FSD() );
    }
    else
    {
        // Fault - Return fault code
        // PENDING: Map MLX flags into an error code
        _status = ErrorInvalid;
        reading = data;
    }
    return _status == ErrorOK;
}

/// Take multiple readings from a single channel with the MLX Device.
/// NOT IMPLEMENTED!!!
/// @see    ADCDriver::ReadBurst()
///
bool MLX90316ADCDriver::ReadBurst( uint16_t channel, int32_t* presults, uint16_t count )
{
    _DEBUG_ASSERT_( false );
    _status = ErrorNotSupported;
    return false;
}

/// Asynchronous read is not supported in this driver.
/// @see    ADCDriver::Read()
///
bool MLX90316ADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    (void)channel;
    (void)callback;
    _DEBUG_ASSERT_( false );
    return false;
}
