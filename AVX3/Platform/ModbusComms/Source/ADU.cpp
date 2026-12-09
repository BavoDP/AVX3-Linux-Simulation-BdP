/// Modbus ADU (Application Data Unit)
///
/// The Modbus ADU plays a similar role to a CANFrame in ISO11783Comms - i.e.
/// it encodes data to be sent on the wire, or in this case sent by TCP.
/// Note that the ADU does not allocate any storage for the encoded data - this
/// must be provided by the caller.
/// For sending, an ADU is initialised with a Modbus PDU and unit identifier
/// (usually zero). No reference to the PDU is kept, and the data is immediately
/// encoded into the supplied buffer.
/// For receiving, the ADU is initialised with a pointer to the received data.
/// The header is decoded, but the payload PDU data is NOT copied from the received data
/// pointer. This pointer is assumed to be valid for the lifetime of the ADU, and the
/// encoded PDU data can be retrieved using the EncodedPDU() method.
///

#include "HJDataUtilities/BigEndianPacker.h"
#include "HJDataUtilities/BigEndianUnpacker.h"

#include "ModbusComms/ADU.h"

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Data::Utilities;

ADU::InitialisationResult ADU::Initialise( const PDU& pdu, uint8_t unitIdentifier, uint8_t* pbuffer, uint32_t bufferLength )

{
    _encodedADULength = MBAPHeaderLength + FunctionCodeLength + pdu.EncodedSize();
    _pdata = pbuffer;
    InitialisationResult result = InitialisationResult::OK;
    if ( ( pbuffer == nullptr ) || ( bufferLength < _encodedADULength ) )
    {
        // Do nothing
        // Don't DEBUG_ASSERT as this is most likely due to runtime resource
        // limitations, not a programming error.
        _encodedADULength = 0;
        _pdata = nullptr;
        result = InitialisationResult::InsufficientData;
    }
    else
    {
        // Do the encoding!
        BigEndianPacker packer( pbuffer, bufferLength );

        packer.AddUInt16( pdu.TransactionID() );
        packer.AddUInt16( ModbusProtocolIdentifier );
        // The Length field should be the size of the remaining header length (i.e. the Unit Identifier)
        // plus the PDU. In our implementation the FunctionCode is not included
        // in PDU::EncodedSize() so need to add that too.
        packer.AddUInt16( UnitIdentifierLength + FunctionCodeLength + pdu.EncodedSize() );
        packer.AddUInt8( unitIdentifier );

        packer.AddUInt8( (uint8_t) pdu.Function() );

        uint8_t* ppduBuffer = pbuffer + packer.Size();
        uint32_t pduBufferSize = _encodedADULength - packer.Size();
        pdu.PackIntoBytes( ppduBuffer, pduBufferSize );
    }

    return result;
}

ADU::InitialisationResult ADU::Initialise( uint8_t* pdata, uint32_t dataLength )
{
    // Is there enough data to at least unpack the header?
    if ( ( pdata == nullptr ) || ( dataLength < ( MBAPHeaderLength ) ) )
    {
        return InitialisationResult::InsufficientData;
    }
    BigEndianUnpacker unpacker( pdata, dataLength );
    _transactionID = unpacker.GetUInt16();
    uint32_t protocolId = unpacker.GetUInt16();
    if ( protocolId != ModbusProtocolIdentifier )
    {
        // Incorrect protocol
        return InitialisationResult::InvalidProtocol;
    }
    uint32_t length = unpacker.GetUInt16();
    // Now that we know the expected data length, check length again
    if ( dataLength < length )
    {
        return InitialisationResult::InsufficientData;
    }
    _unitID = unpacker.GetUInt8();
    _function = static_cast<FunctionCode>( unpacker.GetUInt8() );

    _pencodedPDU = unpacker.Peek();
    // The "Length" field includes the UnitIdentifier and FunctionCode
    _encodedPDULength =  length - sizeof( UnitIdentifier ) - sizeof( FunctionCode );

    _encodedADULength = MBAPHeaderLength + length - sizeof( UnitIdentifier );
    return InitialisationResult::OK;
}

uint8_t* HamJet::Comms::Modbus::ADU::EncodedADU()
{
    return _pdata;
}
