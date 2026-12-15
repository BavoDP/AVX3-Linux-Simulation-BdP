/// Xsens XBus protocol
/// For a full description of the protocol, see
/// \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation\2018-06 Xsens Driver Development\MT Software Suite 4.8\Documentation\MT_LowLevelCommunicationProtocol_Documentation.pdf
///
/// Note that XBus messages are all encoded in BIG Endian byte-order when sending on the wire (unlike MTSSP messages).
///
/// @file XBusProtocol.h
/// @date 01/07/2018
///
#include "XBusMessage.h"
#include "XBusMessageID.h"
#include "XBusMTData2Identifier.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BigEndianPacker.h"
#include "HJDataUtilities/BigEndianUnpacker.h"

#ifndef __XBUS_PROTOCOL_H__
#define __XBUS_PROTOCOL_H__

namespace HamJet {
namespace Drivers {
namespace XBusProtocol {
namespace MTData2Packet
{
    struct StatusWord
    {
        enum StatusWordFields : uint32_t
        {
            Selftest = 0x1, // Bit 0
            FilterValid = 0x2, // Bit 1
            GNSSFix = 0x4, // Bit 2
            NoRotationUpdateStatus = 0x18, // Bits 3:4
            RepresentativeMotion = 0x20, // Bit 5
            ClipflagAccX = 0x100, // Bit 8
            ClipflagAccY = 0x200, // Bit 9
            ClipflagAccZ = 0x400, // Bit 10
            ClipflagGyrX = 0x800, // Bit 11
            ClipflagGyrY = 0x1000, // Bit 12
            ClipflagGyrZ = 0x2000, // Bit 13
            ClipflagMagX = 0x4000, // Bit 14
            ClipflagMagY = 0x8000, // Bit 15
            ClipflagMagZ = 0x10000, // Bit 16
            ClippingIndication = 0x80000, // Bit 19
            SyncInMarker = 0x20000, // Bit 21
            SyncOutMarker = 0x400000, // Bit 22
            FilterMode = 0x3800000, // Bit 23:25
        };

        uint32_t Status;

        static constexpr uint32_t Length = sizeof( StatusWord::Status );

        bool Decode( const uint8_t* pdata, uint32_t dataLen )
        {
            if ( dataLen < Length  )
            {
                return false;
            }
            HamJet::Data::Utilities::BigEndianUnpacker unpacker( pdata, dataLen );
            Status = unpacker.GetUInt32();
            return true;
        }
    };

    struct EulerAngles
    {
        float Roll;
        float Pitch;
        float Yaw;

        static constexpr uint32_t Length = sizeof( EulerAngles::Roll ) + sizeof( EulerAngles::Pitch ) + sizeof( EulerAngles::Yaw );

        bool Decode( const uint8_t* pdata, uint32_t dataLen )
        {
            if ( dataLen < Length )
            {
                return false;
            }
            HamJet::Data::Utilities::BigEndianUnpacker unpacker( pdata, dataLen );
            Roll = unpacker.GetFloat();
            Pitch = unpacker.GetFloat();
            Yaw = unpacker.GetFloat();
            return true;
        }
    };

    struct Acceleration
    {
        float X;
        float Y;
        float Z;

        static constexpr uint32_t Length = sizeof( Acceleration::X ) + sizeof( Acceleration::Y ) + sizeof( Acceleration::Z );

        bool Decode( const uint8_t* pdata, uint32_t dataLen )
        {
            if ( dataLen < Length )
            {
                return false;
            }
            HamJet::Data::Utilities::BigEndianUnpacker unpacker( pdata, dataLen );
            X = unpacker.GetFloat();
            Y = unpacker.GetFloat();
            Z = unpacker.GetFloat();
            return true;
        }
    };

    struct RateOfTurn
    {
        float X;
        float Y;
        float Z;

        static constexpr uint32_t Length = sizeof( RateOfTurn::X ) + sizeof( RateOfTurn::Y ) + sizeof( RateOfTurn::Z );

        bool Decode( const uint8_t* pdata, uint32_t dataLen )
        {
            if ( dataLen < Length )
            {
                return false;
            }
            HamJet::Data::Utilities::BigEndianUnpacker unpacker( pdata, dataLen );
            X = unpacker.GetFloat();
            Y = unpacker.GetFloat();
            Z = unpacker.GetFloat();
            return true;
        }
    };
} // namespace MTData2Packet

class SetSyncSettings : public CommandXBusMessage
{
public:

    /// Synchronisation line function. See Table 9 of
    /// \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation\2018-06 Xsens Driver Development\MT Software Suite 4.8\Documentation\MT_LowLevelCommunicationProtocol_Documentation.pdf
    ///
    enum SyncFunction : uint8_t
    {
        SendLatest = 8,
        // No other functions supported on the MTi2
    };

    /// Synchronisation line source. See Table 10 of
    /// \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation\2018-06 Xsens Driver Development\MT Software Suite 4.8\Documentation\MT_LowLevelCommunicationProtocol_Documentation.pdf
    ///
    enum SyncLine : uint8_t
    {
        ClockIn = 0,
        In1 = 2,
        SyncOut = 4,
        Software = 6,
        // No other lines supported on the MTi2
    };

    /// Sync Out Polarity. See Table 8 of
    /// \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation\2018-06 Xsens Driver Development\MT Software Suite 4.8\Documentation\MT_LowLevelCommunicationProtocol_Documentation.pdf
    ///
    enum SyncOutPolarity : uint8_t
    {
        Disabled = 0,
        PositivePulse = 1,
        NegativePulse = 2,
        BothOrToggle = 3,
    };

    SetSyncSettings() : CommandXBusMessage( XBusMessageID::SetSyncSettings ) {};

    uint32_t Length() const override { return ( sizeof(Function) + sizeof(Line) + sizeof(Polarity) +
                                                sizeof(TriggerOnce) + sizeof(SkipFirst) + sizeof(SkipFactor) +
                                                sizeof(PulseWidth) + sizeof(Offset) ); };

    uint8_t Function;
    uint8_t Line;
    uint8_t Polarity;
    uint8_t TriggerOnce;
    uint16_t SkipFirst;
    uint16_t SkipFactor;
    uint16_t PulseWidth;
    uint16_t Offset;

protected:
    virtual void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        if ( dataLen < Length() )
        {
            return;
        }
        HamJet::Data::Utilities::BigEndianPacker packer( pdata, dataLen );
        packer.AddUInt8( Function );
        packer.AddUInt8( Line );
        packer.AddUInt8( Polarity );
        packer.AddUInt8( TriggerOnce );
        packer.AddUInt16( SkipFirst );
        packer.AddUInt16( SkipFactor );
        packer.AddUInt16( PulseWidth );
        packer.AddUInt16( Offset );
    }
};

class GoToConfig : public CommandXBusMessage
{
public:

    GoToConfig() : CommandXBusMessage( XBusMessageID::GoToConfig ) {};

    uint32_t Length() const override { return 0; };

private:

    void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        // No data to pack
    };
};

class GoToMeasurement : public CommandXBusMessage
{
public:

    GoToMeasurement() : CommandXBusMessage( XBusMessageID::GoToMeasurement ) {};

    uint32_t Length() const override { return 0; };

private:

    void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        // No data to pack
    };
};

class SetOutputConfiguration : public CommandXBusMessage
{
public:
    struct PacketOutputConfiguration
    {
        uint16_t DataIdentifier;
        uint16_t OutputFrequency;
    };
    static_assert( sizeof(PacketOutputConfiguration) == ( sizeof(PacketOutputConfiguration::DataIdentifier) + sizeof(PacketOutputConfiguration::OutputFrequency) ),
           "There is 'packing' in the PacketOutputConfiguration struct - need to fix the SetOutputConfiguration::Length method" );

    // This is not actually a limitation of the protocol,
    // just this implementation - currently we only require
    // setting four configurations. This can safely be increased if
    // we need to set more configurations
    static constexpr uint32_t MaxOutputConfigurations = 4;

    SetOutputConfiguration() : CommandXBusMessage( XBusMessageID::SetOutputConfig ), _configurationCount( 0 ) {};

    PacketOutputConfiguration OutputConfigurations[MaxOutputConfigurations];

    void AddConfiguration( XBusMTData2Identfier dataIdentifier, uint16_t outputFrequency )
    {
        if ( _configurationCount >= MaxOutputConfigurations )
        {
            return;
        }
        OutputConfigurations[_configurationCount].DataIdentifier = dataIdentifier;
        OutputConfigurations[_configurationCount].OutputFrequency = outputFrequency;
        _configurationCount++;
    };

    uint32_t Length() const override { return sizeof(OutputConfigurations); };

private:
    uint32_t _configurationCount;

    void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        if ( dataLen < Length() )
        {
            return;
        }
        HamJet::Data::Utilities::BigEndianPacker packer( pdata, dataLen );
        for ( uint_fast8_t i = 0; i < _configurationCount; i++ )
        {
            packer.AddUInt16( OutputConfigurations[i].DataIdentifier );
            packer.AddUInt16( OutputConfigurations[i].OutputFrequency );
        }
    }

};

class SetOptionFlags : public CommandXBusMessage
{
public:

    enum OptionFlags : uint32_t
    {
        DisableAutoStore = 0x1,
        DisableAutoMeasurement = 0x2,
        EnableAHS = 0x10,
    };

    SetOptionFlags() : CommandXBusMessage( XBusMessageID::SetOptionFlags ) {};

    uint32_t SetFlags;

    uint32_t ClearFlags;

    uint32_t Length() const override { return sizeof(SetFlags) + sizeof(ClearFlags); };

private:

    void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        if ( dataLen < Length() )
        {
            return;
        }
        HamJet::Data::Utilities::BigEndianPacker packer( pdata, dataLen );
        packer.AddUInt32( SetFlags );
        packer.AddUInt32( ClearFlags );
    }

};

class SetAlignmentRotation : public CommandXBusMessage
{
public:

    SetAlignmentRotation() : CommandXBusMessage( XBusMessageID::SetAlignmentRotation ) {};

    enum AlignmentType : uint8_t
    {
        Sensor = 0,
        Local = 1,
    };

    AlignmentType Type;

    HamJet::RTE::Math::Quaternion Rotation;

    uint32_t Length() const override { return sizeof(AlignmentType) + 4 * sizeof(float); };

private:

    void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        if ( dataLen < Length() )
        {
            return;
        }
        HamJet::Data::Utilities::BigEndianPacker packer( pdata, dataLen );
        packer.AddUInt8( Type );
        packer.AddFloat( Rotation.Qw );
        packer.AddFloat( Rotation.Qx );
        packer.AddFloat( Rotation.Qy );
        packer.AddFloat( Rotation.Qz );
    }

};

class ReqFWRev : public CommandXBusMessage
{
public:

    ReqFWRev() : CommandXBusMessage( XBusMessageID::ReqFWRev ) {};

    uint32_t Length() const override { return 0; };

private:

    void PackData( uint8_t* pdata, uint32_t dataLen ) const override
    {
        // No data to pack
    }

};

class MTData2 : public ResponseXBusMessage
{
public:

    MTData2() :
        ResponseXBusMessage( XBusMessageID::MTData2 ),
        _isDecoded(false)
    {};

    // The MTData2 Message can contain an arbitrary number
    // of  MTData2 packets. However in our setup we configure the device to
    // send four packets, and every MTData2 message should contain these four packets.
    MTData2Packet::EulerAngles EulerAngles;

    MTData2Packet::Acceleration Acceleration;

    MTData2Packet::RateOfTurn RateOfTurn;

    MTData2Packet::StatusWord StatusWord;

    uint32_t Length() const override
    {
        return ( XDataPacketHeaderLength + sizeof(MTData2Packet::EulerAngles) +
                 XDataPacketHeaderLength + sizeof(MTData2Packet::Acceleration) +
                 XDataPacketHeaderLength + sizeof(MTData2Packet::RateOfTurn) +
                 XDataPacketHeaderLength + sizeof(MTData2Packet::StatusWord) );
    };

    bool IsDecoded() { return _isDecoded; };

    void Reset() { _isDecoded = false; };

private:

    static constexpr uint32_t XDataPacketHeaderLength = 3;

    void UnpackData( uint8_t* pdata, uint32_t dataLength ) override
    {
        bool eulerAnglesDecoded = false;
        bool accelerationDecoded = false;
        bool rateOfTurnDecoded = false;
        bool statusWordDecoded = false;
        HamJet::Data::Utilities::BigEndianUnpacker unpacker( pdata, dataLength );
        while ( unpacker.Remaining() > XDataPacketHeaderLength )
        {
            XBusMTData2Identfier identifier = ( XBusMTData2Identfier ) unpacker.GetUInt16();
            uint8_t length = unpacker.GetUInt8();
            if ( unpacker.Remaining() >= length )
            {
                switch ( identifier )
                {
                case XBusMTData2Identfier::XDI_EulerAngles:
                    eulerAnglesDecoded = EulerAngles.Decode( unpacker.Peek(), length );
                    break;
                case XBusMTData2Identfier::XDI_Acceleration:
                    accelerationDecoded = Acceleration.Decode( unpacker.Peek(), length );
                    break;
                case XBusMTData2Identfier::XDI_RateOfTurn:
                    rateOfTurnDecoded = RateOfTurn.Decode( unpacker.Peek(), length );
                    break;
                case XBusMTData2Identfier::XDI_StatusWord:
                    statusWordDecoded = StatusWord.Decode( unpacker.Peek(), length );
                    break;
                default:
                    // Unexpected packet
                    // PENDING - flag an error?
                    break;
                }
                unpacker.Skip( length * 8 );
            }
        }
        _isDecoded = ( eulerAnglesDecoded && accelerationDecoded && rateOfTurnDecoded && statusWordDecoded );
    }

    bool _isDecoded;

};

class FirmwareRev : public ResponseXBusMessage
{
public:

    FirmwareRev() :
        ResponseXBusMessage( XBusMessageID::FirmwareRev ),
        _isDecoded(false)
    {};

    uint8_t Major;
    uint8_t Minor;
    uint8_t Rev;
    uint32_t BuildNumber;
    uint32_t SVNRevision;

    uint32_t Length() const override
    {
        return ( sizeof(Major) + sizeof(Minor) + sizeof(Rev) +
                 sizeof(BuildNumber) + sizeof(SVNRevision) );
    };

    bool IsDecoded() { return _isDecoded; };

    void Reset() { _isDecoded = false; };

private:

    void UnpackData( uint8_t* pdata, uint32_t dataLength ) override
    {
        if ( dataLength == Length() )
        {
            HamJet::Data::Utilities::BigEndianUnpacker unpacker( pdata, dataLength );
            Major = unpacker.GetUInt8();
            Minor = unpacker.GetUInt8();
            Rev = unpacker.GetUInt8();
            BuildNumber = unpacker.GetUInt32();
            SVNRevision = unpacker.GetUInt32();
            _isDecoded = true;
        }
    }

    bool _isDecoded;

};

} // namespace XBusProtocol
} // namespace Drivers
} // namespace HamJet

#endif // _XBUS_PROTOCOL_H__