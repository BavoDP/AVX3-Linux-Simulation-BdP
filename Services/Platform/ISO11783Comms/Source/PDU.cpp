/// PDU function implementation
///

// Includes
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDU.h"


// Defines & Macros
using namespace HamJet::Comms;
using namespace HamJet::RTE::Collections;

using HamJet::Protocols::BaseProtocol::IParameterGroup;
using namespace HamJet::Protocols::ISO11783Protocol;


namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    // External Functions & Data

    // Global data

    // Local data

    // Constant data

    // Local Functions

    // Class Implementation

    /// Initialise a PDU for sending.
    /// Storage for the data will be obtained when EncodeParameterGroup is called
    ///
    void PDU::Initialise( const IParameterGroup& parameterGroup,
                          Address destinationAddress )
    {
        Reset();

        _pgn = parameterGroup.PGN();
        _priority = static_cast<HamJet::Protocols::ISO11783Protocol::Priority>( parameterGroup.Priority() );
        _destinationAddress = destinationAddress;
        _timestamp = HamJet::RTE::Timing::SystemTick::GetTickCount();
        _forceFastPacket = parameterGroup.IsFastPacket();

        _isEncoded = false;
    }


    /// Initialise a PDU for sending by passing a pointer to already encoded
    /// data. This interface is intended to be used in managed code (e.g. C#).
    ///
    bool PDU::Initialise( uint32_t pgn, uint_fast8_t priority, const uint8_t* pdata,
                          uint32_t dataLength, bool forceFastPacket, Address destinationAddress )
    {
        Reset();

        _pgn = pgn;
        _priority = static_cast<HamJet::Protocols::ISO11783Protocol::Priority>(priority);
        _destinationAddress = destinationAddress;
        _timestamp = HamJet::RTE::Timing::SystemTick::GetTickCount();
        _forceFastPacket = forceFastPacket;

        uint32_t dataCapacity = 0;
        uint8_t* pdataLocal = GetDataPointer( dataLength, dataCapacity );
        if ( ( dataCapacity < dataLength ) || ( pdataLocal == nullptr ) )
        {
            // Not enough space or didn't get a data block
            _DEBUG_ASSERT_( dataCapacity < dataLength );
            return false;
        }

        memcpy( pdataLocal, pdata, dataLength );
        _encodedParameterGroupLength = dataLength;
        _isEncoded = true;
        return true;
    }


    /// Initialise a PDU for received frames. Claims a datablock if the expected length is > 8.
    /// Warning: Be sure to check the _pdatablock for nullptr before you use it!
    ///
    bool PDU::Initialise( uint32_t pgn, Address destinationAddress, Address sourceAddress,
                          uint32_t expectedDataLength, uint32_t timestamp )
    {
        Reset();

        _timestamp = timestamp;
        _pgn = pgn;
        _destinationAddress = destinationAddress;
        _sourceAddress = sourceAddress;

        AcquireStorage( expectedDataLength );

        if ( _storageCapacity < expectedDataLength )
        {
            // Not enough space or didn't get a data block
            _DEBUG_ASSERT_( _storageCapacity < expectedDataLength );
            // Leave is initialised as false
            return false;
        }
        return true;
    }

    /// Initialise a PDU for received frames. Claims a datablock if the dataLength is > 8.
    /// Warning: Be sure to check the _pdatablock for nullptr before you use it!
    ///
    bool PDU::Initialise( uint32_t pgn,
                          const uint8_t* pdata, uint32_t dataLength,
                          uint32_t timestamp )
    {
        Reset();

        _timestamp = timestamp;
        _pgn = pgn;

        AcquireStorage( dataLength );

        if ( _storageCapacity < dataLength )
        {
            // Not enough space or didn't get a data block
            _DEBUG_ASSERT_( dataLength <= _storageCapacity );
            // Leave is initialised as false
            return false;
        }

        uint32_t dataCapacity = 0;
        uint8_t* pdataLocal = GetDataPointer( dataLength, dataCapacity );
        if ( ( dataCapacity < dataLength ) || ( pdataLocal == nullptr ) )
        {
            // Not enough space or didn't get a data block
            _DEBUG_ASSERT_( dataCapacity < dataLength );
            return false;
        }

        memcpy( pdataLocal, pdata, dataLength );
        _encodedParameterGroupLength = dataLength;
        _isEncoded = true;

        return true;
    }


    /// @return  True if the parameter group has requested to be sent
    ///          using the NMEA2000 fast-packet algorithm, regardless
    ///          of size, False otherwise.
    ///
    bool PDU::IsFastPacket() const
    {
        return _forceFastPacket;
    }


    /// Encode a Parameter Group into a packed set of bytes.
    ///
    /// @param pparameterGroup  The parameter group to encode.
    ///
    /// @return  True if the parameter group has been successfully encoded, False otherwise.
    ///
    bool PDU::EncodeParameterGroup( const HamJet::Protocols::BaseProtocol::IParameterGroup& parameterGroup )
    {
        if ( _isEncoded == true )
        {
            // Already encoded
            return true;
        }

        uint32_t dataCapacity = 0;
        uint8_t* pdata = GetDataPointer( parameterGroup.EncodedSize(), dataCapacity );
        _storageCapacity = dataCapacity;
        if ( pdata == nullptr )
        {
            // Do nothing
            // Don't DEBUG_ASSERT as this is most likely due to runtime resource
            // limitations, not a programming error.
        }
        else
        {
            // Do the encoding!
            parameterGroup.PackIntoBytes( pdata, dataCapacity );
            _encodedParameterGroupLength = parameterGroup.EncodedSize();
            _TRACE_ASSERT_( _encodedParameterGroupLength <= dataCapacity );
            _isEncoded = true;
        }

        return _isEncoded;
    }

    /// @return   The encoded parameter group data. This is either stored in a local byte array
    ///           or in a datablock buffer.
    ///
    const uint8_t* PDU::EncodedParameterGroup() const
    {
        return Data();
    }

    /// Add a byte to the encoded parameter group data store.
    ///
    /// @param index  The index of the data store to add the byte to.
    /// @param psourceByte  A pointer to the source byte to add.
    ///
    void PDU::AddByte(uint32_t index, uint8_t sourceByte)
    {
        uint8_t* pdata = Data();

        // Even if this is just an 8-bit PDU with local data storage,
        // pdata will be null if storage hasn't been allocated yet
        if ( pdata != nullptr )
        {
            if ( index < _storageCapacity )
            {
                pdata[index] = sourceByte;
                if ( _encodedParameterGroupLength <= index )
                {
                    _encodedParameterGroupLength++;
                }
            }
        }
    }


    void PDU::ReleaseDatablock()
    {
        if ( _pdatablockBuffer != nullptr )
        {
            _storageCapacity = 0;

            // -:PDUDBOWNERCLAIM:- Release the claim made in Initialise() OR GetDataPointer()...
            // The PDU itself is being released back into the wild OR is being cleared of stale data ( via Reset() ) - ENSURE that the
            // DataBlock Buffer is released...
            while ( !_pdatablockBuffer->ReleaseClaim() )
            {
                // try again
            }
            _pdatablockBuffer = nullptr;
        }
    }


    /// Clear out any stale local data from previous use of this
    /// PDU buffer.
    ///
    void PDU::Reset()
    {
        _isEncoded = false;
        _forceFastPacket = false;
        _priority = HamJet::Protocols::ISO11783Protocol::Priority::PriorityDefault;
        _pgn = static_cast<uint32_t>( PGNumber::PGNumberInvalid );
        _destinationAddress = Address::AddressNull;
        _sourceAddress = Address::AddressNull;
        _encodedParameterGroupLength = 0;
        _storageCapacity = 0;
        ReleaseDatablock();
    }

    uint8_t* PDU::Data() const
    {
        if ( _storageCapacity == 0 )
        {
            // Storage not allocated yet
            return nullptr;
        }
        else if ( _storageCapacity > MaxSingleFramePDULength )
        {
            _TRACE_ASSERT_( _pdatablockBuffer != nullptr );
            return _pdatablockBuffer->DataContent().Data();
        }
        else
        {
            return (uint8_t*)_data;
        }
    }

    void PDU::AcquireStorage( uint32_t requiredSize )
    {
        if ( requiredSize > MaxConnectedModePDULength )
        {
            // Whoah, way too big!
            _DEBUG_ASSERT_( false );
            _storageCapacity = 0;
        }
        else if ( requiredSize > MaxSingleFramePDULength )
        {
            // Fast Packet or connected mode - need a data block
            if ( _pdatablockBuffer == nullptr )
            {
                // Haven't already claimed
                if ( requiredSize > MaxFastPacketPDULength )
                {
                    // -:PDUDBOWNERCLAIM:- Search on this text to find all matching un-claims...
                    _pdatablockBuffer = DataLink::ConnectedModeDatablockPool::Claim();
                }
                else
                {
                    // -:PDUDBOWNERCLAIM:- Search on this text to find all matching un-claims...
                    _pdatablockBuffer = DataLink::FastPacketDatablockPool::Claim();
                }
            }

            if ( _pdatablockBuffer != nullptr )
            {
                _storageCapacity = _pdatablockBuffer->DataContent().Capacity();
            }
            else
            {
                // No datablock no dataCapacity!
                _storageCapacity = 0;
            }
        }
        else
        {
            // Just a regular 8-bit PDU
            _storageCapacity = sizeof( _data );
        }
    }

    uint8_t* PDU::GetDataPointer( uint32_t encodedSize, uint32_t &dataCapacity )
    {
        uint8_t* pdata = Data();
        // If storage has not yet been acquired, do that now
        // Otherwise use whatever storage has already been acquired
        // - this may be less than encodedSize
        if ( pdata == nullptr )
        {
            AcquireStorage( encodedSize );
            pdata = Data();
        }
        dataCapacity = _storageCapacity;
        return pdata;
    }

}
}
}
