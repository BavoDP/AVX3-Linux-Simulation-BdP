/// Parameter Group struct declaration for PLE Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o Interface/PLEProtocol/Protocol.h -d ../../Platform/PLETypes/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "PLEProtocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "PLETypes/Types.h"
#include "HJTypes/Types.h"

#include "PLEProtocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::PLEProtocol
{
static constexpr const char* Version = "0.0";


//////////////////////////////////////////////////////////////////////////////
//  Periodic "I'm alive" message sent by every node. Ported directly from bA2: 0xff81
//////////////////////////////////////////////////////////////////////////////
struct Heartbeat : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHeartbeat;

    /// Fields:
    HamJet::Types::PLETypes::UnitType Unit = HamJet::Types::Default<HamJet::Types::PLETypes::UnitType>();
    HamJet::Types::PLETypes::NodeType Node = HamJet::Types::Default<HamJet::Types::PLETypes::NodeType>();
    HamJet::Types::PLETypes::UnitNodeNumber UnitNodeNumber = HamJet::Types::Default<HamJet::Types::PLETypes::UnitNodeNumber>();
    HamJet::Types::HJTypes::GUID28 UnitGUID = HamJet::Types::Default<HamJet::Types::HJTypes::GUID28>();
    HamJet::Types::PLETypes::Mode Mode = HamJet::Types::Default<HamJet::Types::PLETypes::Mode>();
    HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    Heartbeat() = default;

    /// Create a new parameter group filled with the given values
    Heartbeat(HamJet::Types::PLETypes::UnitType unit, HamJet::Types::PLETypes::NodeType node, HamJet::Types::PLETypes::UnitNodeNumber unitnodenumber, HamJet::Types::HJTypes::GUID28 unitguid, HamJet::Types::PLETypes::Mode mode, HamJet::Types::HJTypes::PropulsionLineLocation location);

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

    bool operator==(const Heartbeat& other) const;

    bool operator!=(const Heartbeat& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff82
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineFeedback;

    /// Fields:
    HamJet::Types::PLETypes::ElectricMachineControlMode Mode = HamJet::Types::Default<HamJet::Types::PLETypes::ElectricMachineControlMode>();
    HamJet::Types::PLETypes::RPMBipolar ElectricMachineRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPMBipolar>();
    HamJet::Types::PLETypes::PowerBipolarVeryHigh ImpellerLoad = HamJet::Types::Default<HamJet::Types::PLETypes::PowerBipolarVeryHigh>();
    HamJet::Types::PLETypes::PowerBipolarVeryHigh ElectricMachineIdealPower = HamJet::Types::Default<HamJet::Types::PLETypes::PowerBipolarVeryHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineFeedback() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineFeedback(HamJet::Types::PLETypes::ElectricMachineControlMode mode, HamJet::Types::PLETypes::RPMBipolar electricmachinerpm, HamJet::Types::PLETypes::PowerBipolarVeryHigh impellerload, HamJet::Types::PLETypes::PowerBipolarVeryHigh electricmachineidealpower);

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

    bool operator==(const ElectricMachineFeedback& other) const;

    bool operator!=(const ElectricMachineFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff83
//////////////////////////////////////////////////////////////////////////////
struct ElectricMachineDemand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricMachineDemand;

    /// Fields:
    HamJet::Types::PLETypes::ElectricMachineControlMode Mode = HamJet::Types::Default<HamJet::Types::PLETypes::ElectricMachineControlMode>();
    HamJet::Types::PLETypes::RPMBipolar RPMDemand = HamJet::Types::Default<HamJet::Types::PLETypes::RPMBipolar>();
    HamJet::Types::PLETypes::TorqueBipolar TorqueDemand = HamJet::Types::Default<HamJet::Types::PLETypes::TorqueBipolar>();
    HamJet::Types::PLETypes::PowerBipolarVeryHigh PowerDemand = HamJet::Types::Default<HamJet::Types::PLETypes::PowerBipolarVeryHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricMachineDemand() = default;

    /// Create a new parameter group filled with the given values
    ElectricMachineDemand(HamJet::Types::PLETypes::ElectricMachineControlMode mode, HamJet::Types::PLETypes::RPMBipolar rpmdemand, HamJet::Types::PLETypes::TorqueBipolar torquedemand, HamJet::Types::PLETypes::PowerBipolarVeryHigh powerdemand);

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

    bool operator==(const ElectricMachineDemand& other) const;

    bool operator!=(const ElectricMachineDemand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff84
//////////////////////////////////////////////////////////////////////////////
struct EngineFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineFeedback;

    /// Fields:
    HamJet::Types::PLETypes::RPM Droop = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    HamJet::Types::PLETypes::PowerBipolarVeryHigh LoadPower = HamJet::Types::Default<HamJet::Types::PLETypes::PowerBipolarVeryHigh>();
    HamJet::Types::HJTypes::SignalBipolar LoadPercent = HamJet::Types::Default<HamJet::Types::HJTypes::SignalBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineFeedback() = default;

    /// Create a new parameter group filled with the given values
    EngineFeedback(HamJet::Types::PLETypes::RPM droop, HamJet::Types::PLETypes::PowerBipolarVeryHigh loadpower, HamJet::Types::HJTypes::SignalBipolar loadpercent);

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

    static constexpr uint32_t MaxEncodedSize = 6;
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

    bool operator==(const EngineFeedback& other) const;

    bool operator!=(const EngineFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  NOTE - The Battery is Emulated (or simulated) outside of the PLE (as of right now),
//  but the PLE does need to know so it can simulate the Electric Machine Feedback.: 0xff85
//////////////////////////////////////////////////////////////////////////////
struct BatteryStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBatteryStatus;

    /// Fields:
    HamJet::Types::PLETypes::PowerBipolarVeryHigh AvailableDischargePower = HamJet::Types::Default<HamJet::Types::PLETypes::PowerBipolarVeryHigh>();
    HamJet::Types::PLETypes::PowerBipolarVeryHigh AvailableChargePower = HamJet::Types::Default<HamJet::Types::PLETypes::PowerBipolarVeryHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BatteryStatus() = default;

    /// Create a new parameter group filled with the given values
    BatteryStatus(HamJet::Types::PLETypes::PowerBipolarVeryHigh availabledischargepower, HamJet::Types::PLETypes::PowerBipolarVeryHigh availablechargepower);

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

    static constexpr uint32_t MaxEncodedSize = 4;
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

    bool operator==(const BatteryStatus& other) const;

    bool operator!=(const BatteryStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff86
//////////////////////////////////////////////////////////////////////////////
struct JetFeedback : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetFeedback;

    /// Fields:
    HamJet::Types::PLETypes::RPMBipolar JetShaftRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPMBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetFeedback() = default;

    /// Create a new parameter group filled with the given values
    JetFeedback(HamJet::Types::PLETypes::RPMBipolar jetshaftrpm);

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

    static constexpr uint32_t MaxEncodedSize = 2;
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

    bool operator==(const JetFeedback& other) const;

    bool operator!=(const JetFeedback& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff87
//////////////////////////////////////////////////////////////////////////////
struct JetSimAxisStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimAxisStatus;

    /// Fields:
    HamJet::Types::PLETypes::AxisID Instance = HamJet::Types::Default<HamJet::Types::PLETypes::AxisID>();
    HamJet::Types::PLETypes::VoltageLow FeedbackA = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLow>();
    HamJet::Types::PLETypes::VoltageLow FeedbackB = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLow>();
    HamJet::Types::PLETypes::CurrentBipolarShort ValveACurrent = HamJet::Types::Default<HamJet::Types::PLETypes::CurrentBipolarShort>();
    HamJet::Types::PLETypes::CurrentBipolarShort ValveBCurrent = HamJet::Types::Default<HamJet::Types::PLETypes::CurrentBipolarShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimAxisStatus() = default;

    /// Create a new parameter group filled with the given values
    JetSimAxisStatus(HamJet::Types::PLETypes::AxisID instance, HamJet::Types::PLETypes::VoltageLow feedbacka, HamJet::Types::PLETypes::VoltageLow feedbackb, HamJet::Types::PLETypes::CurrentBipolarShort valveacurrent, HamJet::Types::PLETypes::CurrentBipolarShort valvebcurrent);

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

    bool operator==(const JetSimAxisStatus& other) const;

    bool operator!=(const JetSimAxisStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff88
//////////////////////////////////////////////////////////////////////////////
struct JetSimTransmissionStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimTransmissionStatus;

    /// Fields:
    HamJet::Types::PLETypes::CurrentBipolarShort ReverseCurrent = HamJet::Types::Default<HamJet::Types::PLETypes::CurrentBipolarShort>();
    HamJet::Types::PLETypes::CurrentBipolarShort NeutralCurrent = HamJet::Types::Default<HamJet::Types::PLETypes::CurrentBipolarShort>();
    HamJet::Types::PLETypes::CurrentBipolarShort DriveCurrent = HamJet::Types::Default<HamJet::Types::PLETypes::CurrentBipolarShort>();
    HamJet::Types::PLETypes::RPM RPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    bool ReverseFeedback = HamJet::Types::Default<bool>();
    bool NeutralFeedback = HamJet::Types::Default<bool>();
    bool DriveFeedback = HamJet::Types::Default<bool>();

    //Extension fields: 2024-ShaftBrake
    bool ShaftBrakeEngaged = false;
    bool ShaftBrakeFailed = false;
    bool ShaftBrakeInhibibited = false;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimTransmissionStatus() = default;

    /// Create a new parameter group filled with the given values
    JetSimTransmissionStatus(HamJet::Types::PLETypes::CurrentBipolarShort reversecurrent, HamJet::Types::PLETypes::CurrentBipolarShort neutralcurrent, HamJet::Types::PLETypes::CurrentBipolarShort drivecurrent, HamJet::Types::PLETypes::RPM rpm, bool reversefeedback, bool neutralfeedback, bool drivefeedback, bool shaftbrakeengaged, bool shaftbrakefailed, bool shaftbrakeinhibibited);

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

    static constexpr uint32_t MaxEncodedSize = 6;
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

    bool operator==(const JetSimTransmissionStatus& other) const;

    bool operator!=(const JetSimTransmissionStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff89
//////////////////////////////////////////////////////////////////////////////
struct JetSimEngineStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimEngineStatus;

    /// Fields:
    HamJet::Types::PLETypes::RPM RPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    bool IgnitionPower = HamJet::Types::Default<bool>();
    bool IgnitionStarter = HamJet::Types::Default<bool>();
    bool ECUEnabled = HamJet::Types::Default<bool>();
    HamJet::Types::PLETypes::ThrottleDemandType SelectedThrottle = HamJet::Types::Default<HamJet::Types::PLETypes::ThrottleDemandType>();
    HamJet::Types::HJTypes::PercentageShortBipolar ThrottleLocal = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageShortBipolar>();
    HamJet::Types::PLETypes::VoltageShort InputInc = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageShort>();
    HamJet::Types::PLETypes::VoltageShort InputDec = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimEngineStatus() = default;

    /// Create a new parameter group filled with the given values
    JetSimEngineStatus(HamJet::Types::PLETypes::RPM rpm, bool ignitionpower, bool ignitionstarter, bool ecuenabled, HamJet::Types::PLETypes::ThrottleDemandType selectedthrottle, HamJet::Types::HJTypes::PercentageShortBipolar throttlelocal, HamJet::Types::PLETypes::VoltageShort inputinc, HamJet::Types::PLETypes::VoltageShort inputdec);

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

    static constexpr uint32_t MaxEncodedSize = 6;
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

    bool operator==(const JetSimEngineStatus& other) const;

    bool operator!=(const JetSimEngineStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff8a
//////////////////////////////////////////////////////////////////////////////
struct JetSimEngineInputsStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimEngineInputsStatus;

    /// Fields:
    HamJet::Types::HJTypes::Current InputmA = HamJet::Types::Default<HamJet::Types::HJTypes::Current>();
    HamJet::Types::HJTypes::Voltage InputVolts = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();
    HamJet::Types::HJTypes::Frequency InputFreq = HamJet::Types::Default<HamJet::Types::HJTypes::Frequency>();
    HamJet::Types::HJTypes::PercentageShort InputPWM = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageShort>();

    //Extension fields: 2026-PLEv2
    HamJet::Types::HJTypes::PercentageShort Demand = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimEngineInputsStatus() = default;

    /// Create a new parameter group filled with the given values
    JetSimEngineInputsStatus(HamJet::Types::HJTypes::Current inputma, HamJet::Types::HJTypes::Voltage inputvolts, HamJet::Types::HJTypes::Frequency inputfreq, HamJet::Types::HJTypes::PercentageShort inputpwm, HamJet::Types::HJTypes::PercentageShort demand);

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

    bool operator==(const JetSimEngineInputsStatus& other) const;

    bool operator!=(const JetSimEngineInputsStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff8b
//////////////////////////////////////////////////////////////////////////////
struct JetSimBearingStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimBearingStatus;

    /// Fields:
    HamJet::Types::PLETypes::Volume Level = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::VoltageLowShort LevelVoltage = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLowShort>();
    HamJet::Types::HJTypes::PressureShort Pressure = HamJet::Types::Default<HamJet::Types::HJTypes::PressureShort>();
    HamJet::Types::PLETypes::VoltageLowShort PressureVoltage = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLowShort>();
    HamJet::Types::HJTypes::TemperatureBipolarShortish Temperature = HamJet::Types::Default<HamJet::Types::HJTypes::TemperatureBipolarShortish>();
    HamJet::Types::PLETypes::VoltageLowShort TemperatureVoltage = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLowShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimBearingStatus() = default;

    /// Create a new parameter group filled with the given values
    JetSimBearingStatus(HamJet::Types::PLETypes::Volume level, HamJet::Types::PLETypes::VoltageLowShort levelvoltage, HamJet::Types::HJTypes::PressureShort pressure, HamJet::Types::PLETypes::VoltageLowShort pressurevoltage, HamJet::Types::HJTypes::TemperatureBipolarShortish temperature, HamJet::Types::PLETypes::VoltageLowShort temperaturevoltage);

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

    bool operator==(const JetSimBearingStatus& other) const;

    bool operator!=(const JetSimBearingStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xff8c
//////////////////////////////////////////////////////////////////////////////
struct JetSimJHPUStatus : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimJHPUStatus;

    /// Fields:
    HamJet::Types::PLETypes::Volume Level = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::VoltageLowShort LevelVoltage = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLowShort>();
    HamJet::Types::HJTypes::PressureShort Pressure = HamJet::Types::Default<HamJet::Types::HJTypes::PressureShort>();
    HamJet::Types::PLETypes::Current4to20mAShort PressureCurrent = HamJet::Types::Default<HamJet::Types::PLETypes::Current4to20mAShort>();
    HamJet::Types::HJTypes::TemperatureBipolarShortish Temperature = HamJet::Types::Default<HamJet::Types::HJTypes::TemperatureBipolarShortish>();
    HamJet::Types::PLETypes::VoltageLowShort TemperatureVoltage = HamJet::Types::Default<HamJet::Types::PLETypes::VoltageLowShort>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimJHPUStatus() = default;

    /// Create a new parameter group filled with the given values
    JetSimJHPUStatus(HamJet::Types::PLETypes::Volume level, HamJet::Types::PLETypes::VoltageLowShort levelvoltage, HamJet::Types::HJTypes::PressureShort pressure, HamJet::Types::PLETypes::Current4to20mAShort pressurecurrent, HamJet::Types::HJTypes::TemperatureBipolarShortish temperature, HamJet::Types::PLETypes::VoltageLowShort temperaturevoltage);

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

    bool operator==(const JetSimJHPUStatus& other) const;

    bool operator!=(const JetSimJHPUStatus& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xffb0
//////////////////////////////////////////////////////////////////////////////
struct IdentifyUnit : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNIdentifyUnit;

    /// Fields:
    uint8_t TargetLocation = HamJet::Types::Default<uint8_t>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    IdentifyUnit() = default;

    /// Create a new parameter group filled with the given values
    IdentifyUnit(uint8_t targetlocation);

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

    bool operator==(const IdentifyUnit& other) const;

    bool operator!=(const IdentifyUnit& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff68
//////////////////////////////////////////////////////////////////////////////
struct ECUSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNECUSettings;

    /// Fields:
    bool IsEnabled = HamJet::Types::Default<bool>();
    bool RPMInterlockOnly = HamJet::Types::Default<bool>();
    HamJet::Types::PLETypes::RPM MaxShiftRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ECUSettings() = default;

    /// Create a new parameter group filled with the given values
    ECUSettings(bool isenabled, bool rpminterlockonly, HamJet::Types::PLETypes::RPM maxshiftrpm);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 3;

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

    bool operator==(const ECUSettings& other) const;

    bool operator!=(const ECUSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for ECUSettings Complex Requests and/or Commands
///
class ECUSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = ECUSettings;

    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 1> IsEnabled;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 2> RPMInterlockOnly;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 4> MaxShiftRPM;

    /// Construct a new ECUSettingsParameterPairs with no values set
    ECUSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( ECUSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 3; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( IsEnabled )>() +
                                               HamJet::Types::Width<decltype( RPMInterlockOnly )>() +
                                               HamJet::Types::Width<decltype( MaxShiftRPM )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff69
//////////////////////////////////////////////////////////////////////////////
struct EngineModel : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineModel;

    /// Fields:
    bool AlwaysOn = HamJet::Types::Default<bool>();
    HamJet::Types::PLETypes::ThrottleDemandType DemandType = HamJet::Types::Default<HamJet::Types::PLETypes::ThrottleDemandType>();
    HamJet::Types::HJTypes::PercentageShortBipolar Deadband = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageShortBipolar>();
    HamJet::Types::HJTypes::PercentageShortBipolar Saturation = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageShortBipolar>();
    HamJet::Types::PLETypes::RPM StallRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    HamJet::Types::PLETypes::RPM IdleRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    HamJet::Types::PLETypes::RPM FullRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    uint16_t Tau = HamJet::Types::Default<uint16_t>();
    HamJet::Types::PLETypes::RPMSlewRate SlewRateLimit = HamJet::Types::Default<HamJet::Types::PLETypes::RPMSlewRate>();
    HamJet::Types::PLETypes::PercentageFine LocalSetThrottle = HamJet::Types::Default<HamJet::Types::PLETypes::PercentageFine>();
    HamJet::Types::HJTypes::Voltage VoltageThrottleMin{ 500 };
    HamJet::Types::HJTypes::Voltage VoltageThrottleMax{ 4500 };

    //Extension fields: 2026-PLEv2
    HamJet::Types::HJTypes::PercentageUnipolar PWMThrottleMin{ HamJet::Types::HJTypes::PercentageUnipolar::Values::NotFitted };
    HamJet::Types::HJTypes::PercentageUnipolar PWMThrottleMax{ HamJet::Types::HJTypes::PercentageUnipolar::Values::NotFitted };
    HamJet::Types::HJTypes::Frequency FrequencyThrottleMin{ HamJet::Types::HJTypes::Frequency::Values::NotFitted };
    HamJet::Types::HJTypes::Frequency FrequencyThrottleMax{ HamJet::Types::HJTypes::Frequency::Values::NotFitted };


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineModel() = default;

    /// Create a new parameter group filled with the given values
    EngineModel(bool alwayson, HamJet::Types::PLETypes::ThrottleDemandType demandtype, HamJet::Types::HJTypes::PercentageShortBipolar deadband, HamJet::Types::HJTypes::PercentageShortBipolar saturation, HamJet::Types::PLETypes::RPM stallrpm, HamJet::Types::PLETypes::RPM idlerpm, HamJet::Types::PLETypes::RPM fullrpm, uint16_t tau, HamJet::Types::PLETypes::RPMSlewRate slewratelimit, HamJet::Types::PLETypes::PercentageFine localsetthrottle, HamJet::Types::HJTypes::Voltage voltagethrottlemin, HamJet::Types::HJTypes::Voltage voltagethrottlemax, HamJet::Types::HJTypes::PercentageUnipolar pwmthrottlemin, HamJet::Types::HJTypes::PercentageUnipolar pwmthrottlemax, HamJet::Types::HJTypes::Frequency frequencythrottlemin, HamJet::Types::HJTypes::Frequency frequencythrottlemax);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 27;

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

    bool operator==(const EngineModel& other) const;

    bool operator!=(const EngineModel& other) const { return !(*this == other); }

};

///
/// ParameterPairs for EngineModel Complex Requests and/or Commands
///
class EngineModelParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = EngineModel;

    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 1> AlwaysOn;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::ThrottleDemandType, 2> DemandType;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageShortBipolar, 4> Deadband;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageShortBipolar, 5> Saturation;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 6> StallRPM;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 7> IdleRPM;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 8> FullRPM;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<uint16_t, 16, 9> Tau;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPMSlewRate, 10> SlewRateLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::PercentageFine, 11> LocalSetThrottle;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 12> VoltageThrottleMin;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 13> VoltageThrottleMax;

    //Extension fields: 2026-PLEv2
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageUnipolar, 14> PWMThrottleMin;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageUnipolar, 16> PWMThrottleMax;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Frequency, 18> FrequencyThrottleMin;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Frequency, 19> FrequencyThrottleMax;

    /// Construct a new EngineModelParameterPairs with no values set
    EngineModelParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( EngineModel& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 16; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( AlwaysOn )>() +
                                               HamJet::Types::Width<decltype( DemandType )>() +
                                               HamJet::Types::Width<decltype( Deadband )>() +
                                               HamJet::Types::Width<decltype( Saturation )>() +
                                               HamJet::Types::Width<decltype( StallRPM )>() +
                                               HamJet::Types::Width<decltype( IdleRPM )>() +
                                               HamJet::Types::Width<decltype( FullRPM )>() +
                                               HamJet::Types::Width<decltype( Tau )>() +
                                               HamJet::Types::Width<decltype( SlewRateLimit )>() +
                                               HamJet::Types::Width<decltype( LocalSetThrottle )>() +
                                               HamJet::Types::Width<decltype( VoltageThrottleMin )>() +
                                               HamJet::Types::Width<decltype( VoltageThrottleMax )>() +
                                               HamJet::Types::Width<decltype( PWMThrottleMin )>() +
                                               HamJet::Types::Width<decltype( PWMThrottleMax )>() +
                                               HamJet::Types::Width<decltype( FrequencyThrottleMin )>() +
                                               HamJet::Types::Width<decltype( FrequencyThrottleMax )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff6a
//////////////////////////////////////////////////////////////////////////////
struct GearboxRatios : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGearboxRatios;

    /// Fields:
    HamJet::Types::PLETypes::GearRatio Drive = HamJet::Types::Default<HamJet::Types::PLETypes::GearRatio>();
    HamJet::Types::PLETypes::GearRatio Backflush = HamJet::Types::Default<HamJet::Types::PLETypes::GearRatio>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GearboxRatios() = default;

    /// Create a new parameter group filled with the given values
    GearboxRatios(HamJet::Types::PLETypes::GearRatio drive, HamJet::Types::PLETypes::GearRatio backflush);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 4;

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

    bool operator==(const GearboxRatios& other) const;

    bool operator!=(const GearboxRatios& other) const { return !(*this == other); }

};

///
/// ParameterPairs for GearboxRatios Complex Requests and/or Commands
///
class GearboxRatiosParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = GearboxRatios;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearRatio, 1> Drive;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearRatio, 2> Backflush;

    /// Construct a new GearboxRatiosParameterPairs with no values set
    GearboxRatiosParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( GearboxRatios& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 2; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Drive )>() +
                                               HamJet::Types::Width<decltype( Backflush )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff6b
//////////////////////////////////////////////////////////////////////////////
struct GearboxOverrides : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGearboxOverrides;

    /// Fields:
    bool RPMSelect = HamJet::Types::Default<bool>();
    bool LockGear = HamJet::Types::Default<bool>();
    HamJet::Types::PLETypes::RPM RPMValue = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    HamJet::Types::PLETypes::RPM WindmillRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    HamJet::Types::PLETypes::GearboxFeedbackOverride DriveFeedbackSelect = HamJet::Types::Default<HamJet::Types::PLETypes::GearboxFeedbackOverride>();
    HamJet::Types::PLETypes::GearboxFeedbackOverride NeutralFeedbackSelect = HamJet::Types::Default<HamJet::Types::PLETypes::GearboxFeedbackOverride>();
    HamJet::Types::PLETypes::GearboxFeedbackOverride BackflushFeedbackSelect = HamJet::Types::Default<HamJet::Types::PLETypes::GearboxFeedbackOverride>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GearboxOverrides() = default;

    /// Create a new parameter group filled with the given values
    GearboxOverrides(bool rpmselect, bool lockgear, HamJet::Types::PLETypes::RPM rpmvalue, HamJet::Types::PLETypes::RPM windmillrpm, HamJet::Types::PLETypes::GearboxFeedbackOverride drivefeedbackselect, HamJet::Types::PLETypes::GearboxFeedbackOverride neutralfeedbackselect, HamJet::Types::PLETypes::GearboxFeedbackOverride backflushfeedbackselect);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 7;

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

    bool operator==(const GearboxOverrides& other) const;

    bool operator!=(const GearboxOverrides& other) const { return !(*this == other); }

};

///
/// ParameterPairs for GearboxOverrides Complex Requests and/or Commands
///
class GearboxOverridesParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = GearboxOverrides;

    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 1> RPMSelect;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 2> LockGear;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 4> RPMValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 5> WindmillRPM;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearboxFeedbackOverride, 6> DriveFeedbackSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearboxFeedbackOverride, 7> NeutralFeedbackSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearboxFeedbackOverride, 8> BackflushFeedbackSelect;

    /// Construct a new GearboxOverridesParameterPairs with no values set
    GearboxOverridesParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( GearboxOverrides& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 7; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( RPMSelect )>() +
                                               HamJet::Types::Width<decltype( LockGear )>() +
                                               HamJet::Types::Width<decltype( RPMValue )>() +
                                               HamJet::Types::Width<decltype( WindmillRPM )>() +
                                               HamJet::Types::Width<decltype( DriveFeedbackSelect )>() +
                                               HamJet::Types::Width<decltype( NeutralFeedbackSelect )>() +
                                               HamJet::Types::Width<decltype( BackflushFeedbackSelect )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff6c
//////////////////////////////////////////////////////////////////////////////
struct GearboxDynamics : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGearboxDynamics;

    /// Fields:
    HamJet::Types::HJTypes::TimeInterval EngageTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
    HamJet::Types::HJTypes::TimeInterval DisengageTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
    HamJet::Types::HJTypes::TimeInterval FalloutTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
    HamJet::Types::PLETypes::RPM MinimumGearboxRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    bool FeedbackMakeBeforeBreak = HamJet::Types::Default<bool>();
    HamJet::Types::HJTypes::CurrentBipolar CurrentThreshold = HamJet::Types::Default<HamJet::Types::HJTypes::CurrentBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GearboxDynamics() = default;

    /// Create a new parameter group filled with the given values
    GearboxDynamics(HamJet::Types::HJTypes::TimeInterval engagetime, HamJet::Types::HJTypes::TimeInterval disengagetime, HamJet::Types::HJTypes::TimeInterval fallouttime, HamJet::Types::PLETypes::RPM minimumgearboxrpm, bool feedbackmakebeforebreak, HamJet::Types::HJTypes::CurrentBipolar currentthreshold);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 11;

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

    bool operator==(const GearboxDynamics& other) const;

    bool operator!=(const GearboxDynamics& other) const { return !(*this == other); }

};

///
/// ParameterPairs for GearboxDynamics Complex Requests and/or Commands
///
class GearboxDynamicsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = GearboxDynamics;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 1> EngageTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 2> DisengageTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 3> FalloutTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 4> MinimumGearboxRPM;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 5> FeedbackMakeBeforeBreak;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::CurrentBipolar, 6> CurrentThreshold;

    /// Construct a new GearboxDynamicsParameterPairs with no values set
    GearboxDynamicsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( GearboxDynamics& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 6; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( EngageTime )>() +
                                               HamJet::Types::Width<decltype( DisengageTime )>() +
                                               HamJet::Types::Width<decltype( FalloutTime )>() +
                                               HamJet::Types::Width<decltype( MinimumGearboxRPM )>() +
                                               HamJet::Types::Width<decltype( FeedbackMakeBeforeBreak )>() +
                                               HamJet::Types::Width<decltype( CurrentThreshold )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff6d
//////////////////////////////////////////////////////////////////////////////
struct AxisCylinderSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAxisCylinderSettings;

    /// Fields:
    HamJet::Types::PLETypes::AxisID Instance = HamJet::Types::Default<HamJet::Types::PLETypes::AxisID>();
    HamJet::Types::PLETypes::StrokeLength Stroke = HamJet::Types::Default<HamJet::Types::PLETypes::StrokeLength>();
    HamJet::Types::PLETypes::AreaSmall Area = HamJet::Types::Default<HamJet::Types::PLETypes::AreaSmall>();
    HamJet::Types::HJTypes::Voltage SpanVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();
    HamJet::Types::HJTypes::Voltage OffsetVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();
    HamJet::Types::HJTypes::VoltageBipolar DiffABVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::VoltageBipolar>();
    HamJet::Types::PLETypes::PositionFeedbackOverride PositionFeedbackOverride = HamJet::Types::Default<HamJet::Types::PLETypes::PositionFeedbackOverride>();
    bool InvertPositionFeedback = false;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AxisCylinderSettings() = default;

    /// Create a new parameter group filled with the given values
    AxisCylinderSettings(HamJet::Types::PLETypes::AxisID instance, HamJet::Types::PLETypes::StrokeLength stroke, HamJet::Types::PLETypes::AreaSmall area, HamJet::Types::HJTypes::Voltage spanvoltage, HamJet::Types::HJTypes::Voltage offsetvoltage, HamJet::Types::HJTypes::VoltageBipolar diffabvoltage, HamJet::Types::PLETypes::PositionFeedbackOverride positionfeedbackoverride, bool invertpositionfeedback);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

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

    bool operator==(const AxisCylinderSettings& other) const;

    bool operator!=(const AxisCylinderSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for AxisCylinderSettings Complex Requests and/or Commands
///
class AxisCylinderSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = AxisCylinderSettings;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AxisID, 1> Instance;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::StrokeLength, 2> Stroke;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AreaSmall, 3> Area;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 4> SpanVoltage;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 5> OffsetVoltage;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::VoltageBipolar, 6> DiffABVoltage;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::PositionFeedbackOverride, 7> PositionFeedbackOverride;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 8> InvertPositionFeedback;

    /// Construct a new AxisCylinderSettingsParameterPairs with no values set
    AxisCylinderSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( AxisCylinderSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 8; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Instance )>() +
                                               HamJet::Types::Width<decltype( Stroke )>() +
                                               HamJet::Types::Width<decltype( Area )>() +
                                               HamJet::Types::Width<decltype( SpanVoltage )>() +
                                               HamJet::Types::Width<decltype( OffsetVoltage )>() +
                                               HamJet::Types::Width<decltype( DiffABVoltage )>() +
                                               HamJet::Types::Width<decltype( PositionFeedbackOverride )>() +
                                               HamJet::Types::Width<decltype( InvertPositionFeedback )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff6e
//////////////////////////////////////////////////////////////////////////////
struct AxisValveSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAxisValveSettings;

    /// Fields:
    HamJet::Types::PLETypes::AxisID Instance = HamJet::Types::Default<HamJet::Types::PLETypes::AxisID>();
    HamJet::Types::HJTypes::CurrentBipolar Deadband = HamJet::Types::Default<HamJet::Types::HJTypes::CurrentBipolar>();
    HamJet::Types::HJTypes::CurrentBipolar SaturationBand = HamJet::Types::Default<HamJet::Types::HJTypes::CurrentBipolar>();
    HamJet::Types::PLETypes::FlowRate NominalMaxFlow = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();
    HamJet::Types::PLETypes::Pressure NominalPressure = HamJet::Types::Default<HamJet::Types::PLETypes::Pressure>();
    HamJet::Types::HJTypes::PercentageLowShort NonLinearity = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageLowShort>();
    bool SolenoidSwap = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AxisValveSettings() = default;

    /// Create a new parameter group filled with the given values
    AxisValveSettings(HamJet::Types::PLETypes::AxisID instance, HamJet::Types::HJTypes::CurrentBipolar deadband, HamJet::Types::HJTypes::CurrentBipolar saturationband, HamJet::Types::PLETypes::FlowRate nominalmaxflow, HamJet::Types::PLETypes::Pressure nominalpressure, HamJet::Types::HJTypes::PercentageLowShort nonlinearity, bool solenoidswap);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 11;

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

    bool operator==(const AxisValveSettings& other) const;

    bool operator!=(const AxisValveSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for AxisValveSettings Complex Requests and/or Commands
///
class AxisValveSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = AxisValveSettings;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AxisID, 1> Instance;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::CurrentBipolar, 2> Deadband;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::CurrentBipolar, 3> SaturationBand;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 4> NominalMaxFlow;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Pressure, 5> NominalPressure;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageLowShort, 6> NonLinearity;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 7> SolenoidSwap;

    /// Construct a new AxisValveSettingsParameterPairs with no values set
    AxisValveSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( AxisValveSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 7; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Instance )>() +
                                               HamJet::Types::Width<decltype( Deadband )>() +
                                               HamJet::Types::Width<decltype( SaturationBand )>() +
                                               HamJet::Types::Width<decltype( NominalMaxFlow )>() +
                                               HamJet::Types::Width<decltype( NominalPressure )>() +
                                               HamJet::Types::Width<decltype( NonLinearity )>() +
                                               HamJet::Types::Width<decltype( SolenoidSwap )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff6f
//////////////////////////////////////////////////////////////////////////////
struct AxisLoadingSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAxisLoadingSettings;

    /// Fields:
    HamJet::Types::PLETypes::AxisID Instance = HamJet::Types::Default<HamJet::Types::PLETypes::AxisID>();
    HamJet::Types::PLETypes::AxisLoadingType LoadingType = HamJet::Types::Default<HamJet::Types::PLETypes::AxisLoadingType>();
    HamJet::Types::PLETypes::DisplacementLow LoadingLeverArm = HamJet::Types::Default<HamJet::Types::PLETypes::DisplacementLow>();
    HamJet::Types::PLETypes::Pressure LoadingYOffset = HamJet::Types::Default<HamJet::Types::PLETypes::Pressure>();
    HamJet::Types::PLETypes::RatioShort CounterBalancePortRatio = HamJet::Types::Default<HamJet::Types::PLETypes::RatioShort>();
    HamJet::Types::PLETypes::Pressure CounterBalancePressure = HamJet::Types::Default<HamJet::Types::PLETypes::Pressure>();
    HamJet::Types::PLETypes::FlowRate FlowLimiter = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AxisLoadingSettings() = default;

    /// Create a new parameter group filled with the given values
    AxisLoadingSettings(HamJet::Types::PLETypes::AxisID instance, HamJet::Types::PLETypes::AxisLoadingType loadingtype, HamJet::Types::PLETypes::DisplacementLow loadingleverarm, HamJet::Types::PLETypes::Pressure loadingyoffset, HamJet::Types::PLETypes::RatioShort counterbalanceportratio, HamJet::Types::PLETypes::Pressure counterbalancepressure, HamJet::Types::PLETypes::FlowRate flowlimiter);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 11;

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

    bool operator==(const AxisLoadingSettings& other) const;

    bool operator!=(const AxisLoadingSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for AxisLoadingSettings Complex Requests and/or Commands
///
class AxisLoadingSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = AxisLoadingSettings;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AxisID, 1> Instance;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AxisLoadingType, 2> LoadingType;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::DisplacementLow, 3> LoadingLeverArm;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Pressure, 4> LoadingYOffset;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RatioShort, 5> CounterBalancePortRatio;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Pressure, 6> CounterBalancePressure;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 7> FlowLimiter;

    /// Construct a new AxisLoadingSettingsParameterPairs with no values set
    AxisLoadingSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( AxisLoadingSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 7; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Instance )>() +
                                               HamJet::Types::Width<decltype( LoadingType )>() +
                                               HamJet::Types::Width<decltype( LoadingLeverArm )>() +
                                               HamJet::Types::Width<decltype( LoadingYOffset )>() +
                                               HamJet::Types::Width<decltype( CounterBalancePortRatio )>() +
                                               HamJet::Types::Width<decltype( CounterBalancePressure )>() +
                                               HamJet::Types::Width<decltype( FlowLimiter )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff70
//////////////////////////////////////////////////////////////////////////////
struct JetSimJHPUSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimJHPUSettings;

    /// Fields:
    HamJet::Types::PLETypes::GearRatio ShaftRatio = HamJet::Types::Default<HamJet::Types::PLETypes::GearRatio>();
    HamJet::Types::PLETypes::Volume PumpCapacity = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::Pressure MaximumPressure = HamJet::Types::Default<HamJet::Types::PLETypes::Pressure>();
    HamJet::Types::PLETypes::FlowRate AuxPumpFlowRate = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();
    HamJet::Types::PLETypes::Volume ReservoirCapacity = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimJHPUSettings() = default;

    /// Create a new parameter group filled with the given values
    JetSimJHPUSettings(HamJet::Types::PLETypes::GearRatio shaftratio, HamJet::Types::PLETypes::Volume pumpcapacity, HamJet::Types::PLETypes::Pressure maximumpressure, HamJet::Types::PLETypes::FlowRate auxpumpflowrate, HamJet::Types::PLETypes::Volume reservoircapacity);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 10;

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

    bool operator==(const JetSimJHPUSettings& other) const;

    bool operator!=(const JetSimJHPUSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for JetSimJHPUSettings Complex Requests and/or Commands
///
class JetSimJHPUSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = JetSimJHPUSettings;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearRatio, 1> ShaftRatio;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 2> PumpCapacity;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Pressure, 3> MaximumPressure;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 4> AuxPumpFlowRate;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 5> ReservoirCapacity;

    /// Construct a new JetSimJHPUSettingsParameterPairs with no values set
    JetSimJHPUSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( JetSimJHPUSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 5; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( ShaftRatio )>() +
                                               HamJet::Types::Width<decltype( PumpCapacity )>() +
                                               HamJet::Types::Width<decltype( MaximumPressure )>() +
                                               HamJet::Types::Width<decltype( AuxPumpFlowRate )>() +
                                               HamJet::Types::Width<decltype( ReservoirCapacity )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff71
//////////////////////////////////////////////////////////////////////////////
struct JHPUOverrides : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJHPUOverrides;

    /// Fields:
    HamJet::Types::PLETypes::FluidLevelSelect LevelSelect = HamJet::Types::Default<HamJet::Types::PLETypes::FluidLevelSelect>();
    HamJet::Types::PLETypes::FlowRate LevelLeak = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();
    HamJet::Types::PLETypes::Volume LevelOscillationAmplitude = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::FlowRate LevelOscillationSlewRate = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();
    HamJet::Types::PLETypes::Volume LevelOverrideValue = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::HJTypes::Voltage LevelOverrideVoltageValue = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();
    HamJet::Types::PLETypes::HydraulicFluidPressureSelect PressureSelect = HamJet::Types::Default<HamJet::Types::PLETypes::HydraulicFluidPressureSelect>();
    HamJet::Types::PLETypes::Pressure PressureOverrideValue = HamJet::Types::Default<HamJet::Types::PLETypes::Pressure>();
    HamJet::Types::HJTypes::Current PressureOverrideCurrentValue = HamJet::Types::Default<HamJet::Types::HJTypes::Current>();
    HamJet::Types::PLETypes::FluidTemperatureSelect TemperatureSelect = HamJet::Types::Default<HamJet::Types::PLETypes::FluidTemperatureSelect>();
    HamJet::Types::PLETypes::TemperatureLow TemperatureOverrideValue = HamJet::Types::Default<HamJet::Types::PLETypes::TemperatureLow>();
    HamJet::Types::HJTypes::Voltage TemperatureOverrideVoltageValue = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JHPUOverrides() = default;

    /// Create a new parameter group filled with the given values
    JHPUOverrides(HamJet::Types::PLETypes::FluidLevelSelect levelselect, HamJet::Types::PLETypes::FlowRate levelleak, HamJet::Types::PLETypes::Volume leveloscillationamplitude, HamJet::Types::PLETypes::FlowRate leveloscillationslewrate, HamJet::Types::PLETypes::Volume leveloverridevalue, HamJet::Types::HJTypes::Voltage leveloverridevoltagevalue, HamJet::Types::PLETypes::HydraulicFluidPressureSelect pressureselect, HamJet::Types::PLETypes::Pressure pressureoverridevalue, HamJet::Types::HJTypes::Current pressureoverridecurrentvalue, HamJet::Types::PLETypes::FluidTemperatureSelect temperatureselect, HamJet::Types::PLETypes::TemperatureLow temperatureoverridevalue, HamJet::Types::HJTypes::Voltage temperatureoverridevoltagevalue);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 20;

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

    bool operator==(const JHPUOverrides& other) const;

    bool operator!=(const JHPUOverrides& other) const { return !(*this == other); }

};

///
/// ParameterPairs for JHPUOverrides Complex Requests and/or Commands
///
class JHPUOverridesParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = JHPUOverrides;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FluidLevelSelect, 1> LevelSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 2> LevelLeak;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 3> LevelOscillationAmplitude;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 4> LevelOscillationSlewRate;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 5> LevelOverrideValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 6> LevelOverrideVoltageValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::HydraulicFluidPressureSelect, 7> PressureSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Pressure, 8> PressureOverrideValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Current, 9> PressureOverrideCurrentValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FluidTemperatureSelect, 10> TemperatureSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::TemperatureLow, 11> TemperatureOverrideValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 12> TemperatureOverrideVoltageValue;

    /// Construct a new JHPUOverridesParameterPairs with no values set
    JHPUOverridesParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( JHPUOverrides& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 12; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( LevelSelect )>() +
                                               HamJet::Types::Width<decltype( LevelLeak )>() +
                                               HamJet::Types::Width<decltype( LevelOscillationAmplitude )>() +
                                               HamJet::Types::Width<decltype( LevelOscillationSlewRate )>() +
                                               HamJet::Types::Width<decltype( LevelOverrideValue )>() +
                                               HamJet::Types::Width<decltype( LevelOverrideVoltageValue )>() +
                                               HamJet::Types::Width<decltype( PressureSelect )>() +
                                               HamJet::Types::Width<decltype( PressureOverrideValue )>() +
                                               HamJet::Types::Width<decltype( PressureOverrideCurrentValue )>() +
                                               HamJet::Types::Width<decltype( TemperatureSelect )>() +
                                               HamJet::Types::Width<decltype( TemperatureOverrideValue )>() +
                                               HamJet::Types::Width<decltype( TemperatureOverrideVoltageValue )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff72
//////////////////////////////////////////////////////////////////////////////
struct JetSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSettings;

    /// Fields:
    HamJet::Types::PLETypes::DisplacementLow JetNozzleDiameter = HamJet::Types::Default<HamJet::Types::PLETypes::DisplacementLow>();
    HamJet::Types::PLETypes::Volume PumpCapacity = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::Volume ReservoirCapacity = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::PowerTremendouslyHighLong ImpellerRating{ HamJet::Types::PLETypes::PowerTremendouslyHighLong::Values::Error };


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSettings() = default;

    /// Create a new parameter group filled with the given values
    JetSettings(HamJet::Types::PLETypes::DisplacementLow jetnozzlediameter, HamJet::Types::PLETypes::Volume pumpcapacity, HamJet::Types::PLETypes::Volume reservoircapacity, HamJet::Types::PLETypes::PowerTremendouslyHighLong impellerrating);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 10;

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

    bool operator==(const JetSettings& other) const;

    bool operator!=(const JetSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for JetSettings Complex Requests and/or Commands
///
class JetSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = JetSettings;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::DisplacementLow, 1> JetNozzleDiameter;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 2> PumpCapacity;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 3> ReservoirCapacity;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::PowerTremendouslyHighLong, 4> ImpellerRating;

    /// Construct a new JetSettingsParameterPairs with no values set
    JetSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( JetSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 4; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( JetNozzleDiameter )>() +
                                               HamJet::Types::Width<decltype( PumpCapacity )>() +
                                               HamJet::Types::Width<decltype( ReservoirCapacity )>() +
                                               HamJet::Types::Width<decltype( ImpellerRating )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff73
//////////////////////////////////////////////////////////////////////////////
struct JetOverrides : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetOverrides;

    /// Fields:
    HamJet::Types::PLETypes::RPMSensorSelect RPMSelect = HamJet::Types::Default<HamJet::Types::PLETypes::RPMSensorSelect>();
    HamJet::Types::PLETypes::FluidLevelSelect LevelSelect = HamJet::Types::Default<HamJet::Types::PLETypes::FluidLevelSelect>();
    HamJet::Types::PLETypes::FlowRate LevelLeak = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();
    HamJet::Types::PLETypes::Volume LevelOscillationAmplitude = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::PLETypes::FlowRate LevelOscillationSlewRate = HamJet::Types::Default<HamJet::Types::PLETypes::FlowRate>();
    HamJet::Types::PLETypes::Volume LevelOverrideValue = HamJet::Types::Default<HamJet::Types::PLETypes::Volume>();
    HamJet::Types::HJTypes::Voltage LevelOverrideVoltageValue = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();
    HamJet::Types::PLETypes::FluidPressureSelect PressureSelect = HamJet::Types::Default<HamJet::Types::PLETypes::FluidPressureSelect>();
    HamJet::Types::PLETypes::Pressure PressureOverrideValue = HamJet::Types::Default<HamJet::Types::PLETypes::Pressure>();
    HamJet::Types::HJTypes::Voltage PressureOverrideVoltageValue = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();
    HamJet::Types::PLETypes::FluidTemperatureSelect TemperatureSelect = HamJet::Types::Default<HamJet::Types::PLETypes::FluidTemperatureSelect>();
    HamJet::Types::PLETypes::TemperatureLow TemperatureOverrideValue = HamJet::Types::Default<HamJet::Types::PLETypes::TemperatureLow>();
    HamJet::Types::HJTypes::Voltage TemperatureOverrideVoltageValue = HamJet::Types::Default<HamJet::Types::HJTypes::Voltage>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetOverrides() = default;

    /// Create a new parameter group filled with the given values
    JetOverrides(HamJet::Types::PLETypes::RPMSensorSelect rpmselect, HamJet::Types::PLETypes::FluidLevelSelect levelselect, HamJet::Types::PLETypes::FlowRate levelleak, HamJet::Types::PLETypes::Volume leveloscillationamplitude, HamJet::Types::PLETypes::FlowRate leveloscillationslewrate, HamJet::Types::PLETypes::Volume leveloverridevalue, HamJet::Types::HJTypes::Voltage leveloverridevoltagevalue, HamJet::Types::PLETypes::FluidPressureSelect pressureselect, HamJet::Types::PLETypes::Pressure pressureoverridevalue, HamJet::Types::HJTypes::Voltage pressureoverridevoltagevalue, HamJet::Types::PLETypes::FluidTemperatureSelect temperatureselect, HamJet::Types::PLETypes::TemperatureLow temperatureoverridevalue, HamJet::Types::HJTypes::Voltage temperatureoverridevoltagevalue);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 20;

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

    bool operator==(const JetOverrides& other) const;

    bool operator!=(const JetOverrides& other) const { return !(*this == other); }

};

///
/// ParameterPairs for JetOverrides Complex Requests and/or Commands
///
class JetOverridesParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = JetOverrides;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPMSensorSelect, 1> RPMSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FluidLevelSelect, 2> LevelSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 3> LevelLeak;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 4> LevelOscillationAmplitude;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FlowRate, 5> LevelOscillationSlewRate;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Volume, 6> LevelOverrideValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 7> LevelOverrideVoltageValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FluidPressureSelect, 8> PressureSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::Pressure, 9> PressureOverrideValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 10> PressureOverrideVoltageValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::FluidTemperatureSelect, 11> TemperatureSelect;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::TemperatureLow, 12> TemperatureOverrideValue;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Voltage, 13> TemperatureOverrideVoltageValue;

    /// Construct a new JetOverridesParameterPairs with no values set
    JetOverridesParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( JetOverrides& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 13; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( RPMSelect )>() +
                                               HamJet::Types::Width<decltype( LevelSelect )>() +
                                               HamJet::Types::Width<decltype( LevelLeak )>() +
                                               HamJet::Types::Width<decltype( LevelOscillationAmplitude )>() +
                                               HamJet::Types::Width<decltype( LevelOscillationSlewRate )>() +
                                               HamJet::Types::Width<decltype( LevelOverrideValue )>() +
                                               HamJet::Types::Width<decltype( LevelOverrideVoltageValue )>() +
                                               HamJet::Types::Width<decltype( PressureSelect )>() +
                                               HamJet::Types::Width<decltype( PressureOverrideValue )>() +
                                               HamJet::Types::Width<decltype( PressureOverrideVoltageValue )>() +
                                               HamJet::Types::Width<decltype( TemperatureSelect )>() +
                                               HamJet::Types::Width<decltype( TemperatureOverrideValue )>() +
                                               HamJet::Types::Width<decltype( TemperatureOverrideVoltageValue )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff74
//////////////////////////////////////////////////////////////////////////////
struct EngineDynamics : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEngineDynamics;

    /// Fields:
    HamJet::Types::HJTypes::PercentageShortBipolar Droop = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageShortBipolar>();
    HamJet::Types::HJTypes::PowerUltraHigh IdlePower = HamJet::Types::Default<HamJet::Types::HJTypes::PowerUltraHigh>();
    HamJet::Types::HJTypes::PowerUltraHigh PeakPower = HamJet::Types::Default<HamJet::Types::HJTypes::PowerUltraHigh>();
    HamJet::Types::PLETypes::RPM PeakRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EngineDynamics() = default;

    /// Create a new parameter group filled with the given values
    EngineDynamics(HamJet::Types::HJTypes::PercentageShortBipolar droop, HamJet::Types::HJTypes::PowerUltraHigh idlepower, HamJet::Types::HJTypes::PowerUltraHigh peakpower, HamJet::Types::PLETypes::RPM peakrpm);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 7;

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

    bool operator==(const EngineDynamics& other) const;

    bool operator!=(const EngineDynamics& other) const { return !(*this == other); }

};

///
/// ParameterPairs for EngineDynamics Complex Requests and/or Commands
///
class EngineDynamicsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = EngineDynamics;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageShortBipolar, 1> Droop;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PowerUltraHigh, 2> IdlePower;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PowerUltraHigh, 3> PeakPower;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 4> PeakRPM;

    /// Construct a new EngineDynamicsParameterPairs with no values set
    EngineDynamicsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( EngineDynamics& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 4; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Droop )>() +
                                               HamJet::Types::Width<decltype( IdlePower )>() +
                                               HamJet::Types::Width<decltype( PeakPower )>() +
                                               HamJet::Types::Width<decltype( PeakRPM )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff75
//////////////////////////////////////////////////////////////////////////////
struct GearboxAuxiliary : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNGearboxAuxiliary;

    /// Fields:
    HamJet::Types::PLETypes::AuxiliaryDevice Device = HamJet::Types::Default<HamJet::Types::PLETypes::AuxiliaryDevice>();
    HamJet::Types::PLETypes::GearRatio Ratio = HamJet::Types::Default<HamJet::Types::PLETypes::GearRatio>();
    HamJet::Types::HJTypes::TimeInterval EngageTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
    HamJet::Types::HJTypes::TimeInterval DisengageTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
    HamJet::Types::HJTypes::TimeInterval FalloutTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
    HamJet::Types::PLETypes::RPM MinimumGearboxRPM = HamJet::Types::Default<HamJet::Types::PLETypes::RPM>();
    HamJet::Types::HJTypes::CurrentBipolar CurrentThreshold = HamJet::Types::Default<HamJet::Types::HJTypes::CurrentBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    GearboxAuxiliary() = default;

    /// Create a new parameter group filled with the given values
    GearboxAuxiliary(HamJet::Types::PLETypes::AuxiliaryDevice device, HamJet::Types::PLETypes::GearRatio ratio, HamJet::Types::HJTypes::TimeInterval engagetime, HamJet::Types::HJTypes::TimeInterval disengagetime, HamJet::Types::HJTypes::TimeInterval fallouttime, HamJet::Types::PLETypes::RPM minimumgearboxrpm, HamJet::Types::HJTypes::CurrentBipolar currentthreshold);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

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

    bool operator==(const GearboxAuxiliary& other) const;

    bool operator!=(const GearboxAuxiliary& other) const { return !(*this == other); }

};

///
/// ParameterPairs for GearboxAuxiliary Complex Requests and/or Commands
///
class GearboxAuxiliaryParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = GearboxAuxiliary;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AuxiliaryDevice, 1> Device;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::GearRatio, 2> Ratio;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 3> EngageTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 4> DisengageTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 5> FalloutTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 6> MinimumGearboxRPM;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::CurrentBipolar, 7> CurrentThreshold;

    /// Construct a new GearboxAuxiliaryParameterPairs with no values set
    GearboxAuxiliaryParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( GearboxAuxiliary& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 7; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Device )>() +
                                               HamJet::Types::Width<decltype( Ratio )>() +
                                               HamJet::Types::Width<decltype( EngageTime )>() +
                                               HamJet::Types::Width<decltype( DisengageTime )>() +
                                               HamJet::Types::Width<decltype( FalloutTime )>() +
                                               HamJet::Types::Width<decltype( MinimumGearboxRPM )>() +
                                               HamJet::Types::Width<decltype( CurrentThreshold )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff76
//////////////////////////////////////////////////////////////////////////////
struct PowertrainSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPowertrainSettings;

    /// Fields:
    HamJet::Types::PLETypes::InputShaftDevice InputShaft = HamJet::Types::Default<HamJet::Types::PLETypes::InputShaftDevice>();

    //Extension fields: 2024-ShaftBrake
    bool ShaftBrakeIsFitted = false;
    HamJet::Types::HJTypes::CurrentBipolar ShaftBrakeEngageCurrentThreshold{ 200 };
    HamJet::Types::PLETypes::RPM ShaftBrakeMaximumEngageRPM{ 50 };
    HamJet::Types::PLETypes::RPM ShaftBrakeMaximumHoldRPM{ 200 };
    HamJet::Types::HJTypes::TimeInterval ShaftBrakeEngageTime{ 3 };
    HamJet::Types::HJTypes::TimeInterval ShaftBrakeDisengageTime{ 3 };


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PowertrainSettings() = default;

    /// Create a new parameter group filled with the given values
    PowertrainSettings(HamJet::Types::PLETypes::InputShaftDevice inputshaft, bool shaftbrakeisfitted, HamJet::Types::HJTypes::CurrentBipolar shaftbrakeengagecurrentthreshold, HamJet::Types::PLETypes::RPM shaftbrakemaximumengagerpm, HamJet::Types::PLETypes::RPM shaftbrakemaximumholdrpm, HamJet::Types::HJTypes::TimeInterval shaftbrakeengagetime, HamJet::Types::HJTypes::TimeInterval shaftbrakedisengagetime);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 12;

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

    bool operator==(const PowertrainSettings& other) const;

    bool operator!=(const PowertrainSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for PowertrainSettings Complex Requests and/or Commands
///
class PowertrainSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = PowertrainSettings;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputShaftDevice, 1> InputShaft;

    //Extension fields: 2024-ShaftBrake
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 2> ShaftBrakeIsFitted;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::CurrentBipolar, 3> ShaftBrakeEngageCurrentThreshold;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 4> ShaftBrakeMaximumEngageRPM;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::RPM, 5> ShaftBrakeMaximumHoldRPM;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 6> ShaftBrakeEngageTime;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeInterval, 7> ShaftBrakeDisengageTime;

    /// Construct a new PowertrainSettingsParameterPairs with no values set
    PowertrainSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( PowertrainSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 7; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( InputShaft )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeIsFitted )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeEngageCurrentThreshold )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeMaximumEngageRPM )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeMaximumHoldRPM )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeEngageTime )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeDisengageTime )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ff77
//////////////////////////////////////////////////////////////////////////////
struct PowertrainOverrides : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPowertrainOverrides;

    /// Fields:
    HamJet::Types::PLETypes::ShaftBrakeStateOverride ShaftBrakeStateOverride = HamJet::Types::Default<HamJet::Types::PLETypes::ShaftBrakeStateOverride>();
    bool ShaftBrakeInhibit = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PowertrainOverrides() = default;

    /// Create a new parameter group filled with the given values
    PowertrainOverrides(HamJet::Types::PLETypes::ShaftBrakeStateOverride shaftbrakestateoverride, bool shaftbrakeinhibit);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 1;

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

    bool operator==(const PowertrainOverrides& other) const;

    bool operator!=(const PowertrainOverrides& other) const { return !(*this == other); }

};

///
/// ParameterPairs for PowertrainOverrides Complex Requests and/or Commands
///
class PowertrainOverridesParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = PowertrainOverrides;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::ShaftBrakeStateOverride, 1> ShaftBrakeStateOverride;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 2> ShaftBrakeInhibit;

    /// Construct a new PowertrainOverridesParameterPairs with no values set
    PowertrainOverridesParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( PowertrainOverrides& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 2; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( ShaftBrakeStateOverride )>() +
                                               HamJet::Types::Width<decltype( ShaftBrakeInhibit )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffca
//////////////////////////////////////////////////////////////////////////////
struct JetSimSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNJetSimSettings;

    /// Fields:
    bool GearboxFitted = HamJet::Types::Default<bool>();
    HamJet::Types::PLETypes::TemperatureLow AmbientTemperature = HamJet::Types::Default<HamJet::Types::PLETypes::TemperatureLow>();
    HamJet::Types::PLETypes::DD176 FixedAddress = HamJet::Types::Default<HamJet::Types::PLETypes::DD176>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    JetSimSettings() = default;

    /// Create a new parameter group filled with the given values
    JetSimSettings(bool gearboxfitted, HamJet::Types::PLETypes::TemperatureLow ambienttemperature, HamJet::Types::PLETypes::DD176 fixedaddress);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 4;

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

    bool operator==(const JetSimSettings& other) const;

    bool operator!=(const JetSimSettings& other) const { return !(*this == other); }

};

///
/// ParameterPairs for JetSimSettings Complex Requests and/or Commands
///
class JetSimSettingsParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = JetSimSettings;

    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 1> GearboxFitted;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::TemperatureLow, 3> AmbientTemperature;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::DD176, 4> FixedAddress;

    /// Construct a new JetSimSettingsParameterPairs with no values set
    JetSimSettingsParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( JetSimSettings& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 3; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( GearboxFitted )>() +
                                               HamJet::Types::Width<decltype( AmbientTemperature )>() +
                                               HamJet::Types::Width<decltype( FixedAddress )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffcb
//////////////////////////////////////////////////////////////////////////////
struct XCPToDanfossECSAdapter : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNXCPToDanfossECSAdapter;

    /// Fields:
    HamJet::Types::HJTypes::ElectricalSystemScope ECSScope = HamJet::Types::HJTypes::ElectricalSystemScope::Vessel;
    HamJet::Types::HJTypes::ElectricalSystemScope ESSScope = HamJet::Types::HJTypes::ElectricalSystemScope::Unknown;
    bool UseFlagBasedPGs = false;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    XCPToDanfossECSAdapter() = default;

    /// Create a new parameter group filled with the given values
    XCPToDanfossECSAdapter(HamJet::Types::HJTypes::ElectricalSystemScope ecsscope, HamJet::Types::HJTypes::ElectricalSystemScope essscope, bool useflagbasedpgs);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 2;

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

    bool operator==(const XCPToDanfossECSAdapter& other) const;

    bool operator!=(const XCPToDanfossECSAdapter& other) const { return !(*this == other); }

};

///
/// ParameterPairs for XCPToDanfossECSAdapter Complex Requests and/or Commands
///
class XCPToDanfossECSAdapterParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = XCPToDanfossECSAdapter;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::ElectricalSystemScope, 1> ECSScope;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::ElectricalSystemScope, 2> ESSScope;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 3> UseFlagBasedPGs;

    /// Construct a new XCPToDanfossECSAdapterParameterPairs with no values set
    XCPToDanfossECSAdapterParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( XCPToDanfossECSAdapter& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 3; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( ECSScope )>() +
                                               HamJet::Types::Width<decltype( ESSScope )>() +
                                               HamJet::Types::Width<decltype( UseFlagBasedPGs )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffcc
//////////////////////////////////////////////////////////////////////////////
struct EthernetInterface : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEthernetInterface;

    /// Fields:
    HamJet::Types::HJTypes::Discrete UseAutonegotiation = HamJet::Types::HJTypes::Discrete::On;
    HamJet::Types::HJTypes::DuplexMode DuplexMode = HamJet::Types::HJTypes::DuplexMode::Full;
    HamJet::Types::HJTypes::EthernetSpeed Speed = HamJet::Types::HJTypes::EthernetSpeed::Speed100M;
    uint8_t IPAddress[4] = { 192,  168,  1,  20 };
    uint8_t NetworkMask[4] = { 255,  255,  255,  0 };
    uint8_t Gateway[4] = { 192,  168,  1,  1 };

    static const uint32_t IPAddressCapacity = 4;
    static const uint32_t NetworkMaskCapacity = 4;
    static const uint32_t GatewayCapacity = 4;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EthernetInterface() = default;

    /// Create a new parameter group filled with the given values
    EthernetInterface(HamJet::Types::HJTypes::Discrete useautonegotiation, HamJet::Types::HJTypes::DuplexMode duplexmode, HamJet::Types::HJTypes::EthernetSpeed speed, const uint8_t* ipaddress, uint32_t numIPAddress, const uint8_t* networkmask, uint32_t numNetworkMask, const uint8_t* gateway, uint32_t numGateway);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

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

    bool operator==(const EthernetInterface& other) const;

    bool operator!=(const EthernetInterface& other) const { return !(*this == other); }

};

///
/// ParameterPairs for EthernetInterface Complex Requests and/or Commands
///
class EthernetInterfaceParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = EthernetInterface;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::Discrete, 1> UseAutonegotiation;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DuplexMode, 2> DuplexMode;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::EthernetSpeed, 3> Speed;
    HamJet::Protocols::BaseProtocol::NativeArrayParameterPair<uint8_t, 8, 4, 4> IPAddress;
    HamJet::Protocols::BaseProtocol::NativeArrayParameterPair<uint8_t, 8, 4, 5> NetworkMask;
    HamJet::Protocols::BaseProtocol::NativeArrayParameterPair<uint8_t, 8, 4, 6> Gateway;

    /// Construct a new EthernetInterfaceParameterPairs with no values set
    EthernetInterfaceParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( EthernetInterface& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 6; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( UseAutonegotiation )>() +
                                               HamJet::Types::Width<decltype( DuplexMode )>() +
                                               HamJet::Types::Width<decltype( Speed )>() +
                                               HamJet::Types::Width<decltype( IPAddress )>() +
                                               HamJet::Types::Width<decltype( NetworkMask )>() +
                                               HamJet::Types::Width<decltype( Gateway )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffcd
//////////////////////////////////////////////////////////////////////////////
struct ElectricalControlSystem : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNElectricalControlSystem;

    /// Fields:
    uint8_t IPAddress[4] = { 127,  0,  0,  1 };
    HamJet::Types::HJTypes::InternetPort ModbusTCPPort{ 5020 };
    HamJet::Types::HJTypes::PercentageBipolar SOCFullLimit{ 16000 };
    HamJet::Types::HJTypes::PercentageBipolar SOCLowLimit{ 6000 };
    HamJet::Types::HJTypes::PercentageBipolar SOCLowLowLimit{ 4000 };
    HamJet::Types::HJTypes::BatteryConnectionMode BatteryConnectionMode = HamJet::Types::HJTypes::BatteryConnectionMode::Discharge;
    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkLowVoltageWarningLimit{ HamJet::Types::HJTypes::VoltageVeryHigh::Values::NotFitted };
    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkLowVoltageLimit{ HamJet::Types::HJTypes::VoltageVeryHigh::Values::NotFitted };
    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkHighVoltageWarningLimit{ HamJet::Types::HJTypes::VoltageVeryHigh::Values::NotFitted };
    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkHighVoltageLimit{ HamJet::Types::HJTypes::VoltageVeryHigh::Values::NotFitted };
    HamJet::Types::HJTypes::TimeIntervalUltraHigh DCLinkVoltageRiseTime{ HamJet::Types::HJTypes::TimeIntervalUltraHigh::Values::NotFitted };

    static const uint32_t IPAddressCapacity = 4;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ElectricalControlSystem() = default;

    /// Create a new parameter group filled with the given values
    ElectricalControlSystem(const uint8_t* ipaddress, uint32_t numIPAddress, HamJet::Types::HJTypes::InternetPort modbustcpport, HamJet::Types::HJTypes::PercentageBipolar socfulllimit, HamJet::Types::HJTypes::PercentageBipolar soclowlimit, HamJet::Types::HJTypes::PercentageBipolar soclowlowlimit, HamJet::Types::HJTypes::BatteryConnectionMode batteryconnectionmode, HamJet::Types::HJTypes::VoltageVeryHigh dclinklowvoltagewarninglimit, HamJet::Types::HJTypes::VoltageVeryHigh dclinklowvoltagelimit, HamJet::Types::HJTypes::VoltageVeryHigh dclinkhighvoltagewarninglimit, HamJet::Types::HJTypes::VoltageVeryHigh dclinkhighvoltagelimit, HamJet::Types::HJTypes::TimeIntervalUltraHigh dclinkvoltagerisetime);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 23;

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

    bool operator==(const ElectricalControlSystem& other) const;

    bool operator!=(const ElectricalControlSystem& other) const { return !(*this == other); }

};

///
/// ParameterPairs for ElectricalControlSystem Complex Requests and/or Commands
///
class ElectricalControlSystemParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = ElectricalControlSystem;

    HamJet::Protocols::BaseProtocol::NativeArrayParameterPair<uint8_t, 8, 4, 1> IPAddress;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::InternetPort, 2> ModbusTCPPort;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageBipolar, 3> SOCFullLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageBipolar, 4> SOCLowLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PercentageBipolar, 5> SOCLowLowLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::BatteryConnectionMode, 6> BatteryConnectionMode;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::VoltageVeryHigh, 7> DCLinkLowVoltageWarningLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::VoltageVeryHigh, 8> DCLinkLowVoltageLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::VoltageVeryHigh, 9> DCLinkHighVoltageWarningLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::VoltageVeryHigh, 10> DCLinkHighVoltageLimit;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::TimeIntervalUltraHigh, 11> DCLinkVoltageRiseTime;

    /// Construct a new ElectricalControlSystemParameterPairs with no values set
    ElectricalControlSystemParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( ElectricalControlSystem& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 11; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( IPAddress )>() +
                                               HamJet::Types::Width<decltype( ModbusTCPPort )>() +
                                               HamJet::Types::Width<decltype( SOCFullLimit )>() +
                                               HamJet::Types::Width<decltype( SOCLowLimit )>() +
                                               HamJet::Types::Width<decltype( SOCLowLowLimit )>() +
                                               HamJet::Types::Width<decltype( BatteryConnectionMode )>() +
                                               HamJet::Types::Width<decltype( DCLinkLowVoltageWarningLimit )>() +
                                               HamJet::Types::Width<decltype( DCLinkLowVoltageLimit )>() +
                                               HamJet::Types::Width<decltype( DCLinkHighVoltageWarningLimit )>() +
                                               HamJet::Types::Width<decltype( DCLinkHighVoltageLimit )>() +
                                               HamJet::Types::Width<decltype( DCLinkVoltageRiseTime )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffce
//////////////////////////////////////////////////////////////////////////////
struct EnergyStorageSystem : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNEnergyStorageSystem;

    /// Fields:
    uint8_t IPAddress[4] = { 127,  0,  0,  1 };
    HamJet::Types::HJTypes::InternetPort ModbusTCPPort{ 5021 };

    static const uint32_t IPAddressCapacity = 4;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    EnergyStorageSystem() = default;

    /// Create a new parameter group filled with the given values
    EnergyStorageSystem(const uint8_t* ipaddress, uint32_t numIPAddress, HamJet::Types::HJTypes::InternetPort modbustcpport);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 7;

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

    bool operator==(const EnergyStorageSystem& other) const;

    bool operator!=(const EnergyStorageSystem& other) const { return !(*this == other); }

};

///
/// ParameterPairs for EnergyStorageSystem Complex Requests and/or Commands
///
class EnergyStorageSystemParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = EnergyStorageSystem;

    HamJet::Protocols::BaseProtocol::NativeArrayParameterPair<uint8_t, 8, 4, 1> IPAddress;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::InternetPort, 2> ModbusTCPPort;

    /// Construct a new EnergyStorageSystemParameterPairs with no values set
    EnergyStorageSystemParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( EnergyStorageSystem& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 2; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( IPAddress )>() +
                                               HamJet::Types::Width<decltype( ModbusTCPPort )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffcf
//////////////////////////////////////////////////////////////////////////////
struct BasicUnitConfiguration : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBasicUnitConfiguration;

    /// Fields:
    HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BasicUnitConfiguration() = default;

    /// Create a new parameter group filled with the given values
    BasicUnitConfiguration(HamJet::Types::HJTypes::PropulsionLineLocation location);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 1;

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

    bool operator==(const BasicUnitConfiguration& other) const;

    bool operator!=(const BasicUnitConfiguration& other) const { return !(*this == other); }

};

///
/// ParameterPairs for BasicUnitConfiguration Complex Requests and/or Commands
///
class BasicUnitConfigurationParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = BasicUnitConfiguration;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::PropulsionLineLocation, 1> Location;

    /// Construct a new BasicUnitConfigurationParameterPairs with no values set
    BasicUnitConfigurationParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( BasicUnitConfiguration& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 1; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Location )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffd0
//////////////////////////////////////////////////////////////////////////////
struct DigitalInputConfiguration : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDigitalInputConfiguration;

    /// Fields:
    HamJet::Types::PLETypes::InputFunction DIN1Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction DIN2Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction DIN3Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction DIN4Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction DIN5Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction DIN6Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN1Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN2Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN3Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN4Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN5Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN6Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN7Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction XDIN8Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN1Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN2Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN3Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN4Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN5Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN6Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN7Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction X2DIN8Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO9Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO10Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO11Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO12Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO13Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO14Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();
    HamJet::Types::PLETypes::InputFunction GPIO15Function = HamJet::Types::Default<HamJet::Types::PLETypes::InputFunction>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DigitalInputConfiguration() = default;

    /// Create a new parameter group filled with the given values
    DigitalInputConfiguration(HamJet::Types::PLETypes::InputFunction din1function, HamJet::Types::PLETypes::InputFunction din2function, HamJet::Types::PLETypes::InputFunction din3function, HamJet::Types::PLETypes::InputFunction din4function, HamJet::Types::PLETypes::InputFunction din5function, HamJet::Types::PLETypes::InputFunction din6function, HamJet::Types::PLETypes::InputFunction xdin1function, HamJet::Types::PLETypes::InputFunction xdin2function, HamJet::Types::PLETypes::InputFunction xdin3function, HamJet::Types::PLETypes::InputFunction xdin4function, HamJet::Types::PLETypes::InputFunction xdin5function, HamJet::Types::PLETypes::InputFunction xdin6function, HamJet::Types::PLETypes::InputFunction xdin7function, HamJet::Types::PLETypes::InputFunction xdin8function, HamJet::Types::PLETypes::InputFunction x2din1function, HamJet::Types::PLETypes::InputFunction x2din2function, HamJet::Types::PLETypes::InputFunction x2din3function, HamJet::Types::PLETypes::InputFunction x2din4function, HamJet::Types::PLETypes::InputFunction x2din5function, HamJet::Types::PLETypes::InputFunction x2din6function, HamJet::Types::PLETypes::InputFunction x2din7function, HamJet::Types::PLETypes::InputFunction x2din8function, HamJet::Types::PLETypes::InputFunction gpio9function, HamJet::Types::PLETypes::InputFunction gpio10function, HamJet::Types::PLETypes::InputFunction gpio11function, HamJet::Types::PLETypes::InputFunction gpio12function, HamJet::Types::PLETypes::InputFunction gpio13function, HamJet::Types::PLETypes::InputFunction gpio14function, HamJet::Types::PLETypes::InputFunction gpio15function);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 29;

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

    bool operator==(const DigitalInputConfiguration& other) const;

    bool operator!=(const DigitalInputConfiguration& other) const { return !(*this == other); }

};

///
/// ParameterPairs for DigitalInputConfiguration Complex Requests and/or Commands
///
class DigitalInputConfigurationParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = DigitalInputConfiguration;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 1> DIN1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 2> DIN2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 3> DIN3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 4> DIN4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 5> DIN5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 6> DIN6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 7> XDIN1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 8> XDIN2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 9> XDIN3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 10> XDIN4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 11> XDIN5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 12> XDIN6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 13> XDIN7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 14> XDIN8Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 15> X2DIN1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 16> X2DIN2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 17> X2DIN3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 18> X2DIN4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 19> X2DIN5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 20> X2DIN6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 21> X2DIN7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 22> X2DIN8Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 23> GPIO9Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 24> GPIO10Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 25> GPIO11Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 26> GPIO12Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 27> GPIO13Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 28> GPIO14Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::InputFunction, 29> GPIO15Function;

    /// Construct a new DigitalInputConfigurationParameterPairs with no values set
    DigitalInputConfigurationParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( DigitalInputConfiguration& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 29; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( DIN1Function )>() +
                                               HamJet::Types::Width<decltype( DIN2Function )>() +
                                               HamJet::Types::Width<decltype( DIN3Function )>() +
                                               HamJet::Types::Width<decltype( DIN4Function )>() +
                                               HamJet::Types::Width<decltype( DIN5Function )>() +
                                               HamJet::Types::Width<decltype( DIN6Function )>() +
                                               HamJet::Types::Width<decltype( XDIN1Function )>() +
                                               HamJet::Types::Width<decltype( XDIN2Function )>() +
                                               HamJet::Types::Width<decltype( XDIN3Function )>() +
                                               HamJet::Types::Width<decltype( XDIN4Function )>() +
                                               HamJet::Types::Width<decltype( XDIN5Function )>() +
                                               HamJet::Types::Width<decltype( XDIN6Function )>() +
                                               HamJet::Types::Width<decltype( XDIN7Function )>() +
                                               HamJet::Types::Width<decltype( XDIN8Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN1Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN2Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN3Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN4Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN5Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN6Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN7Function )>() +
                                               HamJet::Types::Width<decltype( X2DIN8Function )>() +
                                               HamJet::Types::Width<decltype( GPIO9Function )>() +
                                               HamJet::Types::Width<decltype( GPIO10Function )>() +
                                               HamJet::Types::Width<decltype( GPIO11Function )>() +
                                               HamJet::Types::Width<decltype( GPIO12Function )>() +
                                               HamJet::Types::Width<decltype( GPIO13Function )>() +
                                               HamJet::Types::Width<decltype( GPIO14Function )>() +
                                               HamJet::Types::Width<decltype( GPIO15Function )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffd1
//////////////////////////////////////////////////////////////////////////////
struct DigitalOutputConfiguration : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNDigitalOutputConfiguration;

    /// Fields:
    HamJet::Types::PLETypes::OutputFunction DOUT1Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT2Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT3Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT4Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT5Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT6Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT7Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction DOUT8Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT1Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT2Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT3Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT4Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT5Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT6Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT7Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction XDOUT8Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT1Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT2Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT3Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT4Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT5Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT6Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT7Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();
    HamJet::Types::PLETypes::OutputFunction X2DOUT8Function = HamJet::Types::Default<HamJet::Types::PLETypes::OutputFunction>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    DigitalOutputConfiguration() = default;

    /// Create a new parameter group filled with the given values
    DigitalOutputConfiguration(HamJet::Types::PLETypes::OutputFunction dout1function, HamJet::Types::PLETypes::OutputFunction dout2function, HamJet::Types::PLETypes::OutputFunction dout3function, HamJet::Types::PLETypes::OutputFunction dout4function, HamJet::Types::PLETypes::OutputFunction dout5function, HamJet::Types::PLETypes::OutputFunction dout6function, HamJet::Types::PLETypes::OutputFunction dout7function, HamJet::Types::PLETypes::OutputFunction dout8function, HamJet::Types::PLETypes::OutputFunction xdout1function, HamJet::Types::PLETypes::OutputFunction xdout2function, HamJet::Types::PLETypes::OutputFunction xdout3function, HamJet::Types::PLETypes::OutputFunction xdout4function, HamJet::Types::PLETypes::OutputFunction xdout5function, HamJet::Types::PLETypes::OutputFunction xdout6function, HamJet::Types::PLETypes::OutputFunction xdout7function, HamJet::Types::PLETypes::OutputFunction xdout8function, HamJet::Types::PLETypes::OutputFunction x2dout1function, HamJet::Types::PLETypes::OutputFunction x2dout2function, HamJet::Types::PLETypes::OutputFunction x2dout3function, HamJet::Types::PLETypes::OutputFunction x2dout4function, HamJet::Types::PLETypes::OutputFunction x2dout5function, HamJet::Types::PLETypes::OutputFunction x2dout6function, HamJet::Types::PLETypes::OutputFunction x2dout7function, HamJet::Types::PLETypes::OutputFunction x2dout8function);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 24;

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

    bool operator==(const DigitalOutputConfiguration& other) const;

    bool operator!=(const DigitalOutputConfiguration& other) const { return !(*this == other); }

};

///
/// ParameterPairs for DigitalOutputConfiguration Complex Requests and/or Commands
///
class DigitalOutputConfigurationParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = DigitalOutputConfiguration;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 1> DOUT1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 2> DOUT2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 3> DOUT3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 4> DOUT4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 5> DOUT5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 6> DOUT6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 7> DOUT7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 8> DOUT8Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 9> XDOUT1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 10> XDOUT2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 11> XDOUT3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 12> XDOUT4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 13> XDOUT5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 14> XDOUT6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 15> XDOUT7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 16> XDOUT8Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 17> X2DOUT1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 18> X2DOUT2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 19> X2DOUT3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 20> X2DOUT4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 21> X2DOUT5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 22> X2DOUT6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 23> X2DOUT7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::OutputFunction, 24> X2DOUT8Function;

    /// Construct a new DigitalOutputConfigurationParameterPairs with no values set
    DigitalOutputConfigurationParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( DigitalOutputConfiguration& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 24; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( DOUT1Function )>() +
                                               HamJet::Types::Width<decltype( DOUT2Function )>() +
                                               HamJet::Types::Width<decltype( DOUT3Function )>() +
                                               HamJet::Types::Width<decltype( DOUT4Function )>() +
                                               HamJet::Types::Width<decltype( DOUT5Function )>() +
                                               HamJet::Types::Width<decltype( DOUT6Function )>() +
                                               HamJet::Types::Width<decltype( DOUT7Function )>() +
                                               HamJet::Types::Width<decltype( DOUT8Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT1Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT2Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT3Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT4Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT5Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT6Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT7Function )>() +
                                               HamJet::Types::Width<decltype( XDOUT8Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT1Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT2Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT3Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT4Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT5Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT6Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT7Function )>() +
                                               HamJet::Types::Width<decltype( X2DOUT8Function )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffd2
//////////////////////////////////////////////////////////////////////////////
struct AnalogInputConfiguration : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAnalogInputConfiguration;

    /// Fields:
    HamJet::Types::PLETypes::AnalogInputFunction MON_IN1Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction MON_IN2Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction MON_IN3Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction MON_IN4Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction XMON_IN1Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction XMON_IN2Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction XMON_IN3Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction XMON_IN4Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction X2MON_IN1Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction X2MON_IN2Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction X2MON_IN3Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction X2MON_IN4Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR1Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR2Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR3Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR4Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR5Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR6Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR7Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR8Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR9Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction SOLENOID_CUR10Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction DIN7Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();
    HamJet::Types::PLETypes::AnalogInputFunction DIN8Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogInputFunction>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AnalogInputConfiguration() = default;

    /// Create a new parameter group filled with the given values
    AnalogInputConfiguration(HamJet::Types::PLETypes::AnalogInputFunction mon_in1function, HamJet::Types::PLETypes::AnalogInputFunction mon_in2function, HamJet::Types::PLETypes::AnalogInputFunction mon_in3function, HamJet::Types::PLETypes::AnalogInputFunction mon_in4function, HamJet::Types::PLETypes::AnalogInputFunction xmon_in1function, HamJet::Types::PLETypes::AnalogInputFunction xmon_in2function, HamJet::Types::PLETypes::AnalogInputFunction xmon_in3function, HamJet::Types::PLETypes::AnalogInputFunction xmon_in4function, HamJet::Types::PLETypes::AnalogInputFunction x2mon_in1function, HamJet::Types::PLETypes::AnalogInputFunction x2mon_in2function, HamJet::Types::PLETypes::AnalogInputFunction x2mon_in3function, HamJet::Types::PLETypes::AnalogInputFunction x2mon_in4function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur1function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur2function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur3function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur4function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur5function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur6function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur7function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur8function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur9function, HamJet::Types::PLETypes::AnalogInputFunction solenoid_cur10function, HamJet::Types::PLETypes::AnalogInputFunction din7function, HamJet::Types::PLETypes::AnalogInputFunction din8function);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 24;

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

    bool operator==(const AnalogInputConfiguration& other) const;

    bool operator!=(const AnalogInputConfiguration& other) const { return !(*this == other); }

};

///
/// ParameterPairs for AnalogInputConfiguration Complex Requests and/or Commands
///
class AnalogInputConfigurationParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = AnalogInputConfiguration;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 1> MON_IN1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 2> MON_IN2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 3> MON_IN3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 4> MON_IN4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 5> XMON_IN1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 6> XMON_IN2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 7> XMON_IN3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 8> XMON_IN4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 9> X2MON_IN1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 10> X2MON_IN2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 11> X2MON_IN3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 12> X2MON_IN4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 13> SOLENOID_CUR1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 14> SOLENOID_CUR2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 15> SOLENOID_CUR3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 16> SOLENOID_CUR4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 17> SOLENOID_CUR5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 18> SOLENOID_CUR6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 19> SOLENOID_CUR7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 20> SOLENOID_CUR8Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 21> SOLENOID_CUR9Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 22> SOLENOID_CUR10Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 23> DIN7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogInputFunction, 24> DIN8Function;

    /// Construct a new AnalogInputConfigurationParameterPairs with no values set
    AnalogInputConfigurationParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( AnalogInputConfiguration& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 24; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( MON_IN1Function )>() +
                                               HamJet::Types::Width<decltype( MON_IN2Function )>() +
                                               HamJet::Types::Width<decltype( MON_IN3Function )>() +
                                               HamJet::Types::Width<decltype( MON_IN4Function )>() +
                                               HamJet::Types::Width<decltype( XMON_IN1Function )>() +
                                               HamJet::Types::Width<decltype( XMON_IN2Function )>() +
                                               HamJet::Types::Width<decltype( XMON_IN3Function )>() +
                                               HamJet::Types::Width<decltype( XMON_IN4Function )>() +
                                               HamJet::Types::Width<decltype( X2MON_IN1Function )>() +
                                               HamJet::Types::Width<decltype( X2MON_IN2Function )>() +
                                               HamJet::Types::Width<decltype( X2MON_IN3Function )>() +
                                               HamJet::Types::Width<decltype( X2MON_IN4Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR1Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR2Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR3Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR4Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR5Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR6Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR7Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR8Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR9Function )>() +
                                               HamJet::Types::Width<decltype( SOLENOID_CUR10Function )>() +
                                               HamJet::Types::Width<decltype( DIN7Function )>() +
                                               HamJet::Types::Width<decltype( DIN8Function )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0x1ffd3
//////////////////////////////////////////////////////////////////////////////
struct AnalogOutputConfiguration : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNAnalogOutputConfiguration;

    /// Fields:
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT1Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT2Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT3Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT4Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT5Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT6Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT7Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT8Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT9Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT10Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT11Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();
    HamJet::Types::PLETypes::AnalogOutputFunction DACOUT12Function = HamJet::Types::Default<HamJet::Types::PLETypes::AnalogOutputFunction>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    AnalogOutputConfiguration() = default;

    /// Create a new parameter group filled with the given values
    AnalogOutputConfiguration(HamJet::Types::PLETypes::AnalogOutputFunction dacout1function, HamJet::Types::PLETypes::AnalogOutputFunction dacout2function, HamJet::Types::PLETypes::AnalogOutputFunction dacout3function, HamJet::Types::PLETypes::AnalogOutputFunction dacout4function, HamJet::Types::PLETypes::AnalogOutputFunction dacout5function, HamJet::Types::PLETypes::AnalogOutputFunction dacout6function, HamJet::Types::PLETypes::AnalogOutputFunction dacout7function, HamJet::Types::PLETypes::AnalogOutputFunction dacout8function, HamJet::Types::PLETypes::AnalogOutputFunction dacout9function, HamJet::Types::PLETypes::AnalogOutputFunction dacout10function, HamJet::Types::PLETypes::AnalogOutputFunction dacout11function, HamJet::Types::PLETypes::AnalogOutputFunction dacout12function);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)6; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return true; }

    static constexpr uint32_t MaxEncodedSize = 12;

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

    bool operator==(const AnalogOutputConfiguration& other) const;

    bool operator!=(const AnalogOutputConfiguration& other) const { return !(*this == other); }

};

///
/// ParameterPairs for AnalogOutputConfiguration Complex Requests and/or Commands
///
class AnalogOutputConfigurationParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = AnalogOutputConfiguration;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 1> DACOUT1Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 2> DACOUT2Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 3> DACOUT3Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 4> DACOUT4Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 5> DACOUT5Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 6> DACOUT6Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 7> DACOUT7Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 8> DACOUT8Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 9> DACOUT9Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 10> DACOUT10Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 11> DACOUT11Function;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::PLETypes::AnalogOutputFunction, 12> DACOUT12Function;

    /// Construct a new AnalogOutputConfigurationParameterPairs with no values set
    AnalogOutputConfigurationParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( AnalogOutputConfiguration& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 12; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( DACOUT1Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT2Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT3Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT4Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT5Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT6Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT7Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT8Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT9Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT10Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT11Function )>() +
                                               HamJet::Types::Width<decltype( DACOUT12Function )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const PLEProtocol::Heartbeat& value )
    {
        if ( !HamJet::Types::IsValid( value.Unit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Node ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.UnitNodeNumber ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.UnitGUID ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Mode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::ElectricMachineFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.Mode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ElectricMachineRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ImpellerLoad ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ElectricMachineIdealPower ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::ElectricMachineDemand& value )
    {
        if ( !HamJet::Types::IsValid( value.Mode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.RPMDemand ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TorqueDemand ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PowerDemand ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::EngineFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.Droop ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LoadPower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LoadPercent ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::BatteryStatus& value )
    {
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
    inline bool IsValid( const PLEProtocol::JetFeedback& value )
    {
        if ( !HamJet::Types::IsValid( value.JetShaftRPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimAxisStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Instance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FeedbackA ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FeedbackB ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ValveACurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ValveBCurrent ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimTransmissionStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.ReverseCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NeutralCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DriveCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        // ReverseFeedback is a built-in type and therefore always valid
        // NeutralFeedback is a built-in type and therefore always valid
        // DriveFeedback is a built-in type and therefore always valid
        // ShaftBrakeEngaged is a built-in type and therefore always valid
        // ShaftBrakeFailed is a built-in type and therefore always valid
        // ShaftBrakeInhibibited is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimEngineStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.RPM ) )
        {
            return false;
        }
        // IgnitionPower is a built-in type and therefore always valid
        // IgnitionStarter is a built-in type and therefore always valid
        // ECUEnabled is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.SelectedThrottle ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ThrottleLocal ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.InputInc ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.InputDec ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimEngineInputsStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.InputmA ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.InputVolts ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.InputFreq ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.InputPWM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Demand ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimBearingStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Level ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Pressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Temperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureVoltage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimJHPUStatus& value )
    {
        if ( !HamJet::Types::IsValid( value.Level ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Pressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Temperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureVoltage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::IdentifyUnit& value )
    {
        // TargetLocation is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::ECUSettings& value )
    {
        // IsEnabled is a built-in type and therefore always valid
        // RPMInterlockOnly is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.MaxShiftRPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::EngineModel& value )
    {
        // AlwaysOn is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.DemandType ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Deadband ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Saturation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.StallRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IdleRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FullRPM ) )
        {
            return false;
        }
        // Tau is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.SlewRateLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LocalSetThrottle ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VoltageThrottleMin ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VoltageThrottleMax ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PWMThrottleMin ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PWMThrottleMax ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FrequencyThrottleMin ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FrequencyThrottleMax ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::GearboxRatios& value )
    {
        if ( !HamJet::Types::IsValid( value.Drive ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Backflush ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::GearboxOverrides& value )
    {
        // RPMSelect is a built-in type and therefore always valid
        // LockGear is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.RPMValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.WindmillRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DriveFeedbackSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NeutralFeedbackSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BackflushFeedbackSelect ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::GearboxDynamics& value )
    {
        if ( !HamJet::Types::IsValid( value.EngageTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DisengageTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FalloutTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MinimumGearboxRPM ) )
        {
            return false;
        }
        // FeedbackMakeBeforeBreak is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.CurrentThreshold ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::AxisCylinderSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.Instance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Stroke ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Area ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SpanVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.OffsetVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DiffABVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PositionFeedbackOverride ) )
        {
            return false;
        }
        // InvertPositionFeedback is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::AxisValveSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.Instance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Deadband ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SaturationBand ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NominalMaxFlow ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NominalPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.NonLinearity ) )
        {
            return false;
        }
        // SolenoidSwap is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::AxisLoadingSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.Instance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LoadingType ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LoadingLeverArm ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LoadingYOffset ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CounterBalancePortRatio ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CounterBalancePressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FlowLimiter ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimJHPUSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.ShaftRatio ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PumpCapacity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MaximumPressure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.AuxPumpFlowRate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ReservoirCapacity ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JHPUOverrides& value )
    {
        if ( !HamJet::Types::IsValid( value.LevelSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelLeak ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOscillationAmplitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOscillationSlewRate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOverrideValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOverrideVoltageValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureOverrideValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureOverrideCurrentValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureOverrideValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureOverrideVoltageValue ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.JetNozzleDiameter ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PumpCapacity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ReservoirCapacity ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ImpellerRating ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetOverrides& value )
    {
        if ( !HamJet::Types::IsValid( value.RPMSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelLeak ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOscillationAmplitude ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOscillationSlewRate ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOverrideValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.LevelOverrideVoltageValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureOverrideValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PressureOverrideVoltageValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureSelect ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureOverrideValue ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.TemperatureOverrideVoltageValue ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::EngineDynamics& value )
    {
        if ( !HamJet::Types::IsValid( value.Droop ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.IdlePower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PeakPower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PeakRPM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::GearboxAuxiliary& value )
    {
        if ( !HamJet::Types::IsValid( value.Device ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Ratio ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EngageTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DisengageTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FalloutTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MinimumGearboxRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CurrentThreshold ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::PowertrainSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.InputShaft ) )
        {
            return false;
        }
        // ShaftBrakeIsFitted is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.ShaftBrakeEngageCurrentThreshold ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShaftBrakeMaximumEngageRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShaftBrakeMaximumHoldRPM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShaftBrakeEngageTime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ShaftBrakeDisengageTime ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::PowertrainOverrides& value )
    {
        if ( !HamJet::Types::IsValid( value.ShaftBrakeStateOverride ) )
        {
            return false;
        }
        // ShaftBrakeInhibit is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::JetSimSettings& value )
    {
        // GearboxFitted is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.AmbientTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.FixedAddress ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::XCPToDanfossECSAdapter& value )
    {
        if ( !HamJet::Types::IsValid( value.ECSScope ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.ESSScope ) )
        {
            return false;
        }
        // UseFlagBasedPGs is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::EthernetInterface& value )
    {
        if ( !HamJet::Types::IsValid( value.UseAutonegotiation ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DuplexMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Speed ) )
        {
            return false;
        }
        // IPAddress is a built-in type and therefore always valid
        // NetworkMask is a built-in type and therefore always valid
        // Gateway is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const PLEProtocol::ElectricalControlSystem& value )
    {
        // IPAddress is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.ModbusTCPPort ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOCFullLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOCLowLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOCLowLowLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.BatteryConnectionMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DCLinkLowVoltageWarningLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DCLinkLowVoltageLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DCLinkHighVoltageWarningLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DCLinkHighVoltageLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DCLinkVoltageRiseTime ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::EnergyStorageSystem& value )
    {
        // IPAddress is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.ModbusTCPPort ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::BasicUnitConfiguration& value )
    {
        if ( !HamJet::Types::IsValid( value.Location ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::DigitalInputConfiguration& value )
    {
        if ( !HamJet::Types::IsValid( value.DIN1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDIN8Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DIN8Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO9Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO10Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO11Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO12Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO13Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO14Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.GPIO15Function ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::DigitalOutputConfiguration& value )
    {
        if ( !HamJet::Types::IsValid( value.DOUT1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DOUT8Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XDOUT8Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2DOUT8Function ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::AnalogInputConfiguration& value )
    {
        if ( !HamJet::Types::IsValid( value.MON_IN1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MON_IN2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MON_IN3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.MON_IN4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XMON_IN1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XMON_IN2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XMON_IN3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.XMON_IN4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2MON_IN1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2MON_IN2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2MON_IN3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.X2MON_IN4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR8Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR9Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.SOLENOID_CUR10Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DIN8Function ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const PLEProtocol::AnalogOutputConfiguration& value )
    {
        if ( !HamJet::Types::IsValid( value.DACOUT1Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT2Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT3Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT4Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT5Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT6Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT7Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT8Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT9Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT10Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT11Function ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.DACOUT12Function ) )
        {
            return false;
        }
        return true;
    }

}

