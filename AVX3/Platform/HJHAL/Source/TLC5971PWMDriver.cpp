/// Driver for the USART-based TLC5971 PWM chip.
/// It masquerades as a PWM Driver.
///
/// @file   TLC5971PWMDriver.cpp
/// @date   06/05/16
///

// Includes
#include <stdint.h>

#include "HJHAL/TLC5971PWMDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines
// The first byte of the header (WRITE + OUTTMG(0) + EXTGCK(0))
#define HEADER_BYTE_ZERO    0x94
// The second byte of the header (TMGRST(0) + DSPRPT(1) + BLANK(0) + 5 bits of BCB(F)
#define HEADER_BYTE_ONE     0x5F
// The third byte of the header (BCB, BCG, BCR = (FF) = Max bright white colour)
#define HEADER_BYTE_TWO     0xFF
// The last byte of the header
#define HEADER_BYTE_END     0xFF

using namespace HamJet::Drivers;

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation
TLC5971PWMDriver::ControlBytes::ControlBytes()
{
    Bytes[0] = HEADER_BYTE_ZERO;
    Bytes[1] = HEADER_BYTE_ONE;
    Bytes[2] = HEADER_BYTE_TWO;
    Bytes[3] = HEADER_BYTE_END;
    for ( uint8_t i = _nHeaderBytes; i < _nControlBytes; i++ )
    {
        Bytes[i] = 0x00;
    }
    // initialise the enable mask
    EnMask.AllBitsZero();
}

/// Constructor for the TLC5971 PWM driver. Implements a PWM driver over a USART.
///
TLC5971PWMDriver::TLC5971PWMDriver( HamJet::Drivers::USARTDriver* pusart, GPIODriver* penPortDriver, uint32_t enPin, uint8_t chipCount ) :
    _pusartDriver(pusart),
    _penPortDriver(penPortDriver),
    _enPin(enPin)
{
    // Store the number of chips we are controlling
    if ( chipCount > _MaxChipCount )
    {
        _DEBUG_ASSERT_( false );
        _chipCount = _MaxChipCount;
    }
    else
    {
        _chipCount = chipCount;
    }

    // set the enable pin by pulling down
    if ( _penPortDriver == nullptr )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        (void)_penPortDriver->Write( _enPin, false );
    }

    // send the initial control message to set all to 0
    SendControlBytes();
}

/// @see PWMDriver::Enable
///
bool TLC5971PWMDriver::Enable( uint16_t channel, bool enable )
{
    // The chip the channel belongs to will be the result of the int division of the channel
    // by the number of channels per chip
    uint8_t chipNumber = channel / _nChannels;
    // The channel on the chip we have will be the raw channel minus all the channels of the
    // preceeding chips
    uint16_t channelOnChip = channel - ( chipNumber * _nChannels );

    if (chipNumber < _chipCount)
    {
        ControlBytes* chip = &_chips[chipNumber];

        // The channels are in reverse order in the control bytes so flip it here
        // and in the SetDutyCycle and we'll be ok
        // (ie channel 0 -> controlBytes[11], channel 11 -> controlBytes[0])
        chip->EnMask.Set( ( ( _nChannels - 1 ) - channelOnChip ), enable );
        // Success!
        return true;
    }
    // Trying to enable a channel we don't have!
    _DEBUG_ASSERT_( false );
    _status = ErrorNo::ErrorIllegal;
    return false;
}

/// @see PWMDriver::SetFrequency
///
bool TLC5971PWMDriver::SetFrequency( uint32_t hertz )
{
    // Not implemented!
    (void)hertz;
    _DEBUG_ASSERT_( false );
    _status = ErrorNo::ErrorNotSupported;
    return false;
}

/// @see PWMDriver::SetDutyCycle
///
bool TLC5971PWMDriver::SetDutyCycle( uint16_t channel, uint16_t dutyCycle )
{
    // The chip the channel belongs to will be the result of the int division of the channel
    // by the number of channels per chip
    uint8_t chipNumber = channel / _nChannels;

    // The channel on the chip we have will be the raw channel minus all the channels of the
    // preceeding chips
    uint16_t channelOnChip = channel - ( chipNumber * _nChannels );

    // Trying to set a channel we don't have here will cause invalid memory access
    if ( chipNumber < _chipCount )
    {
        ControlBytes* chip = &_chips[chipNumber];
        uint16_t scaledDutyCycle = (uint16_t)((uint32_t)dutyCycle * (uint32_t)FSD() / (uint32_t)BaseFSD);

        // The channels are in reverse order in the control bytes so flip it here
        // and in Enable and we'll be ok
        // (ie channel 0 -> controlBytes[11], channel 11 -> controlBytes[0])
        uint8_t flippedChannel = ( ( _nChannels - 1 ) - channelOnChip );
        uint8_t duty0 = (scaledDutyCycle >> 8) & 0xFF;
        uint8_t duty1 = scaledDutyCycle & 0xFF;

        chip->Bytes[_nHeaderBytes + ( 2 * flippedChannel )] = duty0;
        chip->Bytes[_nHeaderBytes + ( 2 * flippedChannel ) + 1] = duty1;
        // Success!
        _status = ErrorNo::ErrorOK;
        return true;
    }
    // Trying to configure a channel we don't have!
    _DEBUG_ASSERT_( false );
    _status = ErrorNo::ErrorIllegal;
    return false;
}

/// @see PWMDriver::Flush
///
bool TLC5971PWMDriver::Flush()
{
    return SendControlBytes();
}


/// Send the control bytes to the chip filtered by the _EnMask
///
bool TLC5971PWMDriver::SendControlBytes()
{
    bool success = true;

    for ( uint8_t chipIndex = 0; chipIndex < _chipCount; chipIndex++ )
    {
        uint8_t toSend[_nControlBytes];
        uint8_t channel;

        // Go in reverse order
        ControlBytes* chip = &_chips[(_chipCount - chipIndex - 1)];
        for ( uint8_t i = 0; i < _nControlBytes; i++ )
        {
            if ( i < _nHeaderBytes )
            {
                // don't filter out any of the header bytes
                toSend[i] = chip->Bytes[i];
            }
            else
            {
                // 2 bytes per channel, bytes [_nHeaderBytes.._nControlBytes]
                // Do both bytes at once by manually incrementing i inbetween
                channel = ( i - _nHeaderBytes ) / 2;
                if ( chip->EnMask.Get( channel ) )
                {
                    toSend[i] = chip->Bytes[i];
                    i++;
                    toSend[i] = chip->Bytes[i];
                }
                else
                {
                    toSend[i] = 0x00;
                    i++;
                    toSend[i] = 0x00;
                }
            }
        }
        if ( _pusartDriver == nullptr )
        {
            _DEBUG_ASSERT_( false );
            _status = ErrorNo::ErrorNoDevice;
            return false;
        }
        else
        {
            // Send the filtered control bytes
            if ( _pusartDriver->Write( toSend, _nControlBytes ) != _nControlBytes )
            {
                _status = ErrorNo::ErrorDevice;
                success = false;
            }
        }
    }
    return success;
}
