/// Provides definition of physical layer CAN Frame (wot goes over the wire).
///

#pragma once

// Includes
#include <stdint.h>
#include <string.h>
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

// Types

namespace HamJet::Protocols::BaseProtocol
{
    /// A single CAN frame.
    ///
    class CANFrame
    {

    public:
        /// Create a new, empty CAN frame
        ///
        CANFrame() :
            _identifier( 0 ),
            _dlc( 0 ),
            _sourceCANPort( 0 ),
            _receivedPortIndex( 0 ),
            _data{ 0 },
            _timeStamp( 0 )
        { }

        /// Create a new CAN frame with the specified Identifier
        ///
        explicit CANFrame( uint32_t identifier ) :
            _identifier( identifier ),
            _dlc( 0 ),
            _sourceCANPort( 0 ),
            _receivedPortIndex( 0 ),
            _data{ 0 },
            _timeStamp( 0 )
        { }

        /// The capacity of the data byte array.
        ///
        static const uint_fast8_t DataCapacity = 8;

        uint32_t Identifier() const
        {
            return _identifier;
        }
        void SetIdentifier( uint32_t identifier )
        {
            _identifier = identifier;
        }

        bool IsStandardIdentifier() const
        {
            return IsStandardIdentifier( _identifier );
        }
        void SetStandardIdentifier( uint32_t identifier )
        {
            _identifier = (identifier & StandardIdentifierMask) | StandardIdentifierBit;
        }
        void SetExtendedIdentifier( uint32_t identifier )
        {
            _identifier = (identifier & ExtendedIdentifierMask) & ~StandardIdentifierBit;
        }

        static constexpr bool IsStandardIdentifier( uint32_t identifier )
        {
            return ( identifier & StandardIdentifierBit ) != 0;
        }

        uint_fast8_t DLC() const
        {
            return _dlc;
        }
        void SetDLC( uint_fast8_t dlc )
        {
            if ( dlc <= DataCapacity )
            {
                _dlc = dlc;
            }
        }

        uint8_t SourceCANPort() const
        {
            return _sourceCANPort;
        }
        void SetSourceCANPort( uint8_t sourceCANPort )
        {
            _sourceCANPort = sourceCANPort;
        }

        uint8_t ReceivedPortIndex() const
        {
            return _receivedPortIndex;
        }
        void SetReceivedPortIndex( uint8_t receivedPortIndex )
        {
            _receivedPortIndex = receivedPortIndex;
        }

        uint8_t* Data()
        {
            return _data;
        }
        uint32_t DataLow() const
        {
            return *((uint32_t*)_data);
        }
        uint32_t DataHigh() const
        {
            return *((uint32_t*)&_data[4]);
        }
        const uint8_t* PeekData() const
        {
            return _data;
        }
        void SetData( const uint8_t* pdata, uint8_t dataLength )
        {
            _DEBUG_ASSERT_( dataLength <= DataCapacity );

            if ( dataLength > DataCapacity )
            {
                dataLength = DataCapacity;
            }

            memcpy( _data, pdata, dataLength );
            _dlc = dataLength;
        }

        uint32_t TimeStamp() const
        {
            return _timeStamp;
        }
        void SetTimeStamp( uint32_t time )
        {
            _timeStamp = time;
        }

    private:
        /// 29-bit (Extended) CAN Identifier, or
        /// 11-bit (Standard) CAN Identifier
        /// the MSB is use to signal which identifier is used for the frame:
        ///    - set indicating 11bit/Standard and
        ///    - clear indicating 29bit/Extended
        ///
        uint32_t _identifier;
        static constexpr uint32_t StandardIdentifierBit = 0x80000000;
        static constexpr uint32_t StandardIdentifierMask = 0x7FF;
        static constexpr uint32_t ExtendedIdentifierMask = 0x1FFFFFFF;

        /// Data Length Code which gives the number of data bytes
        /// with valid data.
        ///
        uint8_t _dlc;

        uint8_t _sourceCANPort;

        /// ReceivedPortIndex, is an identifier of the physical CAN bus (or station) where the frame was received.
        /// For most of the unit this Id is just zero. In a CANDriver that implements 2 physical CAN bus,
        /// the frame may be fetched in either of the physical CAN Bus. The ReceivedPortIndex identifies where
        /// the CANFrame was fetched.
        ///
        uint8_t _receivedPortIndex;

        /// Data byte array for storing 8 bytes.
        ///
        uint8_t _data[DataCapacity];

        /// The time (Tick count) at the moment the frame identifier and data were populated in the driver.
        ///
        uint32_t _timeStamp;

    };

}
