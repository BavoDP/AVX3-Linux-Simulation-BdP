/// Linux implementation of USART Driver.
///

// Includes
#include "HJHAL/Extensions/LinuxUSARTDriver.h"

// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace Drivers
{
    int32_t LinuxUSARTDriver::Read( uint8_t* pbuffer, uint32_t count )
    {
        return _dataHandler.Read( _port, pbuffer, count );
    }

    int32_t LinuxUSARTDriver::Write( const uint8_t* pbuffer, uint32_t count )
    {
        return _dataHandler.Write(_port, pbuffer, count);
    }

    void LinuxUSARTDriver::Flush()
    {
        //
    }

    /// Check the receive data buffer for available bytes to read.
    bool LinuxUSARTDriver::HasReceiveData()
    {
        return _dataHandler.HasRxData( _port );
    }

}
}