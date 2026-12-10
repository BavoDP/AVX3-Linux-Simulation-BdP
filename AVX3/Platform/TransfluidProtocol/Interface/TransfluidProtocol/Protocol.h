/// Parameter Group struct declaration for Transfluid Protocol.
/// Protocol Version = 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/TransfluidProtocol/Protocol.h -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "TransfluidProtocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "TransfluidTypes/Types.h"

#include "TransfluidProtocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::TransfluidProtocol
{
static constexpr const char* Version = "1.0";


//////////////////////////////////////////////////////////////////////////////
//  : 0x181
//////////////////////////////////////////////////////////////////////////////
struct DrivetrainControlRequestTF : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDrivetrainControlRequestTF;

    /// Fields:
    bool StationCommand = HamJet::Types::Default<bool>();
    bool StationWarm = HamJet::Types::Default<bool>();
    bool StationCommandRequest = HamJet::Types::Default<bool>();
    bool Synchronised = HamJet::Types::Default<bool>();
    bool StationActive = HamJet::Types::Default<bool>();
    HamJet::Types::TransfluidTypes::GearState PortGear = HamJet::Types::Default<HamJet::Types::TransfluidTypes::GearState>();
    HamJet::Types::TransfluidTypes::Percent PortThrottle = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();
    HamJet::Types::TransfluidTypes::GearState StarboardGear = HamJet::Types::Default<HamJet::Types::TransfluidTypes::GearState>();
    HamJet::Types::TransfluidTypes::Percent StarboardThrottle = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DrivetrainControlRequestTF() = default;

    /// Create a new parameter group filled with the given values
    DrivetrainControlRequestTF(bool stationcommand, bool stationwarm, bool stationcommandrequest, bool synchronised, bool stationactive, HamJet::Types::TransfluidTypes::GearState portgear, HamJet::Types::TransfluidTypes::Percent portthrottle, HamJet::Types::TransfluidTypes::GearState starboardgear, HamJet::Types::TransfluidTypes::Percent starboardthrottle);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 7;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const DrivetrainControlRequestTF& other) const;

    bool operator!=(const DrivetrainControlRequestTF& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x282
//////////////////////////////////////////////////////////////////////////////
struct DrivetrainControlRequestHJ : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDrivetrainControlRequestHJ;

    /// Fields:
    bool StationCommand = HamJet::Types::Default<bool>();
    bool StationWarm = HamJet::Types::Default<bool>();
    bool StationCommandRequest = HamJet::Types::Default<bool>();
    bool Synchronised = HamJet::Types::Default<bool>();
    bool StationActive = HamJet::Types::Default<bool>();
    HamJet::Types::TransfluidTypes::GearState PortGear = HamJet::Types::Default<HamJet::Types::TransfluidTypes::GearState>();
    HamJet::Types::TransfluidTypes::Percent PortThrottle = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();
    HamJet::Types::TransfluidTypes::GearState StarboardGear = HamJet::Types::Default<HamJet::Types::TransfluidTypes::GearState>();
    HamJet::Types::TransfluidTypes::Percent StarboardThrottle = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DrivetrainControlRequestHJ() = default;

    /// Create a new parameter group filled with the given values
    DrivetrainControlRequestHJ(bool stationcommand, bool stationwarm, bool stationcommandrequest, bool synchronised, bool stationactive, HamJet::Types::TransfluidTypes::GearState portgear, HamJet::Types::TransfluidTypes::Percent portthrottle, HamJet::Types::TransfluidTypes::GearState starboardgear, HamJet::Types::TransfluidTypes::Percent starboardthrottle);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 7;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const DrivetrainControlRequestHJ& other) const;

    bool operator!=(const DrivetrainControlRequestHJ& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x182
//////////////////////////////////////////////////////////////////////////////
struct DrivetrainControl : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDrivetrainControl;

    /// Fields:
    bool StationCommand = HamJet::Types::Default<bool>();
    bool StationWarm = HamJet::Types::Default<bool>();
    bool Synchronised = HamJet::Types::Default<bool>();
    bool StationActive = HamJet::Types::Default<bool>();
    HamJet::Types::TransfluidTypes::GearState PortGear = HamJet::Types::Default<HamJet::Types::TransfluidTypes::GearState>();
    HamJet::Types::TransfluidTypes::Percent PortThrottle = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();
    bool GenerationMode = HamJet::Types::Default<bool>();
    bool BoostMode = HamJet::Types::Default<bool>();
    HamJet::Types::TransfluidTypes::GearState StarboardGear = HamJet::Types::Default<HamJet::Types::TransfluidTypes::GearState>();
    HamJet::Types::TransfluidTypes::Percent StarboardThrottle = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();
    bool ElectricMode = HamJet::Types::Default<bool>();
    bool DieselMode = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DrivetrainControl() = default;

    /// Create a new parameter group filled with the given values
    DrivetrainControl(bool stationcommand, bool stationwarm, bool synchronised, bool stationactive, HamJet::Types::TransfluidTypes::GearState portgear, HamJet::Types::TransfluidTypes::Percent portthrottle, bool generationmode, bool boostmode, HamJet::Types::TransfluidTypes::GearState starboardgear, HamJet::Types::TransfluidTypes::Percent starboardthrottle, bool electricmode, bool dieselmode);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const DrivetrainControl& other) const;

    bool operator!=(const DrivetrainControl& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x702
//////////////////////////////////////////////////////////////////////////////
struct Heartbeat : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHeartbeat;

    /// Fields:
    HamJet::Types::TransfluidTypes::HeartbeatStatus Status = HamJet::Types::Default<HamJet::Types::TransfluidTypes::HeartbeatStatus>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    Heartbeat() = default;

    /// Create a new parameter group filled with the given values
    Heartbeat(HamJet::Types::TransfluidTypes::HeartbeatStatus status);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 1;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const Heartbeat& other) const;

    bool operator!=(const Heartbeat& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x387
//////////////////////////////////////////////////////////////////////////////
struct ControlFeedbackPort : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNControlFeedbackPort;

    /// Fields:
    HamJet::Types::TransfluidTypes::DriveMode DriveMode = HamJet::Types::Default<HamJet::Types::TransfluidTypes::DriveMode>();
    bool DieselModeAvailable = HamJet::Types::Default<bool>();
    bool ElectricModeAvailable = HamJet::Types::Default<bool>();
    bool BoostModeAvailable = HamJet::Types::Default<bool>();
    bool GenerationModeAvailable = HamJet::Types::Default<bool>();
    HamJet::Types::TransfluidTypes::RPM RPMOutput = HamJet::Types::Default<HamJet::Types::TransfluidTypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ControlFeedbackPort() = default;

    /// Create a new parameter group filled with the given values
    ControlFeedbackPort(HamJet::Types::TransfluidTypes::DriveMode drivemode, bool dieselmodeavailable, bool electricmodeavailable, bool boostmodeavailable, bool generationmodeavailable, HamJet::Types::TransfluidTypes::RPM rpmoutput);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const ControlFeedbackPort& other) const;

    bool operator!=(const ControlFeedbackPort& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x388
//////////////////////////////////////////////////////////////////////////////
struct ControlFeedbackStarboard : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNControlFeedbackStarboard;

    /// Fields:
    HamJet::Types::TransfluidTypes::DriveMode DriveMode = HamJet::Types::Default<HamJet::Types::TransfluidTypes::DriveMode>();
    bool DieselModeAvailable = HamJet::Types::Default<bool>();
    bool ElectricModeAvailable = HamJet::Types::Default<bool>();
    bool BoostModeAvailable = HamJet::Types::Default<bool>();
    bool GenerationModeAvailable = HamJet::Types::Default<bool>();
    HamJet::Types::TransfluidTypes::RPM RPMOutput = HamJet::Types::Default<HamJet::Types::TransfluidTypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ControlFeedbackStarboard() = default;

    /// Create a new parameter group filled with the given values
    ControlFeedbackStarboard(HamJet::Types::TransfluidTypes::DriveMode drivemode, bool dieselmodeavailable, bool electricmodeavailable, bool boostmodeavailable, bool generationmodeavailable, HamJet::Types::TransfluidTypes::RPM rpmoutput);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const ControlFeedbackStarboard& other) const;

    bool operator!=(const ControlFeedbackStarboard& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x183
//////////////////////////////////////////////////////////////////////////////
struct ThrottleAttenuationPort : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNThrottleAttenuationPort;

    /// Fields:
    HamJet::Types::TransfluidTypes::Percent Attenuation = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ThrottleAttenuationPort() = default;

    /// Create a new parameter group filled with the given values
    ThrottleAttenuationPort(HamJet::Types::TransfluidTypes::Percent attenuation);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 1;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const ThrottleAttenuationPort& other) const;

    bool operator!=(const ThrottleAttenuationPort& other) const { return !(*this == other); }

};



//////////////////////////////////////////////////////////////////////////////
//  : 0x184
//////////////////////////////////////////////////////////////////////////////
struct ThrottleAttenuationStarboard : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNThrottleAttenuationStarboard;

    /// Fields:
    HamJet::Types::TransfluidTypes::Percent Attenuation = HamJet::Types::Default<HamJet::Types::TransfluidTypes::Percent>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ThrottleAttenuationStarboard() = default;

    /// Create a new parameter group filled with the given values
    ThrottleAttenuationStarboard(HamJet::Types::TransfluidTypes::Percent attenuation);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 1;
    static_assert(MaxEncodedSize <= 8, "Parameter Group is larger than 8 bytes -> it must be a Fast-Packet OR marked as Multi-Frame");

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        return MaxEncodedSize;
    }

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

    bool operator==(const ThrottleAttenuationStarboard& other) const;

    bool operator!=(const ThrottleAttenuationStarboard& other) const { return !(*this == other); }

};



bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const TransfluidProtocol::DrivetrainControlRequestTF& value )
    {
        // StationCommand is a built-in type and therefore always valid
        // StationWarm is a built-in type and therefore always valid
        // StationCommandRequest is a built-in type and therefore always valid
        // Synchronised is a built-in type and therefore always valid
        // StationActive is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.PortGear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PortThrottle ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StarboardGear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StarboardThrottle ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::DrivetrainControlRequestHJ& value )
    {
        // StationCommand is a built-in type and therefore always valid
        // StationWarm is a built-in type and therefore always valid
        // StationCommandRequest is a built-in type and therefore always valid
        // Synchronised is a built-in type and therefore always valid
        // StationActive is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.PortGear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PortThrottle ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StarboardGear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StarboardThrottle ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::DrivetrainControl& value )
    {
        // StationCommand is a built-in type and therefore always valid
        // StationWarm is a built-in type and therefore always valid
        // Synchronised is a built-in type and therefore always valid
        // StationActive is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.PortGear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PortThrottle ) )
        {
            return false;
        }
        // GenerationMode is a built-in type and therefore always valid
        // BoostMode is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.StarboardGear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StarboardThrottle ) )
        {
            return false;
        }
        // ElectricMode is a built-in type and therefore always valid
        // DieselMode is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::Heartbeat& value )
    {
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::ControlFeedbackPort& value )
    {
        if ( !HamJet::Types::IsValid( value.DriveMode ) )
        {
            return false;
        }
        // DieselModeAvailable is a built-in type and therefore always valid
        // ElectricModeAvailable is a built-in type and therefore always valid
        // BoostModeAvailable is a built-in type and therefore always valid
        // GenerationModeAvailable is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPMOutput ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::ControlFeedbackStarboard& value )
    {
        if ( !HamJet::Types::IsValid( value.DriveMode ) )
        {
            return false;
        }
        // DieselModeAvailable is a built-in type and therefore always valid
        // ElectricModeAvailable is a built-in type and therefore always valid
        // BoostModeAvailable is a built-in type and therefore always valid
        // GenerationModeAvailable is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPMOutput ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::ThrottleAttenuationPort& value )
    {
        if ( !HamJet::Types::IsValid( value.Attenuation ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const TransfluidProtocol::ThrottleAttenuationStarboard& value )
    {
        if ( !HamJet::Types::IsValid( value.Attenuation ) )
        {
            return false;
        }
        return true;
    }

}

