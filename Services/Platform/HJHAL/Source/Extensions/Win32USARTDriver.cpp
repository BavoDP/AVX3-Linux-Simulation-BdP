/// Win32 implementation of USART Driver.
///

// Includes
#include "HJHAL/Extensions/Win32USARTDriver.h"

// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace Drivers
{
    int32_t Win32USARTDriver::Read( uint8_t* pbuffer, uint32_t count )
    {
        return _dataHandler.Read( _port, pbuffer, count );
    }

    int32_t Win32USARTDriver::Write( const uint8_t* pbuffer, uint32_t count )
    {
        return _dataHandler.Write(_port, pbuffer, count);
    }

    void Win32USARTDriver::Flush()
    {
        //
    }

    /// Check the receive data buffer for available bytes to read.
    bool Win32USARTDriver::HasReceiveData()
    {
        return _dataHandler.HasRxData( _port );
    }

}
}