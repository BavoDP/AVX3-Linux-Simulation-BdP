/// Modbus Protocol
/// Defines request and response PDUs. The same PDUs are intended to be used
/// for sending and for receiving requests/responses. Since many function codes
/// have the same structure there isn't a one to one mapping between function
/// codes and PDUs.
///
#include "HJDataUtilities/BigEndianPacker.h"
#include "HJDataUtilities/BigEndianUnpacker.h"

#include "ModbusComms/Protocol.h"
#include "ModbusComms/DataItemUtilities.h"


using namespace HamJet::Comms::Modbus;
using namespace HamJet::Data::Utilities;

int32_t ReadRequest::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( bufferCapacity >= EncodedSize() )
    {
        BigEndianPacker packer(pbuffer, bufferCapacity);
        packer.AddUInt16( (uint16_t) StartingAddress() );
        packer.AddUInt16( Quantity() );

        packed = packer.Size();
    }
    return packed;
}

bool ReadRequest::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - message too small!
        return false;
    }
    BigEndianUnpacker unpacker(pbuffer, bufferLength);

    _address = static_cast<DataItemAddress>(unpacker.GetUInt16());
    _addressCount = unpacker.GetUInt16();
    return true;
}

int32_t ExceptionResponse::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( bufferCapacity >= EncodedSize() )
    {
        // Somewhat overkill to use a packer to copy one bytes into an array!
        BigEndianPacker packer(pbuffer, bufferCapacity);
        packer.AddUInt8( (uint8_t) Exception() );

        packed = packer.Size();
    }
    return packed;
}

bool ExceptionResponse::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - message too small!
        return false;
    }
    BigEndianUnpacker unpacker(pbuffer, bufferLength);

    _exceptionCode = static_cast<ExceptionCode>(unpacker.GetUInt8());
    return true;
}

int32_t ReadRegisterResponse::PackIntoBytes( uint8_t * pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( bufferCapacity >= EncodedSize() )
    {
        BigEndianPacker packer( pbuffer, bufferCapacity );
        packer.AddUInt8( ByteCount() );

        DataItemUtilities::PackRegisters( packer, _firstItem, _addressCount );
        packed = packer.Size();
    }
    return packed;
}

bool ReadRegisterResponse::IsValid( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - buffer too small!
        return false;
    }

    BigEndianUnpacker unpacker( pbuffer, bufferLength );

    uint8_t byteCount = unpacker.GetUInt8();

    return ( _addressCount == ( byteCount / 2 ) );
}

void ReadRegisterResponse::Apply( const uint8_t* pbuffer, uint32_t bufferLength )
{
    // Assert and become a no-op if called with an invalid buffer.
    // The caller should have already checked via IsValid.
    if ( bufferLength < EncodedSize() )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    BigEndianUnpacker unpacker( pbuffer, bufferLength );

    uint8_t byteCount = unpacker.GetUInt8();
    if ( _addressCount != ( byteCount / 2 ) )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    DataItemUtilities::UnpackRegisters( unpacker, _firstItem, _addressCount );
}

int32_t ReadDiscreteResponse::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( bufferCapacity >= EncodedSize() )
    {
        BigEndianPacker packer( pbuffer, bufferCapacity );
        packer.AddUInt8( ByteCount() );

        DataItemUtilities::PackDiscrete( packer, _firstItem, _addressCount );

        packed = packer.Size();
    }
    return packed;
}

bool ReadDiscreteResponse::IsValid( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - buffer too small!
        return false;
    }

    BigEndianUnpacker unpacker( pbuffer, bufferLength );

    uint8_t byteCount = unpacker.GetUInt8();
    // Check that the byteCount is sufficient to encode all of the
    // requested discrete values (one per bit), and the buffer length is long
    // enough for ByteCount
    return ( byteCount == ( ( _addressCount + 7 ) / 8 ) );
}

void ReadDiscreteResponse::Apply( const uint8_t * pbuffer, uint32_t bufferLength )
{
    // Assert and become a no-op if called with an invalid buffer.
    // The caller should have already checked via IsValid.
    if ( ( pbuffer == nullptr ) || bufferLength < EncodedSize() )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    BigEndianUnpacker unpacker( pbuffer, bufferLength );

    uint8_t byteCount = unpacker.GetUInt8();
    // Check that the byteCount is sufficient to encode all of the requested discrete values (one per bit)
    if ( ( byteCount != ( ( _addressCount + 7 ) / 8 ) ) )
    {
        // Fail - buffer too small!
        _DEBUG_ASSERT_( false );
        return;
    }

    DataItemUtilities::UnpackDiscrete( unpacker, _firstItem, _addressCount );
}

int32_t WriteMultipleCoilsRequest::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( ( bufferCapacity >= EncodedSize() ) && ( _pfirstItem != nullptr ) )
    {
        BigEndianPacker packer(pbuffer, bufferCapacity);
        packer.AddUInt16( (uint16_t) StartingAddress() );
        packer.AddUInt16( Quantity() );
        packer.AddUInt8( ByteCount() );

        DataItemUtilities::PackDiscrete( packer, *_pfirstItem, _addressCount );

        packed = packer.Size();
    }
    return packed;
}

bool WriteMultipleCoilsRequest::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - message too small!
        return false;
    }
    BigEndianUnpacker unpacker(pbuffer, bufferLength);

    _address = static_cast<DataItemAddress>(unpacker.GetUInt16());
    _addressCount = unpacker.GetUInt16();
    uint8_t byteCount = unpacker.GetUInt8();
    // Don't unpack the register values - that is done in ApplyRequest

    return ( ByteCount() == byteCount );
}

bool WriteMultipleCoilsRequest::Apply( const uint8_t * pbuffer, uint32_t bufferLength )
{
    if ( ( bufferLength < EncodedSize() ) || ( _pfirstItem == nullptr ) )
    {
        // Fail - message too small!
        return false;
    }
    BigEndianUnpacker unpacker(pbuffer, bufferLength);

    DataItemAddress address = static_cast<DataItemAddress>(unpacker.GetUInt16());
    uint16_t addressCount = unpacker.GetUInt16();
    uint8_t byteCount = unpacker.GetUInt8();
    bool valid = ( ByteCount() == byteCount ) && ( StartingAddress() == address ) &&
                 ( Quantity() == addressCount ) && ( _pfirstItem->Address() == address );
    if ( valid )
    {
        DataItemUtilities::UnpackDiscrete( unpacker, *_pfirstItem, _addressCount );
    }
    return valid;
}

int32_t WriteMultipleRegistersRequest::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( ( bufferCapacity >= EncodedSize() ) && ( _pfirstItem != nullptr ) )
    {
        BigEndianPacker packer(pbuffer, bufferCapacity);
        packer.AddUInt16( (uint16_t) StartingAddress() );
        packer.AddUInt16( Quantity() );
        packer.AddUInt8( ByteCount() );

        DataItemUtilities::PackRegisters( packer, *_pfirstItem, _addressCount );

        packed = packer.Size();
    }
    return packed;
}

bool WriteMultipleRegistersRequest::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - message too small!
        return false;
    }
    BigEndianUnpacker unpacker(pbuffer, bufferLength);

    _address = static_cast<DataItemAddress>(unpacker.GetUInt16());
    _addressCount = unpacker.GetUInt16();
    uint8_t byteCount = unpacker.GetUInt8();
    // Don't unpack the register values - that is done in ApplyRequest

    return ( ByteCount() == byteCount );
}

bool WriteMultipleRegistersRequest::Apply( const uint8_t * pbuffer, uint32_t bufferLength )
{
    if ( ( bufferLength < EncodedSize() ) || ( _pfirstItem == nullptr ) )
    {
        // Fail - message too small!
        return false;
    }
    BigEndianUnpacker unpacker(pbuffer, bufferLength);

    DataItemAddress address = static_cast<DataItemAddress>(unpacker.GetUInt16());
    uint16_t addressCount = unpacker.GetUInt16();
    uint8_t byteCount = unpacker.GetUInt8();

    bool valid = ( ByteCount() == byteCount ) && ( StartingAddress() == address ) &&
                 ( Quantity() == addressCount ) && ( _pfirstItem->Address() == address );

    if ( valid )
    {
        DataItemUtilities::UnpackRegisters( unpacker, *_pfirstItem, _addressCount );
    }
    return valid;
}


int32_t WriteMultipleResponse::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    int32_t packed = 0;
    if ( bufferCapacity >= EncodedSize() )
    {
        BigEndianPacker packer( pbuffer, bufferCapacity );
        packer.AddUInt16( (uint16_t)StartingAddress() );
        packer.AddUInt16( Quantity() );

        // Only the address and quantity are included in the response.

        packed = packer.Size();
    }
    return packed;
}

bool WriteMultipleResponse::IsValid( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < EncodedSize() )
    {
        // Fail - message too small!
        return false;
    }

    BigEndianUnpacker unpacker( pbuffer, bufferLength );
    DataItemAddress startingAddress = static_cast<DataItemAddress>( unpacker.GetUInt16() );
    uint16_t addressCount = unpacker.GetUInt16();

    DataItem *pitem = &_firstItem;

    return ( startingAddress == StartingAddress() ) && ( addressCount == Quantity() );
}
