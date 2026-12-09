/// Driver for the SPI-based MLX90333 Magnetic Sensor.
/// It masquerades as an ADC Driver.
///

// Includes
#include "HJHAL/MLX90333ADCDriver.h"
#include "HJHAL/uPDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"


// Class Implementation
using namespace HamJet::Drivers;

/// MLX90333ADCDriver Constructor
///
MLX90333ADCDriver::MLX90333ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin ) :
    _spiDriver( spi ), _csPortDriver( csPort ), _CSPin( csPin )
{
    // SPI port should be initialised for the MLX by the SPI Driver as:
    //      1-Line Bi-directional Mode (Tx only)
    //      Data Frame Format = 8-bit
    //      CPOL = SCK to 0 when Idle
    //      CPHA = 2nd Clock Transition
    //      Baud Rate = 250KHz

    // PENDING: What's the default configurations? It looks like the parameters can only be change by Melexis' PTC-04 programmer.
    //          Datasheet for MLX90333 says the default output is in Alpha and Beta angles, but we read them in XYZ...

    // All good
    _status = ErrorOK;
}

/// Reinitialise driver
/// @see    ADCDriver::Reinitialise()
///
bool MLX90333ADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}

/// Take a single reading from a single channel with the MLX Device.
/// @see    ADCDriver::Read()
///
bool MLX90333ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    return ReadMultiple( &channel, &reading, 1 );
}

/// Take multiple readings from multiple channels with the MLX Device.
/// @see    ADCDriver::ReadMultiple()
///
bool MLX90333ADCDriver::ReadMultiple( const uint16_t* pchannels, int32_t* preadings, uint32_t count )
{
    // Don't bother checking '_status' - it cannot ever be 'ErrorNotInitialised' which
    // is the only thing that might stop us trying to read...

    // During EMC radiated immunity test on FFCU, it was found that we had corrupted SPI
    // packets. Retry has been added to improve our performance.
    static constexpr uint_fast8_t MaxRetryCount = 3;
    uint_fast8_t readCount = 0;
    // NOTE: This checks less or equal which means it will give up and return false
    //       when it fails to read 4 times in a row.
    bool readOK = false;
    while ( !readOK && ( readCount <= MaxRetryCount ) )
    {
        readCount++;

        uint16_t dataX = 0, dataY = 0, dataZ = 0;
        uint8_t deviceChecksum = 0;

        // Select the chip (/SS = Low)
        bool selectOK = _csPortDriver.Write( _CSPin, false );
        if ( selectOK )
        {
            // The MLX in Slow mode requires 6.9usec between /SS = Low and 1st clock edge (t6)
            uPDriver::GetInstance()->Delay( SSDelayInMicroSeconds );

            // Send StartByte
            _spiDriver.Tx( 0xFF );
            // The MLX requires a delay between StartByte and Byte0 (t7)
            uPDriver::GetInstance()->Delay( DelayBetweenStartAndBtye0InMicroSeconds );

            // Get DataX back
            dataX = _spiDriver.Rx();
            uPDriver::GetInstance()->Delay( DelayBetweenOtherBytesInMicroSeconds );
            dataX |= ( _spiDriver.Rx() << 8 );
            uPDriver::GetInstance()->Delay( DelayBetweenOtherBytesInMicroSeconds );

            // Get DataY back
            dataY = _spiDriver.Rx();
            uPDriver::GetInstance()->Delay( DelayBetweenOtherBytesInMicroSeconds );
            dataY |= ( _spiDriver.Rx() << 8 );
            uPDriver::GetInstance()->Delay( DelayBetweenOtherBytesInMicroSeconds );

            // Get DataZ back
            dataZ = _spiDriver.Rx();
            uPDriver::GetInstance()->Delay( DelayBetweenOtherBytesInMicroSeconds );
            dataZ |= ( _spiDriver.Rx() << 8 );
            uPDriver::GetInstance()->Delay( DelayBetweenOtherBytesInMicroSeconds );

            // Get checksum
            deviceChecksum = _spiDriver.Rx();
        }
        // Deselect the chip (t4)
        uPDriver::GetInstance()->Delay( SSDelayInMicroSeconds );
        (void)_csPortDriver.Write( _CSPin, true );

        // Must be max 1us between setting /SS high and MISO pull-up, looks like the SPI driver takes care of this (t9).

        // Ensure the MLX is left in a state where communication is synchronized.
        // This is 1500us in slow mode according to section 15.8 in the data sheet (t5).
        uPDriver::GetInstance()->Delay( SyncCommsDelayInMicroSeconds );

        if ( !selectOK ||
             // Checksum is the 8LSB of the sum of the X,Y, Z bytes
             ( deviceChecksum != ( (uint8_t)( ( dataX + ( dataX >> 8 ) + dataY + ( dataY >> 8 ) + dataZ + ( dataZ >> 8 ) ) & 0x00FF ) ) ) )
        {
            // Communications Error
            if ( ( dataX == 0xFFFF ) &&
                 ( dataY == 0xFFFF ) &&
                 ( dataZ == 0xFFFF ) )
            {
                // Saw nothing at all
                _status = ErrorNoDevice;
            }
            else
            {
                _status = ErrorDevice;
            }
            // Leave the readings untouched
        }
        else
        {
            _status = ErrorOK;

            // Read out the readings
            // This is a 16-bit ADC - no need to normalise...
            for ( uint32_t i = 0; i < count; i++ )
            {
                switch ( pchannels[i] )
                {
                // X
                case 0:
                {
                    preadings[i] = dataX;
                    break;
                }
                // Y
                case 1:
                {
                    preadings[i] = dataY;
                    break;
                }
                // Z
                case 2:
                {
                    preadings[i] = dataZ;
                    break;
                }
                default:
                {
                    preadings[i] = 0xFFFF;
                    _status = ErrorInvalid;
                    break;
                }
                }
            }
        }
        readOK = ( _status == ErrorOK );
    }

    return readOK;
}

/// Take multiple readings from a single channel with the MLX Device.
/// NOT IMPLEMENTED!!!
/// @see    ADCDriver::ReadBurst()
///
bool MLX90333ADCDriver::ReadBurst( uint16_t channel, int32_t* presults, uint16_t count )
{
    _DEBUG_ASSERT_( false );
    _status = ErrorNotSupported;
    return false;
}

/// Asynchronous read is not supported in this driver.
/// @see    ADCDriver::Read()
///
bool MLX90333ADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    (void)channel;
    (void)callback;
    _DEBUG_ASSERT_( false );
    return false;
}
