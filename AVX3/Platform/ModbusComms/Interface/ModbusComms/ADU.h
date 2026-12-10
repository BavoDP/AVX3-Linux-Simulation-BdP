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

#pragma once


#include <stdint.h>

#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/PDU.h"


namespace HamJet::Comms::Modbus
{

class ADU
{
public:

    static constexpr uint32_t MaxADULength = 260;
    static constexpr uint32_t MBAPHeaderLength = 7;
    static constexpr uint32_t UnitIdentifierLength = 1;
    static constexpr uint32_t FunctionCodeLength = 1;

    static constexpr uint16_t ModbusProtocolIdentifier = 0;

    enum class InitialisationResult
    {
        OK,
        InsufficientData,
        InvalidProtocol,
    };


    /// Create a new ADU
    ///
    ADU() :
        _transactionID(0),
        _unitID(0),
        _function( FunctionCode::Invalid ),
        _encodedADULength( 0 ),
        _encodedPDULength( 0 ),
        _pdata( nullptr ),
        _pencodedPDU( nullptr )
    {
    }

    /// Initialise an ADU for sending.
    /// Will encode the PDU straight away using the supplied buffer
    ///
    /// @param pdu                The PDU to send.
    /// @param unitIdentifier     Unit identifier - used when one server provides access to
    ///                           several remote servers.
    /// @param pbuffer            The buffer to encode into
    /// @param bufferLength         Buffer length
    ///
    /// @return  False if the ADU failed to encode, true otherwise
    ///
    InitialisationResult Initialise( const PDU& pdu, uint8_t unitIdentifier, uint8_t* pbuffer, uint32_t bufferLength );


    /// Initialise an ADU for received messages. The data pointer, pdata, must
    /// be valid for the lifetime of the ADU.
    ///
    /// @param pdata               Received data
    /// @param dataLength          Length of data in bytes
    ///
    /// @return    Whether or not the PDU initialised OK
    ///
    InitialisationResult Initialise( uint8_t* pdata, uint32_t dataLength );

    /// Transaction Identifier. This is a sequaence number for the transaction
    ///
    /// @return   The transaction ID
    ///
    TransactionIdentifier TransactionID() const { return _transactionID; }

    /// Unit Identifier. This is used when a single Modbus server (generally TCP) is
    /// acting as a gateway for multiple other Modbus servers (generally RTU on serial).
    ///
    /// @return   The unit ID
    ///
    uint8_t UnitID() const { return _unitID; }


    /// @return   The function code for this transaction
    ///
    FunctionCode Function() const { return _function; }

    /// @return   The encoded ADU. This is either stored in a local byte array
    ///           or in a datablock buffer.
    ///
    uint8_t* EncodedADU();


    /// @return  The length of the encoded ADU
    ///
    uint16_t EncodedADULength() const { return _encodedADULength; }


    /// @return  Pointer to the encoded PDU
    ///
    const uint8_t* EncodedPDU() const { return _pencodedPDU; }

    /// @return  Length in bytes of the encoded PDU
    ///
    uint16_t EncodedPDULength() const { return _encodedPDULength; }

private:
    uint16_t _transactionID;
    uint8_t _unitID;
    FunctionCode _function;

    uint16_t _encodedADULength;
    uint16_t _encodedPDULength;

    uint8_t* _pdata;
    const uint8_t* _pencodedPDU;
};


}
