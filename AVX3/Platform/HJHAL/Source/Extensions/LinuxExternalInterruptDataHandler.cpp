/// A DataHandler for Linux which uses a PipeDriver to send ExternalInterrupt PipeMessages.
/// All LinuxExternalInterruptDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxExternalInterruptDataHandler.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;

namespace HamJet {
namespace Drivers
{

/// LinuxExternalInterruptDataHandler Constructor
///
LinuxExternalInterruptDataHandler::LinuxExternalInterruptDataHandler( LinuxIOHWDataHandler& ioDataHandler )
{
    _ppipeDriver = new FormattedPipeDriver<IPCProtocol::IOPinMessage>( ioDataHandler.Pipe(), BaseProtocol::MessageFormat::IOPin );

    ioDataHandler.Register( *this );

    // Init the list of readings as invalid ie overwriteable
    for ( uint_fast8_t i = 0; i < _ReadingCapacity; i++ )
    {
        _readings[i] = { _Invalid, _Invalid, false };
    }
    _numOfInterruptsArmed = 0;
}

LinuxExternalInterruptDataHandler::~LinuxExternalInterruptDataHandler()
{
    delete _ppipeDriver;
}


/// Called by LinuxIOHWDataHandler when data received event is triggered
///
bool LinuxExternalInterruptDataHandler::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
{
    if ( ( _ppipeDriver != nullptr ) && _ppipeDriver->Dispatch( psource, pbuffer, count ) )
    {
        // Grab the message and update our internal model of the pins
        IPCProtocol::IOPinMessage Message;
        int readCount = _ppipeDriver->Read( &Message );

        if ( readCount > 0 )
        {
            for ( uint_fast8_t i = 0; i < _ReadingCapacity; i++ )
            {
                if ( ( _readings[i].Port == Message.Port ) && ( _readings[i].Pin == Message.Channel ) )
                {
                    if ( ( _readings[i].IsArmed ) && ( _readings[i].pCallback != nullptr ) )
                    {
                        if ( _readings[i].IsSet && !Message.IsSet && _readings[i].IsFallingEdge )
                        {
                            ( *( _readings[i].pCallback ) )( i );
                        }
                        if ( !_readings[i].IsSet && Message.IsSet && _readings[i].IsRisingEdge )
                        {
                            ( *( _readings[i].pCallback ) )( i );
                        }
                    }

                    _readings[i].IsSet = Message.IsSet;
                }
            }
        }
    }

    return true;
}

bool LinuxExternalInterruptDataHandler::Read( uint16_t port, uint16_t pin, bool& reading )
{
    for ( uint_fast8_t i = 0; i < _ReadingCapacity; i++ )
    {
        if ( _readings[i].Port == port )
        {
            if ( _readings[i].Pin == pin )
            {
                reading = _readings[i].IsSet;
                return true;
            }
        }
    }
    // no reading in list
    return false;
}

void LinuxExternalInterruptDataHandler::ArmInterrupt( uint16_t port, uint16_t pin, bool isRisingEdge, bool isFallingEdge, const ExternalInterruptDriver::ExternalInterruptFunctor& function )
{
    bool success = false;
    for ( uint_fast8_t i = 0; i < _ReadingCapacity; i++ )
    {
        // Rearm an existing interrupt
        if ( (_readings[i].Port == port) && ( _readings[i].Pin == pin ) )
        {
            _readings[i].IsArmed = true;
            _readings[i].IsFallingEdge = isFallingEdge;
            _readings[i].IsRisingEdge = isFallingEdge;
            _readings[i].pCallback = &function;
            success = true;
        }
    }
    if ( !success && _numOfInterruptsArmed < _ReadingCapacity )
    {
        _readings[_numOfInterruptsArmed].Port = port;
        _readings[_numOfInterruptsArmed].Pin = pin;
        _readings[_numOfInterruptsArmed].IsArmed = true;
        _readings[_numOfInterruptsArmed].IsFallingEdge = isFallingEdge;
        _readings[_numOfInterruptsArmed].IsRisingEdge = isRisingEdge;
        _readings[_numOfInterruptsArmed].pCallback = &function;
        _numOfInterruptsArmed++;
    }
}

void LinuxExternalInterruptDataHandler::DisarmInterrupt( uint16_t port, uint16_t pin )
{
    for ( uint_fast8_t i = 0; i < _ReadingCapacity; i++ )
    {
        if ( ( _readings[i].Port == port ) && ( _readings[i].Pin == pin ) )
        {
            _readings[i].IsArmed = false;
            _readings[i].pCallback = nullptr;
        }
    }
}

}
}
