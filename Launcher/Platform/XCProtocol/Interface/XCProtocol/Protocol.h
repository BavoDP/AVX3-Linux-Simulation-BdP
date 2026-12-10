/// Parameter Group struct declaration for XC Protocol.
/// Protocol Version = 1.5
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/XCProtocol/Protocol.h -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "XCProtocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "XCTypes/Types.h"

#include "XCProtocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::XCProtocol
{
static constexpr const char* Version = "1.5";


//////////////////////////////////////////////////////////////////////////////
//  : 0xff00
//////////////////////////////////////////////////////////////////////////////
struct SystemStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNSystemStatus;

    /// Fields:
    HamJet::Types::XCTypes::Address InControl = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    bool Locked = HamJet::Types::Default<bool>();
    bool InBackup = HamJet::Types::Default<bool>();
    bool InSetup = HamJet::Types::Default<bool>();
    bool AlarmPresent = HamJet::Types::Default<bool>();
    bool WarningPresent = HamJet::Types::Default<bool>();
    bool CautionPresent = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    SystemStatus() = default;

    /// Create a new parameter group filled with the given values
    SystemStatus(HamJet::Types::XCTypes::Address incontrol, bool locked, bool inbackup, bool insetup, bool alarmpresent, bool warningpresent, bool cautionpresent);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const SystemStatus& other) const;

    bool operator!=(const SystemStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  This message represents the state of an External Control Interface.
//  This message is used by an external controller to detect the current control state and to help during transfer.: 0xff01
//////////////////////////////////////////////////////////////////////////////
struct ExternalControlInterface : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNExternalControlInterface;

    /// Fields:
    bool InControl = HamJet::Types::Default<bool>();
    bool Locked = HamJet::Types::Default<bool>();
    bool OnAutopilot = HamJet::Types::Default<bool>();
    bool TransferOK = HamJet::Types::Default<bool>();
    bool OnAdvancedControl = HamJet::Types::Default<bool>();
    bool OnTest = HamJet::Types::Default<bool>();
    bool OnForcedLocal = HamJet::Types::Default<bool>();
    bool DemandTimeout = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::TransferDetail TransferDetail = HamJet::Types::Default<HamJet::Types::XCTypes::TransferDetail>();
    bool OnDPI = HamJet::Types::Default<bool>();
    bool OnOverride = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ExternalControlInterface() = default;

    /// Create a new parameter group filled with the given values
    ExternalControlInterface(bool incontrol, bool locked, bool onautopilot, bool transferok, bool onadvancedcontrol, bool ontest, bool onforcedlocal, bool demandtimeout, HamJet::Types::XCTypes::TransferDetail transferdetail, bool ondpi, bool onoverride);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ExternalControlInterface& other) const;

    bool operator!=(const ExternalControlInterface& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Describes the state of the autopilot. Does not describe if the autopilot is currently in control.: 0xff02
//////////////////////////////////////////////////////////////////////////////
struct AutopilotStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAutopilotStatus;

    /// Fields:
    HamJet::Types::XCTypes::Percentage Order = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();
    HamJet::Types::XCTypes::Discrete Engaged = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AutopilotStatus() = default;

    /// Create a new parameter group filled with the given values
    AutopilotStatus(HamJet::Types::XCTypes::Percentage order, HamJet::Types::XCTypes::Discrete engaged);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const AutopilotStatus& other) const;

    bool operator!=(const AutopilotStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff03
//////////////////////////////////////////////////////////////////////////////
struct WaterjetSteeringStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNWaterjetSteeringStatus;

    /// Fields:
    HamJet::Types::XCTypes::Percentage Position = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    WaterjetSteeringStatus() = default;

    /// Create a new parameter group filled with the given values
    WaterjetSteeringStatus(HamJet::Types::XCTypes::Percentage position);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const WaterjetSteeringStatus& other) const;

    bool operator!=(const WaterjetSteeringStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff04
//////////////////////////////////////////////////////////////////////////////
struct WaterjetReverseStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNWaterjetReverseStatus;

    /// Fields:
    HamJet::Types::XCTypes::Percentage Position = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();
    HamJet::Types::XCTypes::PercentageSingleSided LinearPosition = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageSingleSided>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    WaterjetReverseStatus() = default;

    /// Create a new parameter group filled with the given values
    WaterjetReverseStatus(HamJet::Types::XCTypes::Percentage position, HamJet::Types::XCTypes::PercentageSingleSided linearposition);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const WaterjetReverseStatus& other) const;

    bool operator!=(const WaterjetReverseStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Represents the state of the thrust bearing on the waterjet.: 0xff05
//////////////////////////////////////////////////////////////////////////////
struct ThrustBearing : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNThrustBearing;

    /// Fields:
    HamJet::Types::XCTypes::PercentageShort OilLevel = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::Temperature OilTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::Temperature>();
    HamJet::Types::XCTypes::Discrete OilLevelOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete OilTemperatureOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete FlowOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ThrustBearing() = default;

    /// Create a new parameter group filled with the given values
    ThrustBearing(HamJet::Types::XCTypes::PercentageShort oillevel, HamJet::Types::XCTypes::Temperature oiltemperature, HamJet::Types::XCTypes::Discrete oillevelok, HamJet::Types::XCTypes::Discrete oiltemperatureok, HamJet::Types::XCTypes::Discrete flowok);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ThrustBearing& other) const;

    bool operator!=(const ThrustBearing& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff06
//////////////////////////////////////////////////////////////////////////////
struct HydraulicPowerUnit : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHydraulicPowerUnit;

    /// Fields:
    HamJet::Types::XCTypes::PercentageShort OilLevel = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::Temperature OilTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::Temperature>();
    HamJet::Types::XCTypes::Pressure OilPressure = HamJet::Types::Default<HamJet::Types::XCTypes::Pressure>();
    HamJet::Types::XCTypes::Discrete OilLevelOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete OilTemperatureOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete OilPressureOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete PowerPresent = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HydraulicPowerUnit() = default;

    /// Create a new parameter group filled with the given values
    HydraulicPowerUnit(HamJet::Types::XCTypes::PercentageShort oillevel, HamJet::Types::XCTypes::Temperature oiltemperature, HamJet::Types::XCTypes::Pressure oilpressure, HamJet::Types::XCTypes::Discrete oillevelok, HamJet::Types::XCTypes::Discrete oiltemperatureok, HamJet::Types::XCTypes::Discrete oilpressureok, HamJet::Types::XCTypes::Discrete powerpresent);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HydraulicPowerUnit& other) const;

    bool operator!=(const HydraulicPowerUnit& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Represents the state of the module controlling the waterjet.: 0xff07
//////////////////////////////////////////////////////////////////////////////
struct WaterjetControllerStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNWaterjetControllerStatus;

    /// Fields:
    bool InBackup = HamJet::Types::Default<bool>();
    bool JetAvailable = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::Discrete UnderLocalControl = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete WaterjetHasFault = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    WaterjetControllerStatus() = default;

    /// Create a new parameter group filled with the given values
    WaterjetControllerStatus(bool inbackup, bool jetavailable, HamJet::Types::XCTypes::Discrete underlocalcontrol, HamJet::Types::XCTypes::Discrete waterjethasfault);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const WaterjetControllerStatus& other) const;

    bool operator!=(const WaterjetControllerStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff08
//////////////////////////////////////////////////////////////////////////////
struct TransmissionStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNTransmissionStatus;

    /// Fields:
    HamJet::Types::XCTypes::TransmissionGear Gear = HamJet::Types::Default<HamJet::Types::XCTypes::TransmissionGear>();
    HamJet::Types::XCTypes::Discrete ShiftInhibit = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    bool ShiftOK = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::ShiftDetail ShiftDetail = HamJet::Types::Default<HamJet::Types::XCTypes::ShiftDetail>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    TransmissionStatus() = default;

    /// Create a new parameter group filled with the given values
    TransmissionStatus(HamJet::Types::XCTypes::TransmissionGear gear, HamJet::Types::XCTypes::Discrete shiftinhibit, bool shiftok, HamJet::Types::XCTypes::ShiftDetail shiftdetail);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const TransmissionStatus& other) const;

    bool operator!=(const TransmissionStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff09
//////////////////////////////////////////////////////////////////////////////
struct ShaftStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNShaftStatus;

    /// Fields:
    HamJet::Types::XCTypes::RPM Speed = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::ShaftDirection Direction = HamJet::Types::Default<HamJet::Types::XCTypes::ShaftDirection>();
    HamJet::Types::XCTypes::ShaftBrakeStatus ShaftBrakeState = HamJet::Types::Default<HamJet::Types::XCTypes::ShaftBrakeStatus>();
    HamJet::Types::XCTypes::Discrete PowerLimitIsActive = HamJet::Types::XCTypes::Discrete::NotFitted;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ShaftStatus() = default;

    /// Create a new parameter group filled with the given values
    ShaftStatus(HamJet::Types::XCTypes::RPM speed, HamJet::Types::XCTypes::ShaftDirection direction, HamJet::Types::XCTypes::ShaftBrakeStatus shaftbrakestate, HamJet::Types::XCTypes::Discrete powerlimitisactive);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ShaftStatus& other) const;

    bool operator!=(const ShaftStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Describes the state of an engine.: 0xff0a
//////////////////////////////////////////////////////////////////////////////
struct EngineStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineStatus;

    /// Fields:
    HamJet::Types::XCTypes::RPM Speed = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::Discrete Running = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete Warmup = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete UnderLocalControl = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineStatus() = default;

    /// Create a new parameter group filled with the given values
    EngineStatus(HamJet::Types::XCTypes::RPM speed, HamJet::Types::XCTypes::Discrete running, HamJet::Types::XCTypes::Discrete warmup, HamJet::Types::XCTypes::Discrete underlocalcontrol);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const EngineStatus& other) const;

    bool operator!=(const EngineStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Describes the state of the module controlling the engine.: 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct EngineControllerStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineControllerStatus;

    /// Fields:
    bool InShutdown = HamJet::Types::Default<bool>();
    bool InBackup = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::Discrete StartAllowed = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineControllerStatus() = default;

    /// Create a new parameter group filled with the given values
    EngineControllerStatus(bool inshutdown, bool inbackup, HamJet::Types::XCTypes::Discrete startallowed);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const EngineControllerStatus& other) const;

    bool operator!=(const EngineControllerStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Describes the state of a power supply into one module.: 0xff0c
//////////////////////////////////////////////////////////////////////////////
struct SupplyStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNSupplyStatus;

    /// Fields:
    HamJet::Types::XCTypes::Voltage Voltage = HamJet::Types::Default<HamJet::Types::XCTypes::Voltage>();
    HamJet::Types::XCTypes::SupplySource Source = HamJet::Types::Default<HamJet::Types::XCTypes::SupplySource>();
    HamJet::Types::XCTypes::Discrete VoltageOK = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    SupplyStatus() = default;

    /// Create a new parameter group filled with the given values
    SupplyStatus(HamJet::Types::XCTypes::Voltage voltage, HamJet::Types::XCTypes::SupplySource source, HamJet::Types::XCTypes::Discrete voltageok);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const SupplyStatus& other) const;

    bool operator!=(const SupplyStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  The alarm message represents one alarm on one module. An alarm is uniquely identified by the combination
//  of source module, code, sub-code, and origin.
//  Only one alarm with that combination may exist at any one time.: 0xff0d
//////////////////////////////////////////////////////////////////////////////
struct Alarm : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAlarm;

    /// Fields:
    HamJet::Types::XCTypes::AlarmCode Code = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmCode>();
    HamJet::Types::XCTypes::AlarmSubcode Subcode = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmSubcode>();
    HamJet::Types::XCTypes::AlarmOrigin Origin = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmOrigin>();
    HamJet::Types::XCTypes::AlarmSeverity Severity = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmSeverity>();
    bool Acknowledged = HamJet::Types::Default<bool>();
    bool Cleared = HamJet::Types::Default<bool>();
    bool Silenced = HamJet::Types::Default<bool>();
    bool Retriggered = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    Alarm() = default;

    /// Create a new parameter group filled with the given values
    Alarm(HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin, HamJet::Types::XCTypes::AlarmSeverity severity, bool acknowledged, bool cleared, bool silenced, bool retriggered);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)4; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const Alarm& other) const;

    bool operator!=(const Alarm& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  The text of the alarm in an appropriate form to show the operator.
//  The text may be different for a different code, sub-code, source address, or origin.
//  The module will provide text in only one language. It is the responsibility of the external
//  controller to translate this into the appropriate language for the operator.: 0xff0e
//////////////////////////////////////////////////////////////////////////////
struct AlarmText : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAlarmText;

    /// Fields:
    HamJet::Types::XCTypes::AlarmCode Code = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmCode>();
    HamJet::Types::XCTypes::AlarmSubcode Subcode = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmSubcode>();
    HamJet::Types::XCTypes::AlarmOrigin Origin = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmOrigin>();
    HamJet::RTE::Collections::Blob Text;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AlarmText() = default;

    /// Create a new parameter group filled with the given values
    AlarmText(HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin, HamJet::RTE::Collections::Blob* text);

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

    // AlarmText is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 5;
        size += Text.Count();
        return size;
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

    bool operator==(const AlarmText& other) const;

    bool operator!=(const AlarmText& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the steering nozzle position.: 0xff0f
//////////////////////////////////////////////////////////////////////////////
struct WaterjetSteeringDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNWaterjetSteeringDemand;

    /// Fields:
    HamJet::Types::XCTypes::Address Target = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::Percentage Position = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    WaterjetSteeringDemand() = default;

    /// Create a new parameter group filled with the given values
    WaterjetSteeringDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::Percentage position);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const WaterjetSteeringDemand& other) const;

    bool operator!=(const WaterjetSteeringDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the reverse duct position.: 0xff10
//////////////////////////////////////////////////////////////////////////////
struct WaterjetReverseDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNWaterjetReverseDemand;

    /// Fields:
    HamJet::Types::XCTypes::Address Target = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::Percentage Position = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    WaterjetReverseDemand() = default;

    /// Create a new parameter group filled with the given values
    WaterjetReverseDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::Percentage position);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const WaterjetReverseDemand& other) const;

    bool operator!=(const WaterjetReverseDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the engine throttle.: 0xff11
//////////////////////////////////////////////////////////////////////////////
struct EngineDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineDemand;

    /// Fields:
    HamJet::Types::XCTypes::Address Target = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::PercentageSingleSided Position = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageSingleSided>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineDemand() = default;

    /// Create a new parameter group filled with the given values
    EngineDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::PercentageSingleSided position);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const EngineDemand& other) const;

    bool operator!=(const EngineDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the Idle RPM for all Engines.: 0xff1c
//////////////////////////////////////////////////////////////////////////////
struct IdleRPMDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNIdleRPMDemand;

    /// Fields:
    HamJet::Types::XCTypes::PercentageSingleSided Idle = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageSingleSided>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    IdleRPMDemand() = default;

    /// Create a new parameter group filled with the given values
    IdleRPMDemand(HamJet::Types::XCTypes::PercentageSingleSided idle);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const IdleRPMDemand& other) const;

    bool operator!=(const IdleRPMDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the overall thrust on the boat by appropriately setting the
//  steering, reverse, and throttle positions on all engines and waterjets.
//  
//  The vessel thrust demand is limited to the manoeuvring thrust envelope intended
//  for low speed manoeuvring of the vessel.
//  
//  This thrust may be an approximation, may be non-linear, and may require
//  calibration of the vessel at commissioning time. Contact your HamiltonJet
//  representative for details on the implementation and your vessel.: 0xff12
//////////////////////////////////////////////////////////////////////////////
struct VesselThrustDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVesselThrustDemand;

    /// Fields:
    HamJet::Types::XCTypes::Percentage Surge = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();
    HamJet::Types::XCTypes::Percentage Sway = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();
    HamJet::Types::XCTypes::Percentage Yaw = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VesselThrustDemand() = default;

    /// Create a new parameter group filled with the given values
    VesselThrustDemand(HamJet::Types::XCTypes::Percentage surge, HamJet::Types::XCTypes::Percentage sway, HamJet::Types::XCTypes::Percentage yaw);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const VesselThrustDemand& other) const;

    bool operator!=(const VesselThrustDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the gear on a transmission. The gear may not change if the interlocks are present.: 0xff13
//////////////////////////////////////////////////////////////////////////////
struct TransmissionDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNTransmissionDemand;

    /// Fields:
    HamJet::Types::XCTypes::Address Target = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::TransmissionGear Position = HamJet::Types::Default<HamJet::Types::XCTypes::TransmissionGear>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    TransmissionDemand() = default;

    /// Create a new parameter group filled with the given values
    TransmissionDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::TransmissionGear position);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const TransmissionDemand& other) const;

    bool operator!=(const TransmissionDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Represents the requested state of transfer and the intended control
//  location. Sent by the external controller to take control, lock, and to engage and
//  disengage the autopilot.
//  
//  An interlock may stop control from transferring. The external system should monitor
//  the `Transfer detail` field in the External Control Interface message for the deny
//  reason.: 0xff14
//////////////////////////////////////////////////////////////////////////////
struct TransferDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNTransferDemand;

    /// Fields:
    bool TakeControl = HamJet::Types::Default<bool>();
    bool LockControl = HamJet::Types::Default<bool>();
    bool AutopilotAllowed = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    TransferDemand() = default;

    /// Create a new parameter group filled with the given values
    TransferDemand(bool takecontrol, bool lockcontrol, bool autopilotallowed);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const TransferDemand& other) const;

    bool operator!=(const TransferDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Acknowledges an alarm. Sent by the external controller.
//  If sent to the global address, acknowledges all alarms of this code and sub code.: 0xff15
//////////////////////////////////////////////////////////////////////////////
struct AlarmAcknowledge : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAlarmAcknowledge;

    /// Fields:
    HamJet::Types::XCTypes::Address Target = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::AlarmCode Code = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmCode>();
    HamJet::Types::XCTypes::AlarmSubcode Subcode = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmSubcode>();
    HamJet::Types::XCTypes::AlarmOrigin Origin = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmOrigin>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AlarmAcknowledge() = default;

    /// Create a new parameter group filled with the given values
    AlarmAcknowledge(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const AlarmAcknowledge& other) const;

    bool operator!=(const AlarmAcknowledge& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Represents the current state of a control set from a defined operating position.: 0xff3c
//////////////////////////////////////////////////////////////////////////////
struct ControlSetFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNControlSetFeedback;

    /// Fields:
    HamJet::Types::XCTypes::ControlStation ControlStation = HamJet::Types::Default<HamJet::Types::XCTypes::ControlStation>();
    HamJet::Types::XCTypes::OperatorPosition OperatorPosition = HamJet::Types::Default<HamJet::Types::XCTypes::OperatorPosition>();
    HamJet::Types::XCTypes::ControlSet ControlSet = HamJet::Types::Default<HamJet::Types::XCTypes::ControlSet>();
    bool InControl = HamJet::Types::Default<bool>();
    bool Locked = HamJet::Types::Default<bool>();
    bool ThreeAxis = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::PercentageShortish Position0 = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShortish>();
    HamJet::Types::XCTypes::PercentageShortish Position1 = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShortish>();
    HamJet::Types::XCTypes::PercentageShortish Position2 = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShortish>();
    HamJet::Types::XCTypes::PercentageShortish Position3 = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShortish>();
    HamJet::Types::XCTypes::PercentageShortish Position4 = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShortish>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ControlSetFeedback() = default;

    /// Create a new parameter group filled with the given values
    ControlSetFeedback(HamJet::Types::XCTypes::ControlStation controlstation, HamJet::Types::XCTypes::OperatorPosition operatorposition, HamJet::Types::XCTypes::ControlSet controlset, bool incontrol, bool locked, bool threeaxis, HamJet::Types::XCTypes::PercentageShortish position0, HamJet::Types::XCTypes::PercentageShortish position1, HamJet::Types::XCTypes::PercentageShortish position2, HamJet::Types::XCTypes::PercentageShortish position3, HamJet::Types::XCTypes::PercentageShortish position4);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ControlSetFeedback& other) const;

    bool operator!=(const ControlSetFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  This message describes the state of the Advanced Control.: 0xff17
//////////////////////////////////////////////////////////////////////////////
struct AdvancedControlStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAdvancedControlStatus;

    /// Fields:
    bool AdvancedControlOK = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::AdvancedControlMode AdvancedControlMode = HamJet::Types::Default<HamJet::Types::XCTypes::AdvancedControlMode>();
    HamJet::Types::XCTypes::SensorStatus SensorStatus = HamJet::Types::Default<HamJet::Types::XCTypes::SensorStatus>();
    HamJet::Types::XCTypes::ControlStatus ControlStatus = HamJet::Types::Default<HamJet::Types::XCTypes::ControlStatus>();
    HamJet::Types::XCTypes::AdvancedControlDetail AdvancedControlDetail = HamJet::Types::Default<HamJet::Types::XCTypes::AdvancedControlDetail>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AdvancedControlStatus() = default;

    /// Create a new parameter group filled with the given values
    AdvancedControlStatus(bool advancedcontrolok, HamJet::Types::XCTypes::AdvancedControlMode advancedcontrolmode, HamJet::Types::XCTypes::SensorStatus sensorstatus, HamJet::Types::XCTypes::ControlStatus controlstatus, HamJet::Types::XCTypes::AdvancedControlDetail advancedcontroldetail);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const AdvancedControlStatus& other) const;

    bool operator!=(const AdvancedControlStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  This message outputs the errors in the internal control loop.: 0xff18
//////////////////////////////////////////////////////////////////////////////
struct AdvancedControlErrors : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAdvancedControlErrors;

    /// Fields:
    HamJet::Types::XCTypes::ErrorDistance ErrorSurge = HamJet::Types::Default<HamJet::Types::XCTypes::ErrorDistance>();
    HamJet::Types::XCTypes::ErrorDistance ErrorSway = HamJet::Types::Default<HamJet::Types::XCTypes::ErrorDistance>();
    HamJet::Types::XCTypes::ErrorAngular ErrorYaw = HamJet::Types::Default<HamJet::Types::XCTypes::ErrorAngular>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AdvancedControlErrors() = default;

    /// Create a new parameter group filled with the given values
    AdvancedControlErrors(HamJet::Types::XCTypes::ErrorDistance errorsurge, HamJet::Types::XCTypes::ErrorDistance errorsway, HamJet::Types::XCTypes::ErrorAngular erroryaw);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const AdvancedControlErrors& other) const;

    bool operator!=(const AdvancedControlErrors& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  This message outputs the dynamic information from the GPS.: 0xff19
//////////////////////////////////////////////////////////////////////////////
struct AdvancedControlGPSDynamics : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAdvancedControlGPSDynamics;

    /// Fields:
    HamJet::Types::XCTypes::Velocity GPSVelocityNorth = HamJet::Types::Default<HamJet::Types::XCTypes::Velocity>();
    HamJet::Types::XCTypes::Velocity GPSVelocityEast = HamJet::Types::Default<HamJet::Types::XCTypes::Velocity>();
    HamJet::Types::XCTypes::Heading GPSHeading = HamJet::Types::Default<HamJet::Types::XCTypes::Heading>();
    HamJet::Types::XCTypes::RateOfTurn GPSRateOfTurn = HamJet::Types::Default<HamJet::Types::XCTypes::RateOfTurn>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AdvancedControlGPSDynamics() = default;

    /// Create a new parameter group filled with the given values
    AdvancedControlGPSDynamics(HamJet::Types::XCTypes::Velocity gpsvelocitynorth, HamJet::Types::XCTypes::Velocity gpsvelocityeast, HamJet::Types::XCTypes::Heading gpsheading, HamJet::Types::XCTypes::RateOfTurn gpsrateofturn);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const AdvancedControlGPSDynamics& other) const;

    bool operator!=(const AdvancedControlGPSDynamics& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  This message outputs the information from the GPS.: 0xff1a
//////////////////////////////////////////////////////////////////////////////
struct AdvancedControlGPSPositionAndAccuracy : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAdvancedControlGPSPositionAndAccuracy;

    /// Fields:
    HamJet::Types::XCTypes::LatitudeDegrees GPSLatitudeDegrees = HamJet::Types::Default<HamJet::Types::XCTypes::LatitudeDegrees>();
    HamJet::Types::XCTypes::FractionOfADegree GPSLatitudeFraction = HamJet::Types::Default<HamJet::Types::XCTypes::FractionOfADegree>();
    HamJet::Types::XCTypes::LongitudeDegrees GPSLongitudeDegrees = HamJet::Types::Default<HamJet::Types::XCTypes::LongitudeDegrees>();
    HamJet::Types::XCTypes::FractionOfADegree GPSLongitudeFraction = HamJet::Types::Default<HamJet::Types::XCTypes::FractionOfADegree>();
    HamJet::Types::XCTypes::Satellites GPSNumberOfSatellites = HamJet::Types::Default<HamJet::Types::XCTypes::Satellites>();
    HamJet::Types::XCTypes::HDOP GPSHDOP = HamJet::Types::Default<HamJet::Types::XCTypes::HDOP>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AdvancedControlGPSPositionAndAccuracy() = default;

    /// Create a new parameter group filled with the given values
    AdvancedControlGPSPositionAndAccuracy(HamJet::Types::XCTypes::LatitudeDegrees gpslatitudedegrees, HamJet::Types::XCTypes::FractionOfADegree gpslatitudefraction, HamJet::Types::XCTypes::LongitudeDegrees gpslongitudedegrees, HamJet::Types::XCTypes::FractionOfADegree gpslongitudefraction, HamJet::Types::XCTypes::Satellites gpsnumberofsatellites, HamJet::Types::XCTypes::HDOP gpshdop);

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

    static constexpr uint32_t MaxEncodedSize = 13;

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

    bool operator==(const AdvancedControlGPSPositionAndAccuracy& other) const;

    bool operator!=(const AdvancedControlGPSPositionAndAccuracy& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Enable Advanced Control modes.: 0xff1b
//////////////////////////////////////////////////////////////////////////////
struct AdvancedControlDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAdvancedControlDemand;

    /// Fields:
    bool EnableStationKeeping = HamJet::Types::Default<bool>();
    bool EnableVirtualAnchor = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AdvancedControlDemand() = default;

    /// Create a new parameter group filled with the given values
    AdvancedControlDemand(bool enablestationkeeping, bool enablevirtualanchor);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const AdvancedControlDemand& other) const;

    bool operator!=(const AdvancedControlDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  This message outputs the information from the vessel controller.: 0xff25
//////////////////////////////////////////////////////////////////////////////
struct VesselHeadingAndVelocityStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVesselHeadingAndVelocityStatus;

    /// Fields:
    HamJet::Types::XCTypes::Heading Heading = HamJet::Types::Default<HamJet::Types::XCTypes::Heading>();
    HamJet::Types::XCTypes::Velocity Velocity = HamJet::Types::Default<HamJet::Types::XCTypes::Velocity>();
    HamJet::Types::XCTypes::RateOfTurn RateOfTurn = HamJet::Types::Default<HamJet::Types::XCTypes::RateOfTurn>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VesselHeadingAndVelocityStatus() = default;

    /// Create a new parameter group filled with the given values
    VesselHeadingAndVelocityStatus(HamJet::Types::XCTypes::Heading heading, HamJet::Types::XCTypes::Velocity velocity, HamJet::Types::XCTypes::RateOfTurn rateofturn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const VesselHeadingAndVelocityStatus& other) const;

    bool operator!=(const VesselHeadingAndVelocityStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the vessel heading and velocity demand.: 0xff39
//////////////////////////////////////////////////////////////////////////////
struct VesselHeadingAndVelocityDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVesselHeadingAndVelocityDemand;

    /// Fields:
    HamJet::Types::XCTypes::Heading Heading = HamJet::Types::Default<HamJet::Types::XCTypes::Heading>();
    HamJet::Types::XCTypes::Velocity Velocity = HamJet::Types::Default<HamJet::Types::XCTypes::Velocity>();
    HamJet::Types::XCTypes::MaximumRateOfTurn MaximumRateOfTurn = HamJet::Types::Default<HamJet::Types::XCTypes::MaximumRateOfTurn>();
    HamJet::Types::XCTypes::MaximumAcceleration MaximumSurgeAcceleration = HamJet::Types::Default<HamJet::Types::XCTypes::MaximumAcceleration>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VesselHeadingAndVelocityDemand() = default;

    /// Create a new parameter group filled with the given values
    VesselHeadingAndVelocityDemand(HamJet::Types::XCTypes::Heading heading, HamJet::Types::XCTypes::Velocity velocity, HamJet::Types::XCTypes::MaximumRateOfTurn maximumrateofturn, HamJet::Types::XCTypes::MaximumAcceleration maximumsurgeacceleration);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const VesselHeadingAndVelocityDemand& other) const;

    bool operator!=(const VesselHeadingAndVelocityDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the vessel heading and surge thrust demand.: 0xff3a
//////////////////////////////////////////////////////////////////////////////
struct VesselHeadingAndSurgeThrustDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVesselHeadingAndSurgeThrustDemand;

    /// Fields:
    HamJet::Types::XCTypes::Heading Heading = HamJet::Types::Default<HamJet::Types::XCTypes::Heading>();
    HamJet::Types::XCTypes::Percentage SurgeThrust = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();
    HamJet::Types::XCTypes::MaximumRateOfTurn MaximumRateOfTurn = HamJet::Types::Default<HamJet::Types::XCTypes::MaximumRateOfTurn>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VesselHeadingAndSurgeThrustDemand() = default;

    /// Create a new parameter group filled with the given values
    VesselHeadingAndSurgeThrustDemand(HamJet::Types::XCTypes::Heading heading, HamJet::Types::XCTypes::Percentage surgethrust, HamJet::Types::XCTypes::MaximumRateOfTurn maximumrateofturn);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const VesselHeadingAndSurgeThrustDemand& other) const;

    bool operator!=(const VesselHeadingAndSurgeThrustDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Controls the vessel velocity and yaw thrust demand.: 0xff3b
//////////////////////////////////////////////////////////////////////////////
struct VesselYawThrustAndVelocityDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVesselYawThrustAndVelocityDemand;

    /// Fields:
    HamJet::Types::XCTypes::Percentage YawThrust = HamJet::Types::Default<HamJet::Types::XCTypes::Percentage>();
    HamJet::Types::XCTypes::Velocity Velocity = HamJet::Types::Default<HamJet::Types::XCTypes::Velocity>();
    HamJet::Types::XCTypes::MaximumAcceleration MaximumSurgeAcceleration = HamJet::Types::Default<HamJet::Types::XCTypes::MaximumAcceleration>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VesselYawThrustAndVelocityDemand() = default;

    /// Create a new parameter group filled with the given values
    VesselYawThrustAndVelocityDemand(HamJet::Types::XCTypes::Percentage yawthrust, HamJet::Types::XCTypes::Velocity velocity, HamJet::Types::XCTypes::MaximumAcceleration maximumsurgeacceleration);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const VesselYawThrustAndVelocityDemand& other) const;

    bool operator!=(const VesselYawThrustAndVelocityDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Demands for the mode and RPM specific electric machine.: 0xff3d
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineDemand;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::ElectricMachineMode OperatingMode = HamJet::Types::Default<HamJet::Types::XCTypes::ElectricMachineMode>();
    HamJet::Types::XCTypes::RPMBipolar RPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPMBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineDemand() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineDemand(HamJet::Types::XCTypes::Address location, HamJet::Types::XCTypes::ElectricMachineMode operatingmode, HamJet::Types::XCTypes::RPMBipolar rpm);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricMachineDemand& other) const;

    bool operator!=(const ElectricMachineDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Feedback for a specific electric machine.: 0xff3e
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineFeedback;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::ElectricMachineMode OperatingMode = HamJet::Types::Default<HamJet::Types::XCTypes::ElectricMachineMode>();
    bool GearboxInterlock = HamJet::Types::Default<bool>();
    bool ElectricModeAvailable = HamJet::Types::Default<bool>();
    bool GenerationModeAvailable = HamJet::Types::Default<bool>();
    bool RPMControlIsOK = HamJet::Types::Default<bool>();
    bool PowerIsOK = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::RPMBipolar RPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPMBipolar>();
    HamJet::Types::XCTypes::PowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();
    HamJet::Types::XCTypes::TorqueBipolar Torque = HamJet::Types::Default<HamJet::Types::XCTypes::TorqueBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineFeedback() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineFeedback(HamJet::Types::XCTypes::Address location, HamJet::Types::XCTypes::ElectricMachineMode operatingmode, bool gearboxinterlock, bool electricmodeavailable, bool generationmodeavailable, bool rpmcontrolisok, bool powerisok, HamJet::Types::XCTypes::RPMBipolar rpm, HamJet::Types::XCTypes::PowerBipolar power, HamJet::Types::XCTypes::TorqueBipolar torque);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricMachineFeedback& other) const;

    bool operator!=(const ElectricMachineFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff3f
//////////////////////////////////////////////////////////////////////////////
struct ElectricalSystemFaults : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricalSystemFaults;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    uint64_t Faults = HamJet::Types::Default<uint64_t>();

    static constexpr uint64_t MaxFaults = 72057594037927935;
    static constexpr uint64_t MinFaults = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricalSystemFaults() = default;

    /// Create a new parameter group filled with the given values
    ElectricalSystemFaults(HamJet::Types::XCTypes::Address location, uint64_t faults);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricalSystemFaults& other) const;

    bool operator!=(const ElectricalSystemFaults& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff40
//////////////////////////////////////////////////////////////////////////////
struct ElectricPropulsionFaults : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricPropulsionFaults;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    uint64_t Faults = HamJet::Types::Default<uint64_t>();

    static constexpr uint64_t MaxFaults = 72057594037927935;
    static constexpr uint64_t MinFaults = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricPropulsionFaults() = default;

    /// Create a new parameter group filled with the given values
    ElectricPropulsionFaults(HamJet::Types::XCTypes::Address location, uint64_t faults);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricPropulsionFaults& other) const;

    bool operator!=(const ElectricPropulsionFaults& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff41
//////////////////////////////////////////////////////////////////////////////
struct EnergyStorageSystemStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEnergyStorageSystemStatus;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::PercentageShort StateOfCharge = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::PowerBipolar DischargePower = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();
    HamJet::Types::XCTypes::EnergyStorageSystemStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::EnergyStorageSystemStatus>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EnergyStorageSystemStatus() = default;

    /// Create a new parameter group filled with the given values
    EnergyStorageSystemStatus(HamJet::Types::XCTypes::Address location, HamJet::Types::XCTypes::PercentageShort stateofcharge, HamJet::Types::XCTypes::PowerBipolar dischargepower, HamJet::Types::XCTypes::EnergyStorageSystemStatus status);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const EnergyStorageSystemStatus& other) const;

    bool operator!=(const EnergyStorageSystemStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Demands for the mode and RPM specific electric machine.: 0xff42
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineDemandFlagBased : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineDemandFlagBased;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    bool PTIModeRequest = HamJet::Types::Default<bool>();
    bool PTOModeRequest = HamJet::Types::Default<bool>();
    bool PTIModeStop = HamJet::Types::Default<bool>();
    bool PTOModeStop = HamJet::Types::Default<bool>();
    uint8_t ResetFaultsSequence = HamJet::Types::Default<uint8_t>();
    HamJet::Types::XCTypes::RPMBipolar RPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPMBipolar>();

    static constexpr uint8_t MaxResetFaultsSequence = 3;
    static constexpr uint8_t MinResetFaultsSequence = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineDemandFlagBased() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineDemandFlagBased(HamJet::Types::XCTypes::Address location, bool ptimoderequest, bool ptomoderequest, bool ptimodestop, bool ptomodestop, uint8_t resetfaultssequence, HamJet::Types::XCTypes::RPMBipolar rpm);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricMachineDemandFlagBased& other) const;

    bool operator!=(const ElectricMachineDemandFlagBased& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Feedback for a specific electric machine.: 0xff43
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineFeedbackFlagBased : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineFeedbackFlagBased;

    /// Fields:
    HamJet::Types::XCTypes::Address Location = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    bool PTIModeActive = HamJet::Types::Default<bool>();
    bool PTOModeActive = HamJet::Types::Default<bool>();
    bool PTIModeAvailable = HamJet::Types::Default<bool>();
    bool PTOModeAvailable = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::RPMBipolar RPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPMBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineFeedbackFlagBased() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineFeedbackFlagBased(HamJet::Types::XCTypes::Address location, bool ptimodeactive, bool ptomodeactive, bool ptimodeavailable, bool ptomodeavailable, HamJet::Types::XCTypes::RPMBipolar rpm);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricMachineFeedbackFlagBased& other) const;

    bool operator!=(const ElectricMachineFeedbackFlagBased& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the status of an electrical system's DC-Link. This is reported for each DC-Link on the vessel,
//  which can be maximum of one per electrical system.: 0xff44
//////////////////////////////////////////////////////////////////////////////
struct DCLinkStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDCLinkStatus;

    /// Fields:
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    HamJet::Types::XCTypes::MonitoredVoltageShortish Voltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageShortish>();
    bool HasFault = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::Discrete InsulationFault = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    bool BusFault = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DCLinkStatus() = default;

    /// Create a new parameter group filled with the given values
    DCLinkStatus(HamJet::Types::XCTypes::OperationalStatus status, HamJet::Types::XCTypes::MonitoredVoltageShortish voltage, bool hasfault, HamJet::Types::XCTypes::Discrete insulationfault, bool busfault);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const DCLinkStatus& other) const;

    bool operator!=(const DCLinkStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the overall operational status of a Genset (Generator Set), output loading, and faults.
//  The Genset instance within the electrical system is specified in the "Genset" field.: 0xff45
//////////////////////////////////////////////////////////////////////////////
struct GensetStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGensetStatus;

    /// Fields:
    HamJet::Types::XCTypes::Genset Genset = HamJet::Types::Default<HamJet::Types::XCTypes::Genset>();
    HamJet::Types::XCTypes::GensetStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::GensetStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredPercentageShort LoadPercentage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredPercentageShort>();
    HamJet::Types::XCTypes::MonitoredPowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredPowerBipolar>();
    HamJet::Types::XCTypes::MonitoredTorqueBipolar Torque = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTorqueBipolar>();
    bool WarmUpInProgress = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GensetStatus() = default;

    /// Create a new parameter group filled with the given values
    GensetStatus(HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::GensetStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::MonitoredPercentageShort loadpercentage, HamJet::Types::XCTypes::MonitoredPowerBipolar power, HamJet::Types::XCTypes::MonitoredTorqueBipolar torque, bool warmupinprogress);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const GensetStatus& other) const;

    bool operator!=(const GensetStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a Genset's engine, its speed, and faults.: 0xff46
//////////////////////////////////////////////////////////////////////////////
struct GensetEngineStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGensetEngineStatus;

    /// Fields:
    HamJet::Types::XCTypes::Genset Genset = HamJet::Types::Default<HamJet::Types::XCTypes::Genset>();
    HamJet::Types::XCTypes::OperationalStatus EngineStatus = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::RPM RPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GensetEngineStatus() = default;

    /// Create a new parameter group filled with the given values
    GensetEngineStatus(HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::OperationalStatus enginestatus, bool hasfault, bool inlocal, HamJet::Types::XCTypes::RPM rpm);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const GensetEngineStatus& other) const;

    bool operator!=(const GensetEngineStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a Genset's electric machine, its fault status, and temperatures.: 0xff47
//////////////////////////////////////////////////////////////////////////////
struct GensetElectricMachineStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGensetElectricMachineStatus;

    /// Fields:
    HamJet::Types::XCTypes::Genset Genset = HamJet::Types::Default<HamJet::Types::XCTypes::Genset>();
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredTemperature UWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature VWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature WWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature DBearingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature NBearingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GensetElectricMachineStatus() = default;

    /// Create a new parameter group filled with the given values
    GensetElectricMachineStatus(HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature dbearingtemperature, HamJet::Types::XCTypes::MonitoredTemperature nbearingtemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const GensetElectricMachineStatus& other) const;

    bool operator!=(const GensetElectricMachineStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of an electrical system's Battery System, its fault status, and state of charge.: 0xff48
//////////////////////////////////////////////////////////////////////////////
struct BatterySystemStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatterySystemStatus;

    /// Fields:
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::PercentageShort StateOfCharge = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::BatteryChargeLevel ChargeLevel = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryChargeLevel>();
    HamJet::Types::XCTypes::Voltage PackVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::Voltage>();
    HamJet::Types::XCTypes::CurrentBipolarUltraHigh Current = HamJet::Types::Default<HamJet::Types::XCTypes::CurrentBipolarUltraHigh>();
    HamJet::Types::XCTypes::EnergyShortish AvailableEnergy = HamJet::Types::Default<HamJet::Types::XCTypes::EnergyShortish>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatterySystemStatus() = default;

    /// Create a new parameter group filled with the given values
    BatterySystemStatus(HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::PercentageShort stateofcharge, HamJet::Types::XCTypes::BatteryChargeLevel chargelevel, HamJet::Types::XCTypes::Voltage packvoltage, HamJet::Types::XCTypes::CurrentBipolarUltraHigh current, HamJet::Types::XCTypes::EnergyShortish availableenergy);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatterySystemStatus& other) const;

    bool operator!=(const BatterySystemStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the power of a Battery System, and also its available charge and discharge powers.: 0xff49
//////////////////////////////////////////////////////////////////////////////
struct BatterySystemPowerStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatterySystemPowerStatus;

    /// Fields:
    HamJet::Types::XCTypes::PowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();
    HamJet::Types::XCTypes::PercentageShort PowerPercentage = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::PowerBipolar AvailableDischargePower = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();
    HamJet::Types::XCTypes::PowerBipolar AvailableChargePower = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatterySystemPowerStatus() = default;

    /// Create a new parameter group filled with the given values
    BatterySystemPowerStatus(HamJet::Types::XCTypes::PowerBipolar power, HamJet::Types::XCTypes::PercentageShort powerpercentage, HamJet::Types::XCTypes::PowerBipolar availabledischargepower, HamJet::Types::XCTypes::PowerBipolar availablechargepower);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatterySystemPowerStatus& other) const;

    bool operator!=(const BatterySystemPowerStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the temperature and humidity of a Battery System's environment, i.e., the battery space.: 0xff4a
//////////////////////////////////////////////////////////////////////////////
struct BatterySystemEnvironmentStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatterySystemEnvironmentStatus;

    /// Fields:
    HamJet::Types::XCTypes::MonitoredTemperature AmbientTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredPercentageShort AmbientHumidity = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredPercentageShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatterySystemEnvironmentStatus() = default;

    /// Create a new parameter group filled with the given values
    BatterySystemEnvironmentStatus(HamJet::Types::XCTypes::MonitoredTemperature ambienttemperature, HamJet::Types::XCTypes::MonitoredPercentageShort ambienthumidity);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatterySystemEnvironmentStatus& other) const;

    bool operator!=(const BatterySystemEnvironmentStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports a Battery String Group's operational status, fault status, and electrical status.
//  A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
//  to connect to the DC-Link.: 0xff4b
//////////////////////////////////////////////////////////////////////////////
struct BatteryStringGroupStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryStringGroupStatus;

    /// Fields:
    HamJet::Types::XCTypes::BatteryStringGroup BatteryStringGroup = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryStringGroup>();
    HamJet::Types::XCTypes::BatteryStringGroupStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryStringGroupStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredPowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredPowerBipolar>();
    HamJet::Types::XCTypes::MonitoredVoltageShortish BatteryBusVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageShortish>();
    HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish Current = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryStringGroupStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryStringGroupStatus(HamJet::Types::XCTypes::BatteryStringGroup batterystringgroup, HamJet::Types::XCTypes::BatteryStringGroupStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::MonitoredPowerBipolar power, HamJet::Types::XCTypes::MonitoredVoltageShortish batterybusvoltage, HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish current);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryStringGroupStatus& other) const;

    bool operator!=(const BatteryStringGroupStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the status of the filter attached to the Battery String Group's DC/DC converter.
//  A Battery String Group's filter typically contains 3 physical windings, named U, V, and W. These are
//  reported in the associated fields.
//  A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
//  to connect to the DC-Link.: 0xff4c
//////////////////////////////////////////////////////////////////////////////
struct BatteryStringGroupFilterStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryStringGroupFilterStatus;

    /// Fields:
    HamJet::Types::XCTypes::BatteryStringGroup BatteryStringGroup = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryStringGroup>();
    bool HasFault = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredTemperature UWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature VWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature WWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryStringGroupFilterStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryStringGroupFilterStatus(HamJet::Types::XCTypes::BatteryStringGroup batterystringgroup, bool hasfault, HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryStringGroupFilterStatus& other) const;

    bool operator!=(const BatteryStringGroupFilterStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the status of a Battery String including: operational status, disconnector state, fault status,
//  local control status, state of charge, and cell balancing state.: 0xff4d
//////////////////////////////////////////////////////////////////////////////
struct BatteryStringStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryStringStatus;

    /// Fields:
    HamJet::Types::XCTypes::BatteryString BatteryString = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryString>();
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    HamJet::Types::XCTypes::Discrete DisconnectorState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    bool StringHasFault = HamJet::Types::Default<bool>();
    bool DisconnectorHasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::PercentageShort StateOfCharge = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::BatteryChargeLevel ChargeLevel = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryChargeLevel>();
    HamJet::Types::XCTypes::PercentageShort AbsoluteStateOfCharge = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::PercentageShort StateOfHealth = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryStringStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryStringStatus(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::OperationalStatus status, HamJet::Types::XCTypes::Discrete disconnectorstate, bool stringhasfault, bool disconnectorhasfault, bool inlocal, HamJet::Types::XCTypes::PercentageShort stateofcharge, HamJet::Types::XCTypes::BatteryChargeLevel chargelevel, HamJet::Types::XCTypes::PercentageShort absolutestateofcharge, HamJet::Types::XCTypes::PercentageShort stateofhealth);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryStringStatus& other) const;

    bool operator!=(const BatteryStringStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the electrical status of a Battery String including: Voltage, Current, and Power.: 0xff4e
//////////////////////////////////////////////////////////////////////////////
struct BatteryStringElectricalStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryStringElectricalStatus;

    /// Fields:
    HamJet::Types::XCTypes::BatteryString BatteryString = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryString>();
    HamJet::Types::XCTypes::MonitoredVoltageShortish Voltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageShortish>();
    HamJet::Types::XCTypes::CurrentBipolarUltraHigh Current = HamJet::Types::Default<HamJet::Types::XCTypes::CurrentBipolarUltraHigh>();
    HamJet::Types::XCTypes::PowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryStringElectricalStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryStringElectricalStatus(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::MonitoredVoltageShortish voltage, HamJet::Types::XCTypes::CurrentBipolarUltraHigh current, HamJet::Types::XCTypes::PowerBipolar power);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryStringElectricalStatus& other) const;

    bool operator!=(const BatteryStringElectricalStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the Battery String's Cell Voltage status.: 0xff4f
//////////////////////////////////////////////////////////////////////////////
struct BatteryCellVoltages : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryCellVoltages;

    /// Fields:
    HamJet::Types::XCTypes::BatteryString BatteryString = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryString>();
    HamJet::Types::XCTypes::MonitoredVoltageLow MinimumCellVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageLow>();
    HamJet::Types::XCTypes::MonitoredVoltageLow AverageCellVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageLow>();
    HamJet::Types::XCTypes::MonitoredVoltageLow MaximumCellVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageLow>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryCellVoltages() = default;

    /// Create a new parameter group filled with the given values
    BatteryCellVoltages(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::MonitoredVoltageLow minimumcellvoltage, HamJet::Types::XCTypes::MonitoredVoltageLow averagecellvoltage, HamJet::Types::XCTypes::MonitoredVoltageLow maximumcellvoltage);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryCellVoltages& other) const;

    bool operator!=(const BatteryCellVoltages& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the Battery String's Cell status.: 0xff50
//////////////////////////////////////////////////////////////////////////////
struct BatteryCellStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryCellStatus;

    /// Fields:
    HamJet::Types::XCTypes::BatteryString BatteryString = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryString>();
    HamJet::Types::XCTypes::PercentageShort CellBalanceMinimum = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::PercentageShort CellBalanceMaximum = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::PercentageShort CellBalanceAverage = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::Discrete CellBalancingIsActive = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryCellStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryCellStatus(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::PercentageShort cellbalanceminimum, HamJet::Types::XCTypes::PercentageShort cellbalancemaximum, HamJet::Types::XCTypes::PercentageShort cellbalanceaverage, HamJet::Types::XCTypes::Discrete cellbalancingisactive);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryCellStatus& other) const;

    bool operator!=(const BatteryCellStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a House Load attached to an electrical system.
//  Also reports its fault status, local control status, and its input (DC-Link) Voltage.: 0xff51
//////////////////////////////////////////////////////////////////////////////
struct HouseLoadStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHouseLoadStatus;

    /// Fields:
    HamJet::Types::XCTypes::HouseLoad HouseLoad = HamJet::Types::Default<HamJet::Types::XCTypes::HouseLoad>();
    HamJet::Types::XCTypes::HouseLoadStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::HouseLoadStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredVoltageShortish DCLinkVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageShortish>();
    HamJet::Types::XCTypes::BreakerState BreakerState = HamJet::Types::Default<HamJet::Types::XCTypes::BreakerState>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HouseLoadStatus() = default;

    /// Create a new parameter group filled with the given values
    HouseLoadStatus(HamJet::Types::XCTypes::HouseLoad houseload, HamJet::Types::XCTypes::HouseLoadStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::MonitoredVoltageShortish dclinkvoltage, HamJet::Types::XCTypes::BreakerState breakerstate);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HouseLoadStatus& other) const;

    bool operator!=(const HouseLoadStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports a House Load's electrical status including: AC Voltage, Output Power, Output Current, and Frequency.: 0xff52
//////////////////////////////////////////////////////////////////////////////
struct HouseLoadFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHouseLoadFeedback;

    /// Fields:
    HamJet::Types::XCTypes::HouseLoad HouseLoad = HamJet::Types::Default<HamJet::Types::XCTypes::HouseLoad>();
    HamJet::Types::XCTypes::MonitoredVoltageShortish ACVoltage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredVoltageShortish>();
    HamJet::Types::XCTypes::MonitoredPowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredPowerBipolar>();
    HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish Current = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish>();
    HamJet::Types::XCTypes::MonitoredFrequencyShort Frequency = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredFrequencyShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HouseLoadFeedback() = default;

    /// Create a new parameter group filled with the given values
    HouseLoadFeedback(HamJet::Types::XCTypes::HouseLoad houseload, HamJet::Types::XCTypes::MonitoredVoltageShortish acvoltage, HamJet::Types::XCTypes::MonitoredPowerBipolar power, HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish current, HamJet::Types::XCTypes::MonitoredFrequencyShort frequency);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HouseLoadFeedback& other) const;

    bool operator!=(const HouseLoadFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the status of a House Load's transformer and filter, including: fault status, winding temperatures, and filter temperature.
//  A House transformer typically has 3 windings, named U, V, and W.: 0xff53
//////////////////////////////////////////////////////////////////////////////
struct HouseLoadTransformerStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHouseLoadTransformerStatus;

    /// Fields:
    HamJet::Types::XCTypes::HouseLoad HouseLoad = HamJet::Types::Default<HamJet::Types::XCTypes::HouseLoad>();
    bool FilterHasFault = HamJet::Types::Default<bool>();
    bool TransformerHasFault = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredTemperature UWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature VWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature WWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature FilterTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HouseLoadTransformerStatus() = default;

    /// Create a new parameter group filled with the given values
    HouseLoadTransformerStatus(HamJet::Types::XCTypes::HouseLoad houseload, bool filterhasfault, bool transformerhasfault, HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature filtertemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HouseLoadTransformerStatus& other) const;

    bool operator!=(const HouseLoadTransformerStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the overall status of all Shore Charging systems within the electrical system.: 0xff54
//////////////////////////////////////////////////////////////////////////////
struct ShoreChargingSystemStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNShoreChargingSystemStatus;

    /// Fields:
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    HamJet::Types::XCTypes::PercentageShort TargetStateOfCharge = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    HamJet::Types::XCTypes::TimeIntervalCoarse ChargeTimeRemaining = HamJet::Types::Default<HamJet::Types::XCTypes::TimeIntervalCoarse>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool ChargePermissionIsGranted = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ShoreChargingSystemStatus() = default;

    /// Create a new parameter group filled with the given values
    ShoreChargingSystemStatus(HamJet::Types::XCTypes::OperationalStatus status, HamJet::Types::XCTypes::PercentageShort targetstateofcharge, HamJet::Types::XCTypes::TimeIntervalCoarse chargetimeremaining, bool hasfault, bool chargepermissionisgranted);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ShoreChargingSystemStatus& other) const;

    bool operator!=(const ShoreChargingSystemStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the status of a Shore Charging Inlet within an electrical system. Includes the plug state,
//  charge state, disconnector state, and fuse state.: 0xff55
//////////////////////////////////////////////////////////////////////////////
struct ShoreChargingInletStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNShoreChargingInletStatus;

    /// Fields:
    HamJet::Types::XCTypes::ShoreChargingInlet Inlet = HamJet::Types::Default<HamJet::Types::XCTypes::ShoreChargingInlet>();
    HamJet::Types::XCTypes::ShoreChargingPlugState PlugState = HamJet::Types::Default<HamJet::Types::XCTypes::ShoreChargingPlugState>();
    HamJet::Types::XCTypes::ShoreChargingChargeState ChargeState = HamJet::Types::Default<HamJet::Types::XCTypes::ShoreChargingChargeState>();
    uint8_t Faults = HamJet::Types::Default<uint8_t>();
    HamJet::Types::XCTypes::Discrete HighSideDisconnectorState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete LowSideDisconnectorState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HighSideFuseState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete LowSideFuseState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();

    static constexpr uint8_t MaxFaults = 15;
    static constexpr uint8_t MinFaults = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ShoreChargingInletStatus() = default;

    /// Create a new parameter group filled with the given values
    ShoreChargingInletStatus(HamJet::Types::XCTypes::ShoreChargingInlet inlet, HamJet::Types::XCTypes::ShoreChargingPlugState plugstate, HamJet::Types::XCTypes::ShoreChargingChargeState chargestate, uint8_t faults, HamJet::Types::XCTypes::Discrete highsidedisconnectorstate, HamJet::Types::XCTypes::Discrete lowsidedisconnectorstate, HamJet::Types::XCTypes::Discrete highsidefusestate, HamJet::Types::XCTypes::Discrete lowsidefusestate);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ShoreChargingInletStatus& other) const;

    bool operator!=(const ShoreChargingInletStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the electrical state of a Shore Charging Inlet within an electrical system.: 0xff56
//////////////////////////////////////////////////////////////////////////////
struct ShoreChargingInletElectricalStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNShoreChargingInletElectricalStatus;

    /// Fields:
    HamJet::Types::XCTypes::ShoreChargingInlet Inlet = HamJet::Types::Default<HamJet::Types::XCTypes::ShoreChargingInlet>();
    HamJet::Types::XCTypes::Voltage Voltage = HamJet::Types::Default<HamJet::Types::XCTypes::Voltage>();
    HamJet::Types::XCTypes::CurrentBipolarUltraHigh Current = HamJet::Types::Default<HamJet::Types::XCTypes::CurrentBipolarUltraHigh>();
    HamJet::Types::XCTypes::PowerBipolar Power = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ShoreChargingInletElectricalStatus() = default;

    /// Create a new parameter group filled with the given values
    ShoreChargingInletElectricalStatus(HamJet::Types::XCTypes::ShoreChargingInlet inlet, HamJet::Types::XCTypes::Voltage voltage, HamJet::Types::XCTypes::CurrentBipolarUltraHigh current, HamJet::Types::XCTypes::PowerBipolar power);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ShoreChargingInletElectricalStatus& other) const;

    bool operator!=(const ShoreChargingInletElectricalStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the temperature state of a Shore Charging Inlet within an electrical system.: 0xff57
//////////////////////////////////////////////////////////////////////////////
struct ShoreChargingInletTemperatureStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNShoreChargingInletTemperatureStatus;

    /// Fields:
    HamJet::Types::XCTypes::ShoreChargingInlet Inlet = HamJet::Types::Default<HamJet::Types::XCTypes::ShoreChargingInlet>();
    HamJet::Types::XCTypes::Temperature HighSideInletTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::Temperature>();
    HamJet::Types::XCTypes::Temperature LowSideInletTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::Temperature>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ShoreChargingInletTemperatureStatus() = default;

    /// Create a new parameter group filled with the given values
    ShoreChargingInletTemperatureStatus(HamJet::Types::XCTypes::ShoreChargingInlet inlet, HamJet::Types::XCTypes::Temperature highsideinlettemperature, HamJet::Types::XCTypes::Temperature lowsideinlettemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ShoreChargingInletTemperatureStatus& other) const;

    bool operator!=(const ShoreChargingInletTemperatureStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of an Electric Converter within an electrical system.
//  An Electric Converter generically refers to a variety of devices.
//  The specific function is identified in the Function field.: 0xff58
//////////////////////////////////////////////////////////////////////////////
struct ElectricConverterStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricConverterStatus;

    /// Fields:
    HamJet::Types::XCTypes::ElectricConverterFunction Function = HamJet::Types::Default<HamJet::Types::XCTypes::ElectricConverterFunction>();
    uint8_t FunctionInstance = HamJet::Types::Default<uint8_t>();
    HamJet::Types::XCTypes::ElectricConverter Converter = HamJet::Types::Default<HamJet::Types::XCTypes::ElectricConverter>();
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    bool InLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::Discrete DisconnectorState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete FuseState = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::MonitoredTemperature JunctionTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature BaseplateTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();

    static constexpr uint8_t MaxFunctionInstance = 15;
    static constexpr uint8_t MinFunctionInstance = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricConverterStatus() = default;

    /// Create a new parameter group filled with the given values
    ElectricConverterStatus(HamJet::Types::XCTypes::ElectricConverterFunction function, uint8_t functioninstance, HamJet::Types::XCTypes::ElectricConverter converter, HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::Discrete disconnectorstate, HamJet::Types::XCTypes::Discrete fusestate, HamJet::Types::XCTypes::MonitoredTemperature junctiontemperature, HamJet::Types::XCTypes::MonitoredTemperature baseplatetemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricConverterStatus& other) const;

    bool operator!=(const ElectricConverterStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the overall status of the Electrical System.: 0xff59
//////////////////////////////////////////////////////////////////////////////
struct HighVoltagePowerSystemStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHighVoltagePowerSystemStatus;

    /// Fields:
    HamJet::Types::XCTypes::ElectricalSystemStartStopStatus StartStopStatus = HamJet::Types::XCTypes::ElectricalSystemStartStopStatus::NotFitted;
    HamJet::Types::XCTypes::ElectricalSystemPowerMode PowerMode = HamJet::Types::Default<HamJet::Types::XCTypes::ElectricalSystemPowerMode>();
    bool ResetIsRequired = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HighVoltagePowerSystemStatus() = default;

    /// Create a new parameter group filled with the given values
    HighVoltagePowerSystemStatus(HamJet::Types::XCTypes::ElectricalSystemStartStopStatus startstopstatus, HamJet::Types::XCTypes::ElectricalSystemPowerMode powermode, bool resetisrequired);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HighVoltagePowerSystemStatus& other) const;

    bool operator!=(const HighVoltagePowerSystemStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the Demand (control set point) values provided to the powertrain's control system.: 0xff5a
//////////////////////////////////////////////////////////////////////////////
struct HybridPowertrainDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHybridPowertrainDemand;

    /// Fields:
    HamJet::Types::XCTypes::RPM PropulsionLineRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HybridPowertrainDemand() = default;

    /// Create a new parameter group filled with the given values
    HybridPowertrainDemand(HamJet::Types::XCTypes::RPM propulsionlinerpm);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HybridPowertrainDemand& other) const;

    bool operator!=(const HybridPowertrainDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the state of a Hybrid Powertrain.: 0xff5b
//////////////////////////////////////////////////////////////////////////////
struct HybridPowertrainStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHybridPowertrainStatus;

    /// Fields:
    HamJet::Types::XCTypes::ElectricPropulsionStatus ElectricPropulsionStatus = HamJet::Types::Default<HamJet::Types::XCTypes::ElectricPropulsionStatus>();
    bool ElectricPropulsionHasFault = HamJet::Types::Default<bool>();
    bool ElectricPropulsionInLocal = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::RPMBipolar PropulsionLineRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPMBipolar>();
    HamJet::Types::XCTypes::PropulsionLinePowerMode PowerMode = HamJet::Types::Default<HamJet::Types::XCTypes::PropulsionLinePowerMode>();
    HamJet::Types::XCTypes::TransmissionGear ShaftEngagement = HamJet::Types::Default<HamJet::Types::XCTypes::TransmissionGear>();
    HamJet::Types::XCTypes::Discrete ZeroThrustElectricStopStatus = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::TimeIntervalShort ZeroThrustElectricStopTimeout = HamJet::Types::Default<HamJet::Types::XCTypes::TimeIntervalShort>();
    HamJet::Types::XCTypes::TimeIntervalShort EngineStopTimeout = HamJet::Types::Default<HamJet::Types::XCTypes::TimeIntervalShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HybridPowertrainStatus() = default;

    /// Create a new parameter group filled with the given values
    HybridPowertrainStatus(HamJet::Types::XCTypes::ElectricPropulsionStatus electricpropulsionstatus, bool electricpropulsionhasfault, bool electricpropulsioninlocal, HamJet::Types::XCTypes::RPMBipolar propulsionlinerpm, HamJet::Types::XCTypes::PropulsionLinePowerMode powermode, HamJet::Types::XCTypes::TransmissionGear shaftengagement, HamJet::Types::XCTypes::Discrete zerothrustelectricstopstatus, HamJet::Types::XCTypes::TimeIntervalShort zerothrustelectricstoptimeout, HamJet::Types::XCTypes::TimeIntervalShort enginestoptimeout);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HybridPowertrainStatus& other) const;

    bool operator!=(const HybridPowertrainStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the maximum available RPM value for each Propulsion-Line mode.
//  Modes that are not available will be set to NotFitted.: 0xff5c
//////////////////////////////////////////////////////////////////////////////
struct HybridPowertrainModeLimits : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHybridPowertrainModeLimits;

    /// Fields:
    HamJet::Types::XCTypes::RPM MaximumElectricRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::RPM MaximumDieselRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::RPM MaximumGenerationRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::RPM MaximumBoostRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HybridPowertrainModeLimits() = default;

    /// Create a new parameter group filled with the given values
    HybridPowertrainModeLimits(HamJet::Types::XCTypes::RPM maximumelectricrpm, HamJet::Types::XCTypes::RPM maximumdieselrpm, HamJet::Types::XCTypes::RPM maximumgenerationrpm, HamJet::Types::XCTypes::RPM maximumboostrpm);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HybridPowertrainModeLimits& other) const;

    bool operator!=(const HybridPowertrainModeLimits& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the overall RPM limits of the Propulsion-Line.: 0xff5d
//////////////////////////////////////////////////////////////////////////////
struct HybridPowertrainLimits : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHybridPowertrainLimits;

    /// Fields:
    HamJet::Types::XCTypes::RPM IdleRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::RPM MaximumRPM = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();
    HamJet::Types::XCTypes::RPM MaximumGenerationPowerPoint = HamJet::Types::Default<HamJet::Types::XCTypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HybridPowertrainLimits() = default;

    /// Create a new parameter group filled with the given values
    HybridPowertrainLimits(HamJet::Types::XCTypes::RPM idlerpm, HamJet::Types::XCTypes::RPM maximumrpm, HamJet::Types::XCTypes::RPM maximumgenerationpowerpoint);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const HybridPowertrainLimits& other) const;

    bool operator!=(const HybridPowertrainLimits& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a Propulsion-Line's Electric Machine. Also reports its fault status and load percentage.: 0xff5e
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineStatus;

    /// Fields:
    HamJet::Types::XCTypes::OperationalStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::OperationalStatus>();
    bool HasFault = HamJet::Types::Default<bool>();
    HamJet::Types::XCTypes::MonitoredPercentageShort LoadPercentage = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredPercentageShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineStatus() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineStatus(HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, HamJet::Types::XCTypes::MonitoredPercentageShort loadpercentage);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricMachineStatus& other) const;

    bool operator!=(const ElectricMachineStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the temperature of a Propulsion-Line's Electric Machine. Includes winding and bearing temperatures.
//  An Electric Machine typically contains 3 physical windings, named U, V, and W. And it typically
//  has two bearings, named D (drive) and N (neutral).: 0xff5f
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineTemperatures : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineTemperatures;

    /// Fields:
    HamJet::Types::XCTypes::MonitoredTemperature UWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature VWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature WWindingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature DBearingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature NBearingTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineTemperatures() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineTemperatures(HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature dbearingtemperature, HamJet::Types::XCTypes::MonitoredTemperature nbearingtemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricMachineTemperatures& other) const;

    bool operator!=(const ElectricMachineTemperatures& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the vessel's estimated remaining range in distance and time.: 0xff60
//////////////////////////////////////////////////////////////////////////////
struct ElectricRangeFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricRangeFeedback;

    /// Fields:
    HamJet::Types::XCTypes::RangeDistance DistanceRemaining = HamJet::Types::Default<HamJet::Types::XCTypes::RangeDistance>();
    HamJet::Types::XCTypes::RangeTime TimeRemaining = HamJet::Types::Default<HamJet::Types::XCTypes::RangeTime>();
    HamJet::Types::XCTypes::RangeTime TimeToFullCharge = HamJet::Types::Default<HamJet::Types::XCTypes::RangeTime>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricRangeFeedback() = default;

    /// Create a new parameter group filled with the given values
    ElectricRangeFeedback(HamJet::Types::XCTypes::RangeDistance distanceremaining, HamJet::Types::XCTypes::RangeTime timeremaining, HamJet::Types::XCTypes::RangeTime timetofullcharge);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricRangeFeedback& other) const;

    bool operator!=(const ElectricRangeFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Vessel power mode and mode availability information for Electric and Hybrid vessels.: 0xff61
//////////////////////////////////////////////////////////////////////////////
struct ElectricAndHybridVesselStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricAndHybridVesselStatus;

    /// Fields:
    HamJet::Types::XCTypes::VesselPowerMode VesselPowerMode = HamJet::Types::Default<HamJet::Types::XCTypes::VesselPowerMode>();
    bool HybridAutomaticIsAvailable = HamJet::Types::Default<bool>();
    bool HybridElectricIsAvailable = HamJet::Types::Default<bool>();
    bool HybridBoostIsAvailable = HamJet::Types::Default<bool>();
    bool HybridDieselIsAvailable = HamJet::Types::Default<bool>();
    bool HybridGenerationIsAvailable = HamJet::Types::Default<bool>();
    bool ShoreChargingStartIsAvailable = HamJet::Types::Default<bool>();
    bool ShoreChargingStopIsAvailable = HamJet::Types::Default<bool>();
    bool ElectricalSystemStopIsAvailable[2] = { HamJet::Types::Default<bool>(),
        HamJet::Types::Default<bool>() };
    bool ElectricalSystemSwitchboardStartIsAvailable[2] = { HamJet::Types::Default<bool>(),
        HamJet::Types::Default<bool>() };
    bool ElectricalSystemGensetStartIsAvailable[2] = { HamJet::Types::Default<bool>(),
        HamJet::Types::Default<bool>() };
    bool BeginGensetWarmUpIsAvailable[2] = { HamJet::Types::Default<bool>(),
        HamJet::Types::Default<bool>() };
    bool CancelGensetWarmUpIsAvailable[2] = { HamJet::Types::Default<bool>(),
        HamJet::Types::Default<bool>() };

    static const uint32_t ElectricalSystemStopIsAvailableCapacity = 2;
    static const uint32_t ElectricalSystemSwitchboardStartIsAvailableCapacity = 2;
    static const uint32_t ElectricalSystemGensetStartIsAvailableCapacity = 2;
    static const uint32_t BeginGensetWarmUpIsAvailableCapacity = 2;
    static const uint32_t CancelGensetWarmUpIsAvailableCapacity = 2;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricAndHybridVesselStatus() = default;

    /// Create a new parameter group filled with the given values
    ElectricAndHybridVesselStatus(HamJet::Types::XCTypes::VesselPowerMode vesselpowermode, bool hybridautomaticisavailable, bool hybridelectricisavailable, bool hybridboostisavailable, bool hybriddieselisavailable, bool hybridgenerationisavailable, bool shorechargingstartisavailable, bool shorechargingstopisavailable, const bool* electricalsystemstopisavailable, uint32_t numElectricalSystemStopIsAvailable, const bool* electricalsystemswitchboardstartisavailable, uint32_t numElectricalSystemSwitchboardStartIsAvailable, const bool* electricalsystemgensetstartisavailable, uint32_t numElectricalSystemGensetStartIsAvailable, const bool* begingensetwarmupisavailable, uint32_t numBeginGensetWarmUpIsAvailable, const bool* cancelgensetwarmupisavailable, uint32_t numCancelGensetWarmUpIsAvailable);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricAndHybridVesselStatus& other) const;

    bool operator!=(const ElectricAndHybridVesselStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Electric and hybrid-specific button input for associated input to an Operator Position.: 0xff62
//////////////////////////////////////////////////////////////////////////////
struct ElectricAndHybridButtonInput : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricAndHybridButtonInput;

    /// Fields:
    HamJet::Types::XCTypes::Discrete HybridAutomatic = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HybridElectric = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HybridDiesel = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HybridGeneration = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HybridBoost = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete ClearElectricalSystemFaults[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>() };
    HamJet::Types::XCTypes::Discrete ShoreChargingStart = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete ShoreChargingStop = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HybridGensetNominal = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete HybridGensetMaximum = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();
    HamJet::Types::XCTypes::Discrete ElectricalSystemStop[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>() };
    HamJet::Types::XCTypes::Discrete ElectricalSystemSwitchboardStart[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>() };
    HamJet::Types::XCTypes::Discrete ElectricalSystemGensetStart[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>() };
    HamJet::Types::XCTypes::Discrete BeginGensetWarmUp[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>() };
    HamJet::Types::XCTypes::Discrete CancelGensetWarmUp[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>() };

    static const uint32_t ClearElectricalSystemFaultsCapacity = 2;
    static const uint32_t ElectricalSystemStopCapacity = 2;
    static const uint32_t ElectricalSystemSwitchboardStartCapacity = 2;
    static const uint32_t ElectricalSystemGensetStartCapacity = 2;
    static const uint32_t BeginGensetWarmUpCapacity = 2;
    static const uint32_t CancelGensetWarmUpCapacity = 2;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricAndHybridButtonInput() = default;

    /// Create a new parameter group filled with the given values
    ElectricAndHybridButtonInput(HamJet::Types::XCTypes::Discrete hybridautomatic, HamJet::Types::XCTypes::Discrete hybridelectric, HamJet::Types::XCTypes::Discrete hybriddiesel, HamJet::Types::XCTypes::Discrete hybridgeneration, HamJet::Types::XCTypes::Discrete hybridboost, const HamJet::Types::XCTypes::Discrete* clearelectricalsystemfaults, uint32_t numClearElectricalSystemFaults, HamJet::Types::XCTypes::Discrete shorechargingstart, HamJet::Types::XCTypes::Discrete shorechargingstop, HamJet::Types::XCTypes::Discrete hybridgensetnominal, HamJet::Types::XCTypes::Discrete hybridgensetmaximum, const HamJet::Types::XCTypes::Discrete* electricalsystemstop, uint32_t numElectricalSystemStop, const HamJet::Types::XCTypes::Discrete* electricalsystemswitchboardstart, uint32_t numElectricalSystemSwitchboardStart, const HamJet::Types::XCTypes::Discrete* electricalsystemgensetstart, uint32_t numElectricalSystemGensetStart, const HamJet::Types::XCTypes::Discrete* begingensetwarmup, uint32_t numBeginGensetWarmUp, const HamJet::Types::XCTypes::Discrete* cancelgensetwarmup, uint32_t numCancelGensetWarmUp);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ElectricAndHybridButtonInput& other) const;

    bool operator!=(const ElectricAndHybridButtonInput& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Button input for associated input to an Operator Position.: 0xff63
//////////////////////////////////////////////////////////////////////////////
struct OperatorPositionButtonInput : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNOperatorPositionButtonInput;

    /// Fields:
    HamJet::Types::XCTypes::Discrete AlarmAckOrSilence = HamJet::Types::Default<HamJet::Types::XCTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    OperatorPositionButtonInput() = default;

    /// Create a new parameter group filled with the given values
    OperatorPositionButtonInput(HamJet::Types::XCTypes::Discrete alarmackorsilence);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const OperatorPositionButtonInput& other) const;

    bool operator!=(const OperatorPositionButtonInput& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Operator Position Alarm Status: 0xff64
//////////////////////////////////////////////////////////////////////////////
struct OperatorPositionStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNOperatorPositionStatus;

    /// Fields:
    HamJet::Types::XCTypes::ControlStation ControlStation = HamJet::Types::Default<HamJet::Types::XCTypes::ControlStation>();
    HamJet::Types::XCTypes::OperatorPosition OperatorPosition = HamJet::Types::Default<HamJet::Types::XCTypes::OperatorPosition>();
    HamJet::Types::XCTypes::AlarmCode IndicatedAlarmCode = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmCode>();
    HamJet::Types::XCTypes::Address IndicatedAlarmSource = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::AlarmSubcode IndicatedAlarmSubcode = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmSubcode>();
    HamJet::Types::XCTypes::AlarmOrigin IndicatedAlarmOrigin = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmOrigin>();
    bool InControl = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    OperatorPositionStatus() = default;

    /// Create a new parameter group filled with the given values
    OperatorPositionStatus(HamJet::Types::XCTypes::ControlStation controlstation, HamJet::Types::XCTypes::OperatorPosition operatorposition, HamJet::Types::XCTypes::AlarmCode indicatedalarmcode, HamJet::Types::XCTypes::Address indicatedalarmsource, HamJet::Types::XCTypes::AlarmSubcode indicatedalarmsubcode, HamJet::Types::XCTypes::AlarmOrigin indicatedalarmorigin, bool incontrol);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)3; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    static constexpr uint32_t MaxEncodedSize = 8;
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const OperatorPositionStatus& other) const;

    bool operator!=(const OperatorPositionStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Attempt to reset the sub-system related to an alarm.
//  Not supported on all systems, and may not be supported for all alarm codes.: 0xff65
//////////////////////////////////////////////////////////////////////////////
struct SubSystemReset : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNSubSystemReset;

    /// Fields:
    HamJet::Types::XCTypes::Address Target = HamJet::Types::Default<HamJet::Types::XCTypes::Address>();
    HamJet::Types::XCTypes::AlarmCode Code = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmCode>();
    HamJet::Types::XCTypes::AlarmSubcode Subcode = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmSubcode>();
    HamJet::Types::XCTypes::AlarmOrigin Origin = HamJet::Types::Default<HamJet::Types::XCTypes::AlarmOrigin>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    SubSystemReset() = default;

    /// Create a new parameter group filled with the given values
    SubSystemReset(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const SubSystemReset& other) const;

    bool operator!=(const SubSystemReset& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the fault status and coolant temperature values of a stack of battery modules.: 0xff66
//////////////////////////////////////////////////////////////////////////////
struct BatteryStackStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryStackStatus;

    /// Fields:
    HamJet::Types::XCTypes::BatteryStack Stack = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryStack>();
    HamJet::Types::XCTypes::MonitoredTemperature InletCoolantTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::MonitoredTemperature OutletCoolantTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperature>();
    HamJet::Types::XCTypes::PercentageShort MinimumRequiredCoolantFlow = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
    bool HasFault = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryStackStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryStackStatus(HamJet::Types::XCTypes::BatteryStack stack, HamJet::Types::XCTypes::MonitoredTemperature inletcoolanttemperature, HamJet::Types::XCTypes::MonitoredTemperature outletcoolanttemperature, HamJet::Types::XCTypes::PercentageShort minimumrequiredcoolantflow, bool hasfault);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryStackStatus& other) const;

    bool operator!=(const BatteryStackStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Reports the Battery String's Cell Temperature status.: 0xff67
//////////////////////////////////////////////////////////////////////////////
struct BatteryCellTemperatures : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryCellTemperatures;

    /// Fields:
    HamJet::Types::XCTypes::BatteryString BatteryString = HamJet::Types::Default<HamJet::Types::XCTypes::BatteryString>();
    HamJet::Types::XCTypes::MonitoredTemperatureFine MinimumCellTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperatureFine>();
    HamJet::Types::XCTypes::MonitoredTemperatureFine AverageCellTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperatureFine>();
    HamJet::Types::XCTypes::MonitoredTemperatureFine MaximumCellTemperature = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredTemperatureFine>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryCellTemperatures() = default;

    /// Create a new parameter group filled with the given values
    BatteryCellTemperatures(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::MonitoredTemperatureFine minimumcelltemperature, HamJet::Types::XCTypes::MonitoredTemperatureFine averagecelltemperature, HamJet::Types::XCTypes::MonitoredTemperatureFine maximumcelltemperature);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const BatteryCellTemperatures& other) const;

    bool operator!=(const BatteryCellTemperatures& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  An Error Page contains up to two (Error Code, Error Subcode) pairs. Each error is uniquely identified
//  by the combination of Error Code, Error Subcode, and sending address. The sending address identifies
//  the origin. Multiple Error Pages are sent to comprise an error list of active errors. Each unique error
//  only occurs once in the error list.
//  The encoding of the Error Code and Error Subcode depends on the sending address.
//  The encoding is implementation specific, and not documented here.: 0xff6e
//////////////////////////////////////////////////////////////////////////////
struct ErrorPage : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNErrorPage;

    /// Fields:
    HamJet::Types::XCTypes::ErrorCode ErrorCodes[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::ErrorCode>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::ErrorCode>() };
    HamJet::Types::XCTypes::ErrorSubcode ErrorSubcodes[2] = { HamJet::Types::Default<HamJet::Types::XCTypes::ErrorSubcode>(),
        HamJet::Types::Default<HamJet::Types::XCTypes::ErrorSubcode>() };

    static const uint32_t ErrorCodesCapacity = 2;
    static const uint32_t ErrorSubcodesCapacity = 2;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ErrorPage() = default;

    /// Create a new parameter group filled with the given values
    ErrorPage(const HamJet::Types::XCTypes::ErrorCode* errorcodes, uint32_t numErrorCodes, const HamJet::Types::XCTypes::ErrorSubcode* errorsubcodes, uint32_t numErrorSubcodes);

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
    static_assert(MaxEncodedSize == 8, "Parameter Group MUST be 8 bytes (or a Fast-Packet or Multi-Frame) -> Fill to make 64 bits");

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

    bool operator==(const ErrorPage& other) const;

    bool operator!=(const ErrorPage& other) const { return !(*this == other); }

};


bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const XCProtocol::SystemStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.InControl ) )
        {
            return false;
        }
        // Locked is a built-in type and therefore always valid
        // InBackup is a built-in type and therefore always valid
        // InSetup is a built-in type and therefore always valid
        // AlarmPresent is a built-in type and therefore always valid
        // WarningPresent is a built-in type and therefore always valid
        // CautionPresent is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::ExternalControlInterface& value )
    {
        // InControl is a built-in type and therefore always valid
        // Locked is a built-in type and therefore always valid
        // OnAutopilot is a built-in type and therefore always valid
        // TransferOK is a built-in type and therefore always valid
        // OnAdvancedControl is a built-in type and therefore always valid
        // OnTest is a built-in type and therefore always valid
        // OnForcedLocal is a built-in type and therefore always valid
        // DemandTimeout is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.TransferDetail ) )
        {
            return false;
        }
        // OnDPI is a built-in type and therefore always valid
        // OnOverride is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::AutopilotStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Order ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Engaged ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::WaterjetSteeringStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Position ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::WaterjetReverseStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Position ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LinearPosition ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ThrustBearing& value )
    {
        if ( !HamJet::Types::IsValid( value.OilLevel ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilLevelOK ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilTemperatureOK ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FlowOK ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HydraulicPowerUnit& value )
    {
        if ( !HamJet::Types::IsValid( value.OilLevel ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilLevelOK ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilTemperatureOK ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OilPressureOK ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PowerPresent ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::WaterjetControllerStatus& value )
    {
        // InBackup is a built-in type and therefore always valid
        // JetAvailable is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.UnderLocalControl ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WaterjetHasFault ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::TransmissionStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Gear ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShiftInhibit ) )
        {
            return false;
        }
        // ShiftOK is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.ShiftDetail ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ShaftStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Speed ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Direction ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShaftBrakeState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PowerLimitIsActive ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::EngineStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Speed ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Running ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Warmup ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.UnderLocalControl ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::EngineControllerStatus& value )
    {
        // InShutdown is a built-in type and therefore always valid
        // InBackup is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.StartAllowed ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::SupplyStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Voltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Source ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VoltageOK ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::Alarm& value )
    {
        if ( !HamJet::Types::IsValid( value.Code ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Subcode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Origin ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Severity ) )
        {
            return false;
        }
        // Acknowledged is a built-in type and therefore always valid
        // Cleared is a built-in type and therefore always valid
        // Silenced is a built-in type and therefore always valid
        // Retriggered is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::AlarmText& value )
    {
        if ( !HamJet::Types::IsValid( value.Code ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Subcode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Origin ) )
        {
            return false;
        }
        // Text is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::WaterjetSteeringDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Target ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::WaterjetReverseDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Target ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::EngineDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Target ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::IdleRPMDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Idle ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::VesselThrustDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Surge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Sway ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Yaw ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::TransmissionDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Target ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::TransferDemand& value )
    {
        // TakeControl is a built-in type and therefore always valid
        // LockControl is a built-in type and therefore always valid
        // AutopilotAllowed is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::AlarmAcknowledge& value )
    {
        if ( !HamJet::Types::IsValid( value.Target ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Code ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Subcode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Origin ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ControlSetFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlStation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OperatorPosition ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ControlSet ) )
        {
            return false;
        }
        // InControl is a built-in type and therefore always valid
        // Locked is a built-in type and therefore always valid
        // ThreeAxis is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Position0 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position1 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position3 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Position4 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::AdvancedControlStatus& value )
    {
        // AdvancedControlOK is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.AdvancedControlMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SensorStatus ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ControlStatus ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AdvancedControlDetail ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::AdvancedControlErrors& value )
    {
        if ( !HamJet::Types::IsValid( value.ErrorSurge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ErrorSway ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ErrorYaw ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::AdvancedControlGPSDynamics& value )
    {
        if ( !HamJet::Types::IsValid( value.GPSVelocityNorth ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSVelocityEast ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSHeading ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSRateOfTurn ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::AdvancedControlGPSPositionAndAccuracy& value )
    {
        if ( !HamJet::Types::IsValid( value.GPSLatitudeDegrees ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSLatitudeFraction ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSLongitudeDegrees ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSLongitudeFraction ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSNumberOfSatellites ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPSHDOP ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::AdvancedControlDemand& value )
    {
        // EnableStationKeeping is a built-in type and therefore always valid
        // EnableVirtualAnchor is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::VesselHeadingAndVelocityStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Heading ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Velocity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.RateOfTurn ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::VesselHeadingAndVelocityDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Heading ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Velocity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumRateOfTurn ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumSurgeAcceleration ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::VesselHeadingAndSurgeThrustDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Heading ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SurgeThrust ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumRateOfTurn ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::VesselYawThrustAndVelocityDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.YawThrust ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Velocity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumSurgeAcceleration ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricMachineDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OperatingMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricMachineFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OperatingMode ) )
        {
            return false;
        }
        // GearboxInterlock is a built-in type and therefore always valid
        // ElectricModeAvailable is a built-in type and therefore always valid
        // GenerationModeAvailable is a built-in type and therefore always valid
        // RPMControlIsOK is a built-in type and therefore always valid
        // PowerIsOK is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Torque ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricalSystemFaults& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        // Faults is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricPropulsionFaults& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        // Faults is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::EnergyStorageSystemStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StateOfCharge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DischargePower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricMachineDemandFlagBased& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        // PTIModeRequest is a built-in type and therefore always valid
        // PTOModeRequest is a built-in type and therefore always valid
        // PTIModeStop is a built-in type and therefore always valid
        // PTOModeStop is a built-in type and therefore always valid
        // ResetFaultsSequence is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricMachineFeedbackFlagBased& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        // PTIModeActive is a built-in type and therefore always valid
        // PTOModeActive is a built-in type and therefore always valid
        // PTIModeAvailable is a built-in type and therefore always valid
        // PTOModeAvailable is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::DCLinkStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Voltage ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.InsulationFault ) )
        {
            return false;
        }
        // BusFault is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::GensetStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Genset ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.LoadPercentage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Torque ) )
        {
            return false;
        }
        // WarmUpInProgress is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::GensetEngineStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Genset ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineStatus ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::GensetElectricMachineStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Genset ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.UWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DBearingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NBearingTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatterySystemStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.StateOfCharge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ChargeLevel ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PackVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Current ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AvailableEnergy ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatterySystemPowerStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PowerPercentage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AvailableDischargePower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AvailableChargePower ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatterySystemEnvironmentStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.AmbientTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AmbientHumidity ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryStringGroupStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryStringGroup ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BatteryBusVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Current ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryStringGroupFilterStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryStringGroup ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.UWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WWindingTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryStringStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryString ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DisconnectorState ) )
        {
            return false;
        }
        // StringHasFault is a built-in type and therefore always valid
        // DisconnectorHasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.StateOfCharge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ChargeLevel ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AbsoluteStateOfCharge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StateOfHealth ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryStringElectricalStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryString ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Voltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Current ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryCellVoltages& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryString ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MinimumCellVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AverageCellVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumCellVoltage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryCellStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryString ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CellBalanceMinimum ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CellBalanceMaximum ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CellBalanceAverage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CellBalancingIsActive ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HouseLoadStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.HouseLoad ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.DCLinkVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BreakerState ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HouseLoadFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.HouseLoad ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ACVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Current ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Frequency ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HouseLoadTransformerStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.HouseLoad ) )
        {
            return false;
        }
        // FilterHasFault is a built-in type and therefore always valid
        // TransformerHasFault is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.UWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FilterTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ShoreChargingSystemStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TargetStateOfCharge ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ChargeTimeRemaining ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // ChargePermissionIsGranted is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::ShoreChargingInletStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Inlet ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PlugState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ChargeState ) )
        {
            return false;
        }
        // Faults is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.HighSideDisconnectorState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LowSideDisconnectorState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HighSideFuseState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LowSideFuseState ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ShoreChargingInletElectricalStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Inlet ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Voltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Current ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Power ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ShoreChargingInletTemperatureStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Inlet ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HighSideInletTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LowSideInletTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricConverterStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Function ) )
        {
            return false;
        }
        // FunctionInstance is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Converter ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        // InLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.DisconnectorState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FuseState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.JunctionTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BaseplateTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HighVoltagePowerSystemStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.StartStopStatus ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PowerMode ) )
        {
            return false;
        }
        // ResetIsRequired is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::HybridPowertrainDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.PropulsionLineRPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HybridPowertrainStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.ElectricPropulsionStatus ) )
        {
            return false;
        }
        // ElectricPropulsionHasFault is a built-in type and therefore always valid
        // ElectricPropulsionInLocal is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.PropulsionLineRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PowerMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShaftEngagement ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ZeroThrustElectricStopStatus ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ZeroThrustElectricStopTimeout ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngineStopTimeout ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HybridPowertrainModeLimits& value )
    {
        if ( !HamJet::Types::IsValid( value.MaximumElectricRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumDieselRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumGenerationRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumBoostRPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::HybridPowertrainLimits& value )
    {
        if ( !HamJet::Types::IsValid( value.IdleRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumGenerationPowerPoint ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricMachineStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Status ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.LoadPercentage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricMachineTemperatures& value )
    {
        if ( !HamJet::Types::IsValid( value.UWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WWindingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DBearingTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NBearingTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricRangeFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.DistanceRemaining ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TimeRemaining ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TimeToFullCharge ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricAndHybridVesselStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.VesselPowerMode ) )
        {
            return false;
        }
        // HybridAutomaticIsAvailable is a built-in type and therefore always valid
        // HybridElectricIsAvailable is a built-in type and therefore always valid
        // HybridBoostIsAvailable is a built-in type and therefore always valid
        // HybridDieselIsAvailable is a built-in type and therefore always valid
        // HybridGenerationIsAvailable is a built-in type and therefore always valid
        // ShoreChargingStartIsAvailable is a built-in type and therefore always valid
        // ShoreChargingStopIsAvailable is a built-in type and therefore always valid
        // ElectricalSystemStopIsAvailable is a built-in type and therefore always valid
        // ElectricalSystemSwitchboardStartIsAvailable is a built-in type and therefore always valid
        // ElectricalSystemGensetStartIsAvailable is a built-in type and therefore always valid
        // BeginGensetWarmUpIsAvailable is a built-in type and therefore always valid
        // CancelGensetWarmUpIsAvailable is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::ElectricAndHybridButtonInput& value )
    {
        if ( !HamJet::Types::IsValid( value.HybridAutomatic ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HybridElectric ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HybridDiesel ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HybridGeneration ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HybridBoost ) )
        {
            return false;
        }
        for ( const auto& item : value.ClearElectricalSystemFaults )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        if ( !HamJet::Types::IsValid( value.ShoreChargingStart ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShoreChargingStop ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HybridGensetNominal ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.HybridGensetMaximum ) )
        {
            return false;
        }
        for ( const auto& item : value.ElectricalSystemStop )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        for ( const auto& item : value.ElectricalSystemSwitchboardStart )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        for ( const auto& item : value.ElectricalSystemGensetStart )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        for ( const auto& item : value.BeginGensetWarmUp )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        for ( const auto& item : value.CancelGensetWarmUp )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::OperatorPositionButtonInput& value )
    {
        if ( !HamJet::Types::IsValid( value.AlarmAckOrSilence ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::OperatorPositionStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.ControlStation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OperatorPosition ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IndicatedAlarmCode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IndicatedAlarmSource ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IndicatedAlarmSubcode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IndicatedAlarmOrigin ) )
        {
            return false;
        }
        // InControl is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::SubSystemReset& value )
    {
        if ( !HamJet::Types::IsValid( value.Target ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Code ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Subcode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Origin ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryStackStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Stack ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.InletCoolantTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OutletCoolantTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MinimumRequiredCoolantFlow ) )
        {
            return false;
        }
        // HasFault is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const XCProtocol::BatteryCellTemperatures& value )
    {
        if ( !HamJet::Types::IsValid( value.BatteryString ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MinimumCellTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AverageCellTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumCellTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const XCProtocol::ErrorPage& value )
    {
        for ( const auto& item : value.ErrorCodes )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        for ( const auto& item : value.ErrorSubcodes )
        {
            if ( !HamJet::Types::IsValid( item ) )
            {
                return false;
            }
        }
        return true;
    }

}

