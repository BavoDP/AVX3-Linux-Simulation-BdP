/// Win32 implementation of ADC Driver.
///

// Includes
#include "HJHAL/Extensions/Win32ADCDriver.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"


// Class Implementation
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


bool Win32ADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}


bool Win32ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    bool success = false;
    uint16_t value;
    if ( ReadData( _port, channel, value ) )
    {
        // Currently we do ALL of our Win32 ADCs in 16-bit - even the signed ones - so this "scaling" will do nothing
        // TODO: Find out the FSD from the pipe driver somehow:
        // For now: the emulator may be using a smaller FSD than the BaseFSD
        if ( value <= FSD() )
        {
            reading = NormaliseToBaseFSD( (int32_t)value, FSD(), IsBipolar() );
            _status = ErrorOK;
            success = true;
        }
        else
        {
            reading = _status = ErrorInvalid;
        }
    }
    else
    {
        reading = _status = ErrorDevice;
    }

    SetChannelDiagnostics( channel, reading, _status );
    return success;
}

bool Win32ADCDriver::ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count )
{
    // Make sure count is not something stupid
    _DEBUG_ASSERT_( count != 0 );

    bool success = true;
    for ( uint32_t i = 0; i < count && success; i++ )
    {
        success = Read( channel, *preadings++ );
    }

    // Update the channel's diagnostics - this is essentially the same behaviour as STM32F[3/4]xxADCDriver::ReadBurst() - it only records the last value read...
    if ( count > 0 )
    {
        SetChannelDiagnostics( channel, preadings[count - 1], _status );
    }

    return success;
}

bool Win32ADCDriver::ReadMultiple( const uint16_t* pchannels, int32_t* preadings, uint32_t count )
{
    bool readOK = true;
    for ( uint32_t i = 0; i < count; i++ )
    {
        readOK = readOK && Read( pchannels[i], preadings[i] );
    }
    return readOK;
}

bool Win32ADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    int32_t reading = 0;
    bool success = Read( channel, reading );

    // Pass the result of the read and the reading to the callback
    callback( success, reading );

    SetChannelDiagnostics( channel, reading, _status );

    // Always return true here - the return code of the blocking read is handled in the callback
    return true;
}


const ADCChannelDiagnostics* Win32ADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;

    if ( channel < _ChannelCapacity )
    {
        pdiagnostics = &( _channelDiagnostics[channel] );
    }
    return pdiagnostics;
}

void Win32ADCDriver::SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
{
    // If the channel does not exist, should not attempt update
    if ( channel < _ChannelCapacity )
    {
        // If the driver status is not OK, set an obvious error value
        _channelDiagnostics[channel].LastReadValue = ( status == ErrorOK ) ? reading : INT32_MAX;
    }
}
