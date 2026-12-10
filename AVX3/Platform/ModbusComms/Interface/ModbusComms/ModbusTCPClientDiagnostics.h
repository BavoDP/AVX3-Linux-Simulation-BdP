/// Modbus TCP Client Diagnostics interface
///
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"
#include "HamRTime/Timing/SystemTick.h"

#include "ModbusComms/ExceptionCode.h"

#pragma once

namespace HamJet::Comms::Modbus
{

class ModbusTCPClientDiagnostics
{
public:
    ModbusTCPClientDiagnostics() :
    _cycleTimeDiagnostic( HamJet::RTE::Timing::SystemTick::GetTickCount )
    {
    }

    /// Unable to connect to the server, due to experiencing persistent failures to send.
    /// This could be due to a cable unplugged, server offline, incorrect TCP/IP configuration etc.
    ///
    virtual bool HasConnectionFault() const { return false; }

    /// We are experiencing intermittent failures to send data
    ///
    virtual bool HasIntermittentConnection() const { return false; }

    /// We are able to connect to the server, but communications are unreliable.
    ///
    virtual bool HasCommunicationFault() const { return false; }

    /// Internal fault with the client
    ///
    virtual bool HasInternalFault() const { return false; }

    /// How many requests timed out or returned an exception during the
    /// last read cycle. Note that this will likely return "0" if HasCommsFault = true
    ///
    virtual uint32_t LastCycleRequestErrors() const { return UINT32_MAX; }

    /// How long it took to complete the last read cycle, in ticks (ms)
    /// Includes the time spent during inter-read delays, as well as the actual "work" time.
    ///
    const HamJet::RTE::Diagnostics::IntervalDiagnostic& CycleTime() const { return _cycleTimeDiagnostic; }

    /// How many Read Request it takes to read the whole Modbus server
    ///
    virtual uint16_t CycleReadCount() const { return 0; }

    /// How long a delay (in ms) is applied between subsequent reads
    /// in order to achieve the desired cycle time
    ///
    virtual HamJet::Types::HJTypes::TimeInterval InterReadDelay() const { return 0; }

    /// How many unexpected ADUs have been received
    ///
    virtual uint32_t UnexpectedADUs() const { return UINT32_MAX; }

    /// How many exception responses have been received EVER. The most likely cause of
    /// exceptions is requesting to read / write registers that don't exist
    ///
    virtual uint32_t ExceptionCount() const { return UINT32_MAX; }

    /// Exception code of the last exception
    ///
    virtual ExceptionCode LastException() const { return ExceptionCode::Invalid; }

    /// Server IP address
    /// PENDING: This should be of type IPv4Address, but we don't support sending structs via diagnostics
    /// Instead, encode as a uint32, where the LSB is Address0 and MSB is Address3, etc.
    ///
    virtual uint32_t ServerIPAddress() const { return 0; }

    /// Server Port
    virtual uint16_t ServerPort() const { return 0; }

protected:
    HamJet::RTE::Diagnostics::IntervalDiagnostic _cycleTimeDiagnostic;

};

static ModbusTCPClientDiagnostics DefaultModbusTCPClientDiagnostics;

}
