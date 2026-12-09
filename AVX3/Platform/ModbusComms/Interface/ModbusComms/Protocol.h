/// Modbus Protocol
/// Defines request and response PDUs. The same PDUs are intended to be used
/// for sending and for receiving requests/responses. Since many function codes
/// have the same structure there isn't a one to one mapping between function
/// codes and PDUs.
///

#pragma once

#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/IPackable.h"

#include "ModbusComms/ADU.h"
#include "ModbusComms/PDU.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/ExceptionCode.h"

namespace HamJet {
namespace Comms {
namespace Modbus
{

///
/// Requests
///
class Request : public PDU
{
public:

    /// Create a Request for sending a request
    Request( TransactionIdentifier transactionIdentifier, FunctionCode code, DataItem& firstDataItem, uint16_t addressCount )
        : PDU( transactionIdentifier, code ), _pfirstItem( &firstDataItem ), _address( firstDataItem.Address() ), _addressCount( addressCount )
    {
    }

    /// Create a Request for receiving a request
    Request( TransactionIdentifier transactionIdentifier, FunctionCode code )
        : PDU( transactionIdentifier, code ), _pfirstItem( nullptr ), _address( InvalidDataItemAddress ), _addressCount( 0 )
    {
    }

    /// Pointer to the first data item the request relates to
    ///
    DataItem* FirstItem() const { return _pfirstItem; }

    /// First address to read or write
    ///
    DataItemAddress StartingAddress() const { return _address; }

    /// Quantity of addresses to read or write
    /// Depending on the function code, this is "Quantity of Coils" / "Quantity Of Inputs" / "Quantity of (16-bit) Registers"
    /// Larger registers (e.g. 32-bit) are still a single DataItem, but occupy multiple addresses.
    ///
    uint16_t Quantity() const { return _addressCount; }

    /// When receiving a request, the first data item can be populated post-construction once the request has been validated.
    ///
    void SetFirstItem( DataItem* pitem ) { _pfirstItem = pitem; }

    bool IsRead() const
    {
        const auto code = Function();
        return code == FunctionCode::ReadCoils ||
            code == FunctionCode::ReadDiscreteInputs ||
            code == FunctionCode::ReadHoldingRegisters ||
            code == FunctionCode::ReadInputRegisters;
    }

    bool IsWrite() const
    {
        const auto code = Function();
        // PENDING: ReadWriteMultipleRegisters, MaskWriteRegister are technically also Writes,
        // but we don't currently implement these.
        return code == FunctionCode::WriteSingleCoil ||
            code == FunctionCode::WriteMultipleCoils ||
            code == FunctionCode::WriteSingleRegister ||
            code == FunctionCode::WriteMultipleRegisters;
    }


    /// Decode the object's data fields from the bytes of a buffer.
    ///
    /// @param pbuffer          The buffer to decode the object's data from
    /// @param bufferLength     The number of encoded bytes stored in the buffer
    ///
    /// @return  'true' if the object's data was successfully unpacked, otherwise 'false'
    ///
    virtual bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) = 0;

    /// The maximum number of addresses that can be written or read in a single request
    ///
    static constexpr uint16_t MaximumRequestQuantity( FunctionCode code )
    {
        switch ( code )
        {
            case FunctionCode::ReadCoils:
            case FunctionCode::ReadDiscreteInputs:
                return 2000;
            case FunctionCode::ReadHoldingRegisters:
            case FunctionCode::ReadInputRegisters:
                return 125;
            case FunctionCode::WriteSingleCoil:
            case FunctionCode::WriteSingleRegister:
            case FunctionCode::MaskWriteRegister:
                return 1;
            case FunctionCode::WriteMultipleCoils:
                return 1968;
            case FunctionCode::WriteMultipleRegisters:
                return 123;
            case FunctionCode::ReadExceptionStatus:
            case FunctionCode::Diagnostic:
            case FunctionCode::GetComEventCounter:
            case FunctionCode::GetComEventLog:
            case FunctionCode::ReportServerID:
            case FunctionCode::ReadWriteMultipleRegisters:
            case FunctionCode::ReadFIFOQueue:
            case FunctionCode::ReadDeviceIdentification:
            case FunctionCode::Invalid:
                return 0;
        }

        return 0;
    }

    /// A Request (of any kind) is invalid if the requested quantity is zero, or exceeds the maximum.
    /// Intended to be called by a Server after unpacking the ADU.
    ///
    bool IsValid() const
    {
        return ( _addressCount > 0 ) && ( _addressCount <= MaximumRequestQuantity( Function() ) );
    }

protected:
    DataItem* _pfirstItem;
    DataItemAddress _address;
    uint16_t _addressCount;
};


// All of the read requests have the same structure
class ReadRequest : public Request
{
public:

    using Request::Request;

    /// First address to read
    ///
    DataItemAddress StartingAddress() const { return _address; }

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override { return sizeof( StartingAddress() ) + sizeof( Quantity() ); }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;
};

/// Base class for write requests -see WriteMultipleCoilsRequest and WriteMultipleRegistersRequest
///
class WriteMultipleRequest : public Request
{
public:
    using Request::Request;

    /// Number of bytes of "Output" data following this field
    ///
    virtual uint8_t ByteCount() const = 0;

    /// The "Output" data are not accessed directly - use the "Apply" method
    /// to apply it to the relevant data items

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override { return sizeof( StartingAddress() ) + sizeof( Quantity() ) + sizeof( ByteCount() ) + ByteCount(); }

    /// Apply the requested values to the specified DataItems
    /// Call this with the exact same values as UnpackFromBytes - i.e. buffer including the
    /// Address / Quantity of Registers / ByteCount fields
    ///
    virtual bool Apply( const uint8_t* pbuffer, uint32_t bufferLength ) = 0;
};

class WriteMultipleCoilsRequest : public WriteMultipleRequest
{
public:
    using WriteMultipleRequest::WriteMultipleRequest;

    /// Number of bytes of "Output" data following this field
    ///
    uint8_t ByteCount() const override { return ( ( _addressCount + 7 ) / 8 ); }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    /// @param pbuffer          The buffer to unpack the parameter group from.
    /// @param bufferLength     The number of encoded bytes stored in the buffer.
    ///
    /// @return  'true' if the parameter group was successfully unpacked, otherwise 'false'
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    /// Apply the requested values to the specified DataItems
    /// Call this with the exact same values as UnpackFromBytes - i.e. buffer including the
    /// Address / Quantity of Registers / ByteCount fields
    ///
    bool Apply( const uint8_t* pbuffer, uint32_t bufferLength ) override;
};

class WriteMultipleRegistersRequest : public WriteMultipleRequest
{
public:
    using WriteMultipleRequest::WriteMultipleRequest;


    /// Number of bytes of "Output" data following this field
    ///
    uint8_t ByteCount() const override { return ( _addressCount * 2 ); }


    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    /// Does NOT unpack the "Outputs Value", i.e. the values to be written
    /// - use "ApplyRequest" to do that once the request has been validated.
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    /// Apply the requested values to the specified DataItems
    /// Call this with the exact same values as UnpackFromBytes - i.e. buffer including the
    /// Address / Quantity of Registers / ByteCount fields
    ///
    bool Apply( const uint8_t* pbuffer, uint32_t bufferLength ) override;
};



///
/// Responses
///

/// Base class for responses
class Response : public PDU
{
public:

    /// Create a Response - for sending OR receiving a response
    /// When receiving a response, the firstItem and addressCount parameters
    /// should be set to the *expected* values based on the request.
    /// IsValid will then return false if the response doesn't match
    /// the request.
    ///
    Response( TransactionIdentifier transactionIdentifier, FunctionCode code, DataItem& firstItem, uint16_t addressCount )
        : PDU( transactionIdentifier, code ), _firstItem( firstItem ), _addressCount( addressCount )
    {
    }

    /// Is the response valid, given the expected parameters?
    ///
    virtual bool IsValid( const uint8_t* pbuffer, uint32_t bufferLength ) = 0;

protected:

    DataItem& _firstItem;
    uint16_t _addressCount;

};

class ReadRegisterResponse : public Response
{
public:
    using Response::Response;

    /// The number of bytes of data following this field
    ///
    uint8_t ByteCount() const { return _addressCount * 2;  }

    // The read data isn't accessed directly - use the "Apply" method
    // to apply it to the relevant data items

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override { return sizeof( ByteCount() ) + ByteCount(); }

    /// Pack the fields into bytes and store in the buffer.
    ///
    /// @param pbuffer          The buffer to pack the parameter group into.
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written.
    ///
    /// @return  The number of bytes encoded into the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Is the response valid, given the expected parameters?
    ///
    bool IsValid( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    /// Apply the read values to the specified DataItems
    /// Call this with the exact same values as UnpackFromBytes - i.e. buffer including the
    /// Address / Quantity of Registers / ByteCount fields
    ///
    /// Should only be called if IsValid returns true.
    /// If not valid, this will assert and not apply any values.
    ///
    void Apply( const uint8_t* pbuffer, uint32_t bufferLength );
};

class ReadDiscreteResponse : public Response
{
public:
    using Response::Response;

    /// The number of bytes of data following this field
    ///
    uint8_t ByteCount() const { return ( _addressCount + 7 ) / 8;  }

    // The read data isn't accessed directly - use the "Apply" method
    // to apply it to the relevant data items

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override { return sizeof( ByteCount() ) + ByteCount(); }

    /// Pack the fields into bytes and store in the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Is the response valid, given the expected parameters?
    ///
    bool IsValid( const uint8_t* pbuffer, uint32_t bufferLength ) override;

    /// Apply the read values to the specified DataItems
    /// Call this with the exact same values as UnpackFromBytes - i.e. buffer including the
    /// Address / Quantity of Registers / ByteCount fields
    ///
    /// Should only be called if IsValid returns true.
    /// If not valid, this will assert and not apply any values.
    ///
    void Apply( const uint8_t* pbuffer, uint32_t bufferLength );
};

class WriteMultipleResponse : public Response
{
public:
    using Response::Response;

    /// The first address written
    ///
    DataItemAddress StartingAddress() const { return _firstItem.Address(); }

    /// The number of addresses written
    ///
    uint16_t Quantity() const { return _addressCount; }

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override { return sizeof( StartingAddress() ) + sizeof( Quantity() ); }

    /// Pack the fields into bytes and store in the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Is the response valid, given the expected parameters?
    ///
    bool IsValid( const uint8_t* pbuffer, uint32_t bufferLength ) override;
};


///
/// Excpetion Responses
///

class ExceptionResponse : public PDU
{
public:

    ExceptionResponse( TransactionIdentifier transactionIdentifier, FunctionCode requestFunctionCode, ExceptionCode exception )
        : PDU( transactionIdentifier, ExceptionFunctionCode(requestFunctionCode)), _exceptionCode( exception )
    {
    }

    ExceptionResponse( TransactionIdentifier transactionIdentifier, FunctionCode exceptionFunctionCode )
        : PDU( transactionIdentifier, exceptionFunctionCode), _exceptionCode( ExceptionCode::Invalid )
    {
    }

    /// Exception code
    ///
    ExceptionCode Exception() const { return _exceptionCode; };

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override { return 1;  }

    /// Pack the fields into bytes and store in the buffer.
    ///
    int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Unpack the fields from the bytes stored in a buffer.
    ///
    bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength );

private:
    ExceptionCode _exceptionCode;
};


}
}
}
