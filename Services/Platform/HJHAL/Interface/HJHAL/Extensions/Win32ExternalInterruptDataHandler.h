/// A DataHandler for Win32 which uses a PipeDriver to send and receive ExternalInterrupt PipeMessages.
/// All Win32ExternalInterruptDrivers read/write from/to this to get/set their value.
///

#pragma once

// Includes
#include <stdint.h>

#include "Win32IOHWDataHandler.h"
#include "HJHAL/ExternalInterruptDriver.h"


// Defines

// Types
namespace HamJet {
namespace Drivers
{
class Win32ExternalInterruptDataHandler: public HamJet::RTE::Comms::DataHandler
{
public:
    Win32ExternalInterruptDataHandler( Win32IOHWDataHandler& ioDataHandler );
    virtual ~Win32ExternalInterruptDataHandler();

    /// @see DataHandler::Dispatch()
    ///
    bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

    /// @see    DataHandler::Connected()
    ///
    void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {};


    bool Read( uint16_t port, uint16_t pin, bool& reading );

    void ArmInterrupt( uint16_t port, uint16_t pin, bool isRisingEdge, bool isFallingEdge,
                       const ExternalInterruptDriver::ExternalInterruptFunctor& function );
    void DisarmInterrupt( uint16_t port, uint16_t pin);

private:
    struct Reading
    {
        uint16_t Port;
        uint16_t Pin;
        bool IsSet;
        bool IsArmed;
        bool IsRisingEdge;
        bool IsFallingEdge;
        const ExternalInterruptDriver::ExternalInterruptFunctor* pCallback;
    };
    uint8_t _numOfInterruptsArmed;

    static const uint16_t _Invalid = 0xFFFF;
    // _ReadingCapacity >= num ExternalInterrupt pins in use
    static const uint_fast8_t _ReadingCapacity = 64;
    Reading _readings[_ReadingCapacity];

    FormattedPipeDriver<HamJet::Protocols::IPCProtocol::IOPinMessage>* _ppipeDriver;
};

}
}
