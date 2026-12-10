#include "ModbusComms/FunctionCode.h"

using namespace HamJet::Comms;
using namespace HamJet::Comms::Modbus;

FunctionCode Modbus::ExceptionFunctionCode( FunctionCode code )
{
    return static_cast<FunctionCode>( static_cast<uint8_t>( code ) | 0x80 );
}
