/// Modbus PDU
///
#pragma once

#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/IPackable.h"

#include "ModbusComms/DataItem.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/ExceptionCode.h"

namespace HamJet {
namespace Comms {
namespace Modbus
{

using TransactionIdentifier = uint16_t;
using UnitIdentifier = uint8_t;


class PDU
{
public:
    /// Function code
    ///
    FunctionCode Function() const { return _code; }

    /// Transaction ID
    /// Strictly this is part of the ADU, not the PDU However, it makes it much
    /// easier to match responses to requests if we include it here
    ///
    TransactionIdentifier TransactionID() const { return _transactionIdentifier; }

    /// @return  The total encoded size of the object's data in bytes.
    ///
    virtual uint32_t EncodedSize() const = 0;

    /// Encode the object's data fields into a buffer.
    ///
    /// @param pbuffer          The buffer to encode the object's data into
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written
    ///
    /// @return  The number of bytes encoded into the buffer
    ///
    virtual int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const = 0;

protected:
    PDU( uint32_t transactionIdentifier, FunctionCode code )
        : _transactionIdentifier( transactionIdentifier ), _code( code )
    {
    }

private:
    const TransactionIdentifier _transactionIdentifier;
    const FunctionCode _code;
};

}
}
}
