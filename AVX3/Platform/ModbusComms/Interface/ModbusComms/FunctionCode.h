/// Modbus function code
/// Note that these are not all supported by our implementation
///

#pragma once

#include <stdint.h>
#include <optional>
#include "ModbusComms/PrimaryTable.h"

namespace HamJet {
namespace Comms {
namespace Modbus
{

enum class FunctionCode : uint8_t
{
    Invalid = 0x0,

    ReadCoils = 0x01,
    ReadDiscreteInputs = 0x02,
    ReadHoldingRegisters = 0x03,
    ReadInputRegisters = 0x04,

    WriteSingleCoil = 0x05,
    WriteSingleRegister = 0x06,

    ReadExceptionStatus = 0x07,
    Diagnostic = 0x08,
    GetComEventCounter = 0x0B,
    GetComEventLog = 0x0C,

    WriteMultipleCoils = 0x0F,
    WriteMultipleRegisters = 0x10,

    ReportServerID = 0x11,

    MaskWriteRegister = 0x16,
    ReadWriteMultipleRegisters = 0x17,
    ReadFIFOQueue = 0x18,

    // Yes, these three all have the same code!
    ReadDeviceIdentification = 0x2B,
    EncapsulatedInterfaceTransport = 0x2B,
    CANOpenGeneralReference = 0x2B,

};

/// Get the exception function code corresponding to a function code
///
FunctionCode ExceptionFunctionCode( FunctionCode code );

/// Get the target Primary Table corresponding to a function code.
/// Returns nullopt if a function code does not target a Table.
///
inline constexpr std::optional<PrimaryTable> TargetTable( FunctionCode code )
{
    switch ( code )
    {
        case FunctionCode::ReadCoils:
        case FunctionCode::WriteSingleCoil:
        case FunctionCode::WriteMultipleCoils:
            return PrimaryTable::Coil;
        case FunctionCode::ReadDiscreteInputs:
            return PrimaryTable::DiscreteInput;
        case FunctionCode::ReadHoldingRegisters:
        case FunctionCode::WriteSingleRegister:
        case FunctionCode::WriteMultipleRegisters:
        case FunctionCode::MaskWriteRegister:
        case FunctionCode::ReadWriteMultipleRegisters:
        case FunctionCode::ReadFIFOQueue:
            return PrimaryTable::HoldingRegister;
        case FunctionCode::ReadInputRegisters:
            return PrimaryTable::InputRegister;
        default:
            return {};
    }
}

}
}
}
