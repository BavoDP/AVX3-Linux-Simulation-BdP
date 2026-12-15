/// Win32 implementation of GPIO Driver.
///
/// @file   Win32GPIODriver.h
/// @date   02/11/2015
///

#ifndef __WIN32GPIODRIVER_H__
#define __WIN32GPIODRIVER_H__

// Includes
#include <stdint.h>

#include "HJHAL/GPIODriver.h"
#include "HJHAL/Extensions/Win32GPIODataHandler.h"


// Types
namespace HamJet {
namespace Drivers
{
    /// Interface to the GPIO implementation.
    ///
    class Win32GPIODriver : public GPIODriver
    {
    public:

        typedef struct
        {
            uint32_t Pin;
            const char* pName;
            GPIODriver::Config Config;
        } Win32Config;

        /// Win32GPIODriver Constructor
        ///
        /// @param  port        The port number for this GPIO driver
        /// @param  pconfigs    Array of specific pin configurations to use
        /// @param  nconfigs    Number of elements in pconfigs
        /// @param  dataHandler GPIO data handler that serves this Driver
        ///
        Win32GPIODriver( uint16_t port, Win32Config* pconfigs, uint32_t nconfigs, Win32GPIODataHandler& dataHandler );

        /// @see GPIODriver::Reinitialise
        ///
        // Do nothing
        bool Reinitialise() override { return true; }

        bool Read( uint32_t pin, bool& reading ) override;
        bool Write( uint32_t pin, bool active ) override;
        // Not optimised in this implementation:
        bool WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count ) override;
        bool Toggle( uint32_t pin ) override;

        uint32_t PortCapacity() const override { return MaxPorts; }
        uint32_t PinCapacity() const override { return MaxPinsPerPort; }

        /// Max number of GPIO Ports (effectively the maximum number of these Drivers that can
        /// exist simultaneously).
        /// For Win32 this is infinite.
        static const uint32_t MaxPorts = UINT32_MAX;
        /// Max number of GPIO Pins per Port.
        /// For Win32 this is as many as we want it to be
        static const uint32_t MaxPinsPerPort = 60;

    protected:
        Win32Config _configs[MaxPinsPerPort];
        uint32_t _nconfigs;
        bool _activeStates[MaxPinsPerPort];

        const uint16_t _port;
        Win32GPIODataHandler& _dataHandler;
    };

} // namespace Drivers
} // namespace HamJet


#endif // __WIN32GPIODRIVER_H__
