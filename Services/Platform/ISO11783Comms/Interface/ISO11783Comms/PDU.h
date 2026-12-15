/// Header file describing PDU (Protocol Data Unit) class.
///

#pragma once

// Includes
#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Protocol/PGN.h"
#include "ISO11783Protocol/CANFrame.h"

#include "HJDataLinkComms/DatablockBuffer.h"


// Defines & Macros

// Types

namespace HamJet::Comms::ISO11783
{
    typedef uint8_t NetworkReference;

    /// A PDU (Protocol Data Unit) contains a ParameterGroup and
    /// meta data that describes how to send the data to its destination.
    /// Derived from Buffer so it can be stored in buffer queues and
    /// buffer pools.
    ///
    class PDU
    {
    public:

        static const uint32_t MaxSingleFramePDULength = 8;

        static const uint32_t MaxFastPacketPDULength = 223;

        static const uint32_t MaxConnectedModePDULength = 1785;

        /// Create a new PDU
        ///
        PDU() : _isEncoded(false), _forceFastPacket(false),
                _priority( HamJet::Protocols::ISO11783Protocol::Priority::PriorityDefault ),
                _destinationAddress( HamJet::Protocols::ISO11783Protocol::Address::AddressNull ),
                _sourceAddress( HamJet::Protocols::ISO11783Protocol::Address::AddressNull ),
                _sourceNetwork( 0 ),
                _pgn( static_cast<uint32_t>( HamJet::Protocols::ISO11783Protocol::PGNumber::PGNumberInvalid ) ),
                _encodedParameterGroupLength( 0 ), _storageCapacity( 0 ),
                _pdatablockBuffer( nullptr ), _timestamp( 0 )
        { }

        /// Initialise a PDU for sending.
        ///
        /// @param parameterGroup       The parameter group to send.
        /// @param destinationAddress   The network address of the desired destination of the parameter group.
        ///
        void Initialise( const HamJet::Protocols::BaseProtocol::IParameterGroup& parameterGroup,
                         HamJet::Protocols::ISO11783Protocol::Address destinationAddress );

        /// Initialise a PDU for sending by passing a pointer to already encoded
        /// data. This interface is intended to be used in managed code (e.g. C#), and the intention
        /// is that the pgn, priority, encodedSize and isFastPacket parameters are determined by calling the
        /// appropriate methods from the C# parameter group object.
        ///
        /// @param pgn                 PGN of the parameter group to send.
        /// @param priority            The Priority of the parameter group to send.
        /// @param pdata               Pointer to the encoded parameter group.
        /// @param encodedSize         Size in bytes of the encoded parameter group.
        /// @param isFastPacket        Send this parameter group using the fast-packet protocol.
        /// @param destinationAddress  The network address of the desired destination of the parameter group.
        ///
        /// @return    Whether or not the PDU initialised OK
        ///
        bool Initialise( uint32_t pgn,
                         uint_fast8_t priority,
                         const uint8_t* pdata,
                         uint32_t encodedSize, bool isFastPacket,
                         HamJet::Protocols::ISO11783Protocol::Address destinationAddress );

        /// Initialise a PDU for received frames. Claim a datablock if the expected length is > 8.
        ///
        /// @param pgn                 The parameter group number of the received frame.
        /// @param destinationAddress  The network address of the desired destination of the parameter group.
        /// @param sourceAddress       The network address of the source of the parameter group.
        /// @param expectedDataLength  The expected number of bytes that this PDU will need to be able to hold.
        /// @param timestamp           Timestamp of this PDU.
        ///
        /// @return    Whether or not the PDU initialised OK
        ///
        bool Initialise( uint32_t pgn,
                         HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                         uint32_t expectedDataLength,
                         uint32_t timestamp );

        /// Initialise a PDU for received frames.
        ///
        /// @param pgn                 The parameter group number of the received frame.
        /// @param pdata               Pointer to the encoded parameter group.
        /// @param dataLength          Size in bytes of the encoded parameter group.
        /// @param timestamp           Timestamp of this PDU.
        ///
        /// @return    Whether or not the PDU initialised OK
        ///
        bool Initialise( uint32_t pgn,
                         const uint8_t* pdata, uint32_t dataLength,
                         uint32_t timestamp );

        /// @return  The ISO11783Protocol priority of the parameter group
        ///
        HamJet::Protocols::ISO11783Protocol::Priority Priority() const { return _priority; }

        /// @return  The parameter group number
        ///
        uint32_t PGN() const { return _pgn; }

        /// @return  true for PG's that were CodeGen'd with a use11bitPGN="true" xml attribute
        /// This indicates the PG is not an ISO11783 pg, and bypasses the ISO11783 and NMEA2000 protocol
        /// stack to send/receive this PG as 'Standard' (11 bit ID) CAN Frames
        ///
        bool Is11bitPGN() const { return ( _pgn & 0x80000000 ) != 0; }

        /// @return  The network address of the destination of the parameter group
        ///
        HamJet::Protocols::ISO11783Protocol::Address DestinationAddress() const { return _destinationAddress; }

        /// @return  The network address of the source of the parameter group
        ///
        HamJet::Protocols::ISO11783Protocol::Address SourceAddress() const { return _sourceAddress; }

        /// @return  The source network of this PDU
        ///
        NetworkReference SourceNetwork() const { return _sourceNetwork; }

        /// @return  The source CAN Port of this PDU
        ///
        uint8_t SourceCANPort() const { return _sourceCANPort; }

        /// @return  True if the parameter group is to be sent using the NMEA2000 fast-packet
        ///          algorithm, False otherwise.
        ///
        bool IsFastPacket() const;

        /// Set the source address of a PDU
        ///
        /// @param sourceAddress  Source address to assign to the PDU
        ///
        void SetSourceAddress( HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) { _sourceAddress = sourceAddress; }

        /// Set the source network of a PDU
        ///
        /// @param sourceNetwork  Source network to assign to the PDU
        ///
        void SetSourceNetwork( NetworkReference sourceNetwork ) { _sourceNetwork = sourceNetwork; }

        /// Set the source CAN Port of a PDU
        ///
        /// @param sourceCANPort  Source CAN Port to assign to the PDU
        ///
        void SetSourceCANPort( uint8_t sourceCANPort ) { _sourceCANPort = sourceCANPort; }

        /// Encode a Parameter Group into a packed set of bytes.
        ///
        /// @param parameterGroup  The parameter group to encode.
        ///
        /// @return  True if the parameter group has been successfully encoded, False otherwise.
        ///
        bool EncodeParameterGroup( const HamJet::Protocols::BaseProtocol::IParameterGroup& parameterGroup );

        /// @return   The encoded parameter group data. This is either stored in a local byte array
        ///           or in a datablock buffer.
        ///
        const uint8_t* EncodedParameterGroup() const;

        /// @return  The length of the encoded parameter group
        ///
        uint16_t EncodedParameterGroupLength() const { return _encodedParameterGroupLength; }

        /// @return the timestamp of a PDU
        ///
        uint32_t Timestamp() const { return _timestamp; }

        /// Add a byte to the encoded parameter group data store.
        ///
        /// @param index  The index of the data store to add the byte to.
        /// @param sourceByte  A byte to add.
        ///
        void AddByte( uint32_t index, uint8_t sourceByte );

        /// Release use of the Datablock inside this PDU (if there is one) by
        /// calling its 'ReleaseClaim' function.
        ///
        void ReleaseDatablock();

        /// @return   The area for encoding parameter group data. This is either stored in a local
        ///           byte array or in a datablock buffer.
        ///
        uint8_t* GetDataPointer( uint32_t encodedSize, uint32_t &dataCapacity );

    private:
        /// Clear out any stale local data from previous use of this
        /// PDU buffer.
        ///
        void Reset();

        /// @return   The area for encoding parameter group data. This is either stored in a local
        ///           byte array or in a datablock buffer.
        ///
        uint8_t* Data() const;

        void AcquireStorage( uint32_t requiredSize );

        bool _isEncoded;
        bool _forceFastPacket;
        HamJet::Protocols::ISO11783Protocol::Priority _priority;
        HamJet::Protocols::ISO11783Protocol::Address _destinationAddress;
        HamJet::Protocols::ISO11783Protocol::Address _sourceAddress;
        NetworkReference _sourceNetwork;
        uint8_t _sourceCANPort;
        uint32_t _pgn;

        uint16_t _encodedParameterGroupLength;
        uint16_t _storageCapacity;

        uint8_t _data[8];
        HamJet::Comms::DataLink::IDatablockBuffer* _pdatablockBuffer;

        uint32_t _timestamp;

    };

}
// namespace HamJet::Comms::ISO11783
