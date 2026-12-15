/// Win32 implementation of External Interrupt Drivers.
///

// Includes
#include "HJHAL/Extensions/Win32ExternalInterruptDriver.h"
#include "HJHAL/Extensions/Win32GPIODriver.h"

#include "HJDataUtilities/BitArithmetic.h"

// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace Drivers
{

    Win32ExternalInterruptDriver::Win32ExternalInterruptDriver( Config* pconfigs, uint32_t nconfigs, Win32ExternalInterruptDataHandler& dataHandler )
        : _dataHandler( dataHandler )
    {
        for ( uint_fast8_t i = 0; i < nconfigs; i++ )
        {
            uint_fast16_t port = ( pconfigs[i] & Config::PortMask ) >> BIT_POSN<uint16_t>( Config::PortMask );
            uint_fast16_t channel = ( pconfigs[i] & Config::PinMask ) >> BIT_POSN<uint16_t>( Config::PinMask );
            _TRACE_ASSERT_( channel < MaxExternalInterrupts );
            _TRACE_ASSERT_( port < Win32GPIODriver::MaxPorts );

            // Record the Port for use with Read()
            _interrupts[channel].Port = port;

            // Configure Edge triggering
            if ( ( pconfigs[i] & Config::FallingEdge ) != 0 )
            {
                _interrupts[channel].IsFallingEdge = true;
            }
            if ( ( pconfigs[i] & Config::RisingEdge ) != 0 )
            {
                _interrupts[channel].IsRisingEdge = true;
            }
        }
    }

    bool Win32ExternalInterruptDriver::Read( uint32_t channel, bool& reading ) const
    {
        if ( ( channel < MaxExternalInterrupts ) && ( _interrupts[channel].Port < Win32GPIODriver::MaxPorts ) )
        {
            _dataHandler.Read( _interrupts[channel].Port , channel, reading);
            return true;
        }
        return false;
    }

    bool Win32ExternalInterruptDriver::Arm( uint32_t channel, const ExternalInterruptFunctor& function )
    {
        if ( ( channel < MaxExternalInterrupts ) && ( _interrupts[channel].Port < Win32GPIODriver::MaxPorts ) )
        {
            _dataHandler.ArmInterrupt( (uint16_t)_interrupts[channel].Port, (uint16_t)channel, _interrupts[channel].IsRisingEdge, _interrupts[channel].IsFallingEdge, function );
            return true;
        }
        return false;
    }

    bool Win32ExternalInterruptDriver::Disarm( uint32_t channel )
    {
        if ( ( channel < MaxExternalInterrupts ) && ( _interrupts[channel].Port < Win32GPIODriver::MaxPorts ) )
        {
            _dataHandler.DisarmInterrupt( (uint16_t)_interrupts[channel].Port, (uint16_t)channel );
            return true;
        }
        return false;
    }


    void Win32ExternalInterruptDriver::SetIRQPriority( uint32_t channel, uint8_t preemptionPriority, uint8_t subPriority )
    {
    }
}
}