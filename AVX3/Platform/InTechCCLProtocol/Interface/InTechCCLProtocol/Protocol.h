/// Parameter Group struct declaration for InTech CCL Protocol.
/// Protocol Version = 0.21
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/InTechCCLProtocol/Protocol.h -d ../../Platform/InTechCCLTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "InTechCCLProtocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "InTechCCLTypes/Types.h"

#include "InTechCCLProtocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::InTechCCLProtocol
{
static constexpr const char* Version = "0.21";


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff00
//////////////////////////////////////////////////////////////////////////////
struct CCL_Shutdown : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_Shutdown;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CCLErrorNumber CCL_ErrorNumber = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CCLErrorNumber>();
    HamJet::Types::InTechCCLTypes::EVSEStatus EVSE_StatusCode = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::EVSEStatus>();
    HamJet::Types::InTechCCLTypes::ButtonState CCL_ButtonState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::ButtonState>();
    bool CCL_ShutdownRequest = HamJet::Types::Default<bool>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_Shutdown() = default;

    /// Create a new parameter group filled with the given values
    CCL_Shutdown(HamJet::Types::InTechCCLTypes::CCLErrorNumber ccl_errornumber, HamJet::Types::InTechCCLTypes::EVSEStatus evse_statuscode, HamJet::Types::InTechCCLTypes::ButtonState ccl_buttonstate, bool ccl_shutdownrequest);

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

    bool operator==(const CCL_Shutdown& other) const;

    bool operator!=(const CCL_Shutdown& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff01
//////////////////////////////////////////////////////////////////////////////
struct CCL_ChargingState : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_ChargingState;

    /// Fields:
    HamJet::Types::InTechCCLTypes::WakeupReason CCL_WakeUpReason = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::WakeupReason>();
    HamJet::Types::InTechCCLTypes::LockState CCL_LockState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::LockState>();
    HamJet::Types::InTechCCLTypes::HighVoltageSwitchState CCL_HVSWState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::HighVoltageSwitchState>();
    HamJet::Types::InTechCCLTypes::CCLState CCL_State = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CCLState>();
    HamJet::Types::InTechCCLTypes::CurrentBipolar CCL_TargetCurrent = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentBipolar>();
    HamJet::Types::InTechCCLTypes::ChargingMode CCL_ChargingMode = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::ChargingMode>();
    HamJet::Types::InTechCCLTypes::ChargingProtocol CCL_ActualChargingProtocol = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::ChargingProtocol>();
    HamJet::Types::InTechCCLTypes::ResistanceShort CCL_ProximityPinResistor = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::ResistanceShort>();
    HamJet::Types::InTechCCLTypes::AggregatedSwitchStateFeedback CCL_HVSWAllClosedFbk = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::AggregatedSwitchStateFeedback>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_ChargingState() = default;

    /// Create a new parameter group filled with the given values
    CCL_ChargingState(HamJet::Types::InTechCCLTypes::WakeupReason ccl_wakeupreason, HamJet::Types::InTechCCLTypes::LockState ccl_lockstate, HamJet::Types::InTechCCLTypes::HighVoltageSwitchState ccl_hvswstate, HamJet::Types::InTechCCLTypes::CCLState ccl_state, HamJet::Types::InTechCCLTypes::CurrentBipolar ccl_targetcurrent, HamJet::Types::InTechCCLTypes::ChargingMode ccl_chargingmode, HamJet::Types::InTechCCLTypes::ChargingProtocol ccl_actualchargingprotocol, HamJet::Types::InTechCCLTypes::ResistanceShort ccl_proximitypinresistor, HamJet::Types::InTechCCLTypes::AggregatedSwitchStateFeedback ccl_hvswallclosedfbk);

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

    bool operator==(const CCL_ChargingState& other) const;

    bool operator!=(const CCL_ChargingState& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff02
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEChargingValues_1 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEChargingValues_1;

    /// Fields:
    HamJet::Types::InTechCCLTypes::BatteryEnergy EVSE_EnergyToBeDelivered = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergy>();
    HamJet::Types::InTechCCLTypes::CurrentVeryLowShort EVSE_PeakCurrentRipple = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentVeryLowShort>();
    HamJet::Types::InTechCCLTypes::CurrentVeryLowShort EVSE_CurrentRegTolerance = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentVeryLowShort>();
    HamJet::Types::InTechCCLTypes::EVSEState EVSE_State = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::EVSEState>();
    bool EVSE_PowerLimitAchieved = HamJet::Types::Default<bool>();
    bool EVSE_CurrentLimitAchieved = HamJet::Types::Default<bool>();
    bool EVSE_VoltageLimitAchieved = HamJet::Types::Default<bool>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEChargingValues_1() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEChargingValues_1(HamJet::Types::InTechCCLTypes::BatteryEnergy evse_energytobedelivered, HamJet::Types::InTechCCLTypes::CurrentVeryLowShort evse_peakcurrentripple, HamJet::Types::InTechCCLTypes::CurrentVeryLowShort evse_currentregtolerance, HamJet::Types::InTechCCLTypes::EVSEState evse_state, bool evse_powerlimitachieved, bool evse_currentlimitachieved, bool evse_voltagelimitachieved);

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

    bool operator==(const CCL_EVSEChargingValues_1& other) const;

    bool operator!=(const CCL_EVSEChargingValues_1& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff03
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEMaxLimits : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEMaxLimits;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CurrentHigh EVSE_MaximumCurrentLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentHigh>();
    HamJet::Types::InTechCCLTypes::Voltage EVSE_MaximumVoltageLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MaximumPowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::RampRate EVSE_PowerRampLimitation = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::RampRate>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEMaxLimits() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEMaxLimits(HamJet::Types::InTechCCLTypes::CurrentHigh evse_maximumcurrentlimit, HamJet::Types::InTechCCLTypes::Voltage evse_maximumvoltagelimit, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumpowerlimit, HamJet::Types::InTechCCLTypes::RampRate evse_powerramplimitation);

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

    bool operator==(const CCL_EVSEMaxLimits& other) const;

    bool operator!=(const CCL_EVSEMaxLimits& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff04
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEMinLimits : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEMinLimits;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CurrentBipolar EVSE_MinimumCurrentLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentBipolar>();
    HamJet::Types::InTechCCLTypes::Voltage EVSE_MinimumVoltageLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEMinLimits() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEMinLimits(HamJet::Types::InTechCCLTypes::CurrentBipolar evse_minimumcurrentlimit, HamJet::Types::InTechCCLTypes::Voltage evse_minimumvoltagelimit);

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

    bool operator==(const CCL_EVSEMinLimits& other) const;

    bool operator!=(const CCL_EVSEMinLimits& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff05
//////////////////////////////////////////////////////////////////////////////
struct CCL_VersionInformation : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_VersionInformation;

    /// Fields:
    uint8_t CCL_HWVersion = HamJet::Types::Default<uint8_t>();
    uint8_t CCL_CANVersion = HamJet::Types::Default<uint8_t>();
    uint8_t CCL_SWMajorVersion = HamJet::Types::Default<uint8_t>();
    uint8_t CCL_SWBuildVersion = HamJet::Types::Default<uint8_t>();
    uint8_t CCL_SWMinorVersion = HamJet::Types::Default<uint8_t>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_VersionInformation() = default;

    /// Create a new parameter group filled with the given values
    CCL_VersionInformation(uint8_t ccl_hwversion, uint8_t ccl_canversion, uint8_t ccl_swmajorversion, uint8_t ccl_swbuildversion, uint8_t ccl_swminorversion);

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

    bool operator==(const CCL_VersionInformation& other) const;

    bool operator!=(const CCL_VersionInformation& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff06
//////////////////////////////////////////////////////////////////////////////
struct CCL_SafePlugStates : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_SafePlugStates;

    /// Fields:
    uint8_t CCL_CRC = HamJet::Types::Default<uint8_t>();
    HamJet::Types::InTechCCLTypes::CounterShort CCL_SequenceCounter = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CounterShort>();
    HamJet::Types::InTechCCLTypes::SwitchStateDemand CCL_HVSW1StateRequest = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SwitchStateDemand>();
    HamJet::Types::InTechCCLTypes::SwitchStateDemand CCL_HVSW2StateRequest = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SwitchStateDemand>();
    HamJet::Types::InTechCCLTypes::PlugState CCL_PlugState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PlugState>();
    HamJet::Types::InTechCCLTypes::SwitchStateFeedback CCL_IL1State = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>();
    HamJet::Types::InTechCCLTypes::SwitchStateFeedback CCL_IL2State = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>();
    bool CCL_EmergencyShutdown = HamJet::Types::Default<bool>();
    HamJet::Types::InTechCCLTypes::Discrete CCL_DeactivateEVIsoMeasurement = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Discrete>();
    HamJet::Types::InTechCCLTypes::CCSPlugType CCL_SafeProximityPinState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CCSPlugType>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_SafePlugStates() = default;

    /// Create a new parameter group filled with the given values
    CCL_SafePlugStates(uint8_t ccl_crc, HamJet::Types::InTechCCLTypes::CounterShort ccl_sequencecounter, HamJet::Types::InTechCCLTypes::SwitchStateDemand ccl_hvsw1staterequest, HamJet::Types::InTechCCLTypes::SwitchStateDemand ccl_hvsw2staterequest, HamJet::Types::InTechCCLTypes::PlugState ccl_plugstate, HamJet::Types::InTechCCLTypes::SwitchStateFeedback ccl_il1state, HamJet::Types::InTechCCLTypes::SwitchStateFeedback ccl_il2state, bool ccl_emergencyshutdown, HamJet::Types::InTechCCLTypes::Discrete ccl_deactivateevisomeasurement, HamJet::Types::InTechCCLTypes::CCSPlugType ccl_safeproximitypinstate);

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

    bool operator==(const CCL_SafePlugStates& other) const;

    bool operator!=(const CCL_SafePlugStates& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff07
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEChargingValues_2 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEChargingValues_2;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CurrentBipolar EVSE_PresentCurrent = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentBipolar>();
    HamJet::Types::InTechCCLTypes::Voltage EVSE_PresentVoltage = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEChargingValues_2() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEChargingValues_2(HamJet::Types::InTechCCLTypes::CurrentBipolar evse_presentcurrent, HamJet::Types::InTechCCLTypes::Voltage evse_presentvoltage);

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

    bool operator==(const CCL_EVSEChargingValues_2& other) const;

    bool operator!=(const CCL_EVSEChargingValues_2& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the base variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_EVSEID_Mux'.
//  This PG should not be sent directly.: 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID(HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber evse_evseid_mux);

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

    bool operator==(const CCL_EVSEID& other) const;

    bool operator!=(const CCL_EVSEID& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '1' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID_1 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID_1;

    /// Fields:
    HamJet::Types::InTechCCLTypes::IDSegment EVSE_EVSEID1 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber::EVSEID1;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID_1() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID_1(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid1);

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

    bool operator==(const CCL_EVSEID_1& other) const;

    bool operator!=(const CCL_EVSEID_1& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '2' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID_2 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID_2;

    /// Fields:
    HamJet::Types::InTechCCLTypes::IDSegment EVSE_EVSEID2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber::EVSEID2;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID_2() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID_2(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid2);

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

    bool operator==(const CCL_EVSEID_2& other) const;

    bool operator!=(const CCL_EVSEID_2& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '3' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID_3 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID_3;

    /// Fields:
    HamJet::Types::InTechCCLTypes::IDSegment EVSE_EVSEID3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber::EVSEID3;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID_3() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID_3(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid3);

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

    bool operator==(const CCL_EVSEID_3& other) const;

    bool operator!=(const CCL_EVSEID_3& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '4' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID_4 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID_4;

    /// Fields:
    HamJet::Types::InTechCCLTypes::IDSegment EVSE_EVSEID4 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber::EVSEID4;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID_4() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID_4(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid4);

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

    bool operator==(const CCL_EVSEID_4& other) const;

    bool operator!=(const CCL_EVSEID_4& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '5' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID_5 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID_5;

    /// Fields:
    HamJet::Types::InTechCCLTypes::IDSegment EVSE_EVSEID5 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber::EVSEID5;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID_5() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID_5(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid5);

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

    bool operator==(const CCL_EVSEID_5& other) const;

    bool operator!=(const CCL_EVSEID_5& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '6' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEID_6 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEID_6;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEFinalIDSegmentTruncated EVSE_EVSEID6 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::EVSEFinalIDSegmentTruncated>();
    HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber::EVSEID6;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEID_6() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEID_6(HamJet::Types::InTechCCLTypes::EVSEFinalIDSegmentTruncated evse_evseid6);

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

    bool operator==(const CCL_EVSEID_6& other) const;

    bool operator!=(const CCL_EVSEID_6& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff09
//////////////////////////////////////////////////////////////////////////////
struct CCL_Temperature : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_Temperature;

    /// Fields:
    HamJet::Types::InTechCCLTypes::Temperature CCL_InletDCTemperature = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Temperature>();
    HamJet::Types::InTechCCLTypes::Temperature CCL_InletPT1Temperature = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Temperature>();
    HamJet::Types::InTechCCLTypes::Temperature CCL_InletPT2Temperature = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Temperature>();
    HamJet::Types::InTechCCLTypes::Temperature CCL_AuxiliaryTemperature = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Temperature>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_Temperature() = default;

    /// Create a new parameter group filled with the given values
    CCL_Temperature(HamJet::Types::InTechCCLTypes::Temperature ccl_inletdctemperature, HamJet::Types::InTechCCLTypes::Temperature ccl_inletpt1temperature, HamJet::Types::InTechCCLTypes::Temperature ccl_inletpt2temperature, HamJet::Types::InTechCCLTypes::Temperature ccl_auxiliarytemperature);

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

    bool operator==(const CCL_Temperature& other) const;

    bool operator!=(const CCL_Temperature& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff0a
//////////////////////////////////////////////////////////////////////////////
struct CCL_External_AC : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_External_AC;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CCSPlugType CCL_ProximityPinState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CCSPlugType>();
    HamJet::Types::InTechCCLTypes::ControlPilotState CCL_ControlPilotState = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::ControlPilotState>();
    bool CCL_ACChargingPossible = HamJet::Types::Default<bool>();
    HamJet::Types::InTechCCLTypes::DutyCycle CCL_ControlPilotDutyCycle = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::DutyCycle>();
    HamJet::Types::InTechCCLTypes::Temperature CCL_InletACTemperature = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Temperature>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_External_AC() = default;

    /// Create a new parameter group filled with the given values
    CCL_External_AC(HamJet::Types::InTechCCLTypes::CCSPlugType ccl_proximitypinstate, HamJet::Types::InTechCCLTypes::ControlPilotState ccl_controlpilotstate, bool ccl_acchargingpossible, HamJet::Types::InTechCCLTypes::DutyCycle ccl_controlpilotdutycycle, HamJet::Types::InTechCCLTypes::Temperature ccl_inletactemperature);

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

    bool operator==(const CCL_External_AC& other) const;

    bool operator!=(const CCL_External_AC& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the base variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_ACDCPower_Mux'.
//  This PG should not be sent directly.: 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower(HamJet::Types::InTechCCLTypes::EVSEACDCParameterID evse_acdcpower_mux);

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

    bool operator==(const CCL_EVSEAcDcPower& other) const;

    bool operator!=(const CCL_EVSEAcDcPower& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'DC Max Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_DCMaxDischargeValues : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_DCMaxDischargeValues;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::DCMaxDischargeValues;
    HamJet::Types::InTechCCLTypes::CurrentDischarge EVSE_MaximumDischargeCurrentLim = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentDischarge>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MaximumDischargePowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_DCMaxDischargeValues() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_DCMaxDischargeValues(HamJet::Types::InTechCCLTypes::CurrentDischarge evse_maximumdischargecurrentlim, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumdischargepowerlimit);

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

    bool operator==(const CCL_EVSEAcDcPower_DCMaxDischargeValues& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_DCMaxDischargeValues& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'DC Min Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_DCMinDischargeValues : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_DCMinDischargeValues;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::DCMinDischargeValues;
    HamJet::Types::InTechCCLTypes::CurrentDischarge EVSE_MinimumDischargeCurrentLim = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentDischarge>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MinimumDischargePowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_DCMinDischargeValues() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_DCMinDischargeValues(HamJet::Types::InTechCCLTypes::CurrentDischarge evse_minimumdischargecurrentlim, HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumdischargepowerlimit);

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

    bool operator==(const CCL_EVSEAcDcPower_DCMinDischargeValues& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_DCMinDischargeValues& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC/DC MinChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_ACDCMinChargePower : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_ACDCMinChargePower;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::ACDCMinChargePower;
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MinimumChargePowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MinimumChargePowerLimit_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MinimumChargePowerLimit_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_ACDCMinChargePower() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_ACDCMinChargePower(HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumchargepowerlimit, HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumchargepowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumchargepowerlimit_l3);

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

    bool operator==(const CCL_EVSEAcDcPower_ACDCMinChargePower& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_ACDCMinChargePower& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC Max ChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_ACMaxChargePower : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_ACMaxChargePower;

    /// Fields:
    HamJet::Types::InTechCCLTypes::Frequency EVSE_NominalFrequency = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Frequency>();
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::ACMaxChargePower;
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MaximumChargePowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MaximumChargePowerLimit_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh EVSE_MaximumChargePowerLimit_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_ACMaxChargePower() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_ACMaxChargePower(HamJet::Types::InTechCCLTypes::Frequency evse_nominalfrequency, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumchargepowerlimit, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumchargepowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumchargepowerlimit_l3);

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

    bool operator==(const CCL_EVSEAcDcPower_ACMaxChargePower& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_ACMaxChargePower& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC PresentActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_ACPresentActivePower : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_ACPresentActivePower;

    /// Fields:
    HamJet::Types::InTechCCLTypes::PowerShortish EVSE_MaximumPowerAsymmetryLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerShortish>();
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::ACPresentActivePower;
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_PresentActivePower = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_PresentActivePower_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_PresentActivePower_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_ACPresentActivePower() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_ACPresentActivePower(HamJet::Types::InTechCCLTypes::PowerShortish evse_maximumpowerasymmetrylimit, HamJet::Types::InTechCCLTypes::PowerBipolar evse_presentactivepower, HamJet::Types::InTechCCLTypes::PowerBipolar evse_presentactivepower_l2, HamJet::Types::InTechCCLTypes::PowerBipolar evse_presentactivepower_l3);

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

    bool operator==(const CCL_EVSEAcDcPower_ACPresentActivePower& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_ACPresentActivePower& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC TargetActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_ACTargetActivePower : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_ACTargetActivePower;

    /// Fields:
    HamJet::Types::InTechCCLTypes::Frequency EVSE_TargetFrequency = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Frequency>();
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::ACTargetActivePower;
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_TargetActivePower = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_TargetActivePower_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_TargetActivePower_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_ACTargetActivePower() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_ACTargetActivePower(HamJet::Types::InTechCCLTypes::Frequency evse_targetfrequency, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetactivepower, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetactivepower_l2, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetactivepower_l3);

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

    bool operator==(const CCL_EVSEAcDcPower_ACTargetActivePower& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_ACTargetActivePower& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC TargetReactivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////
struct CCL_EVSEAcDcPower_ACTargetReactivePower : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_EVSEAcDcPower_ACTargetReactivePower;

    /// Fields:
    HamJet::Types::InTechCCLTypes::EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet::Types::InTechCCLTypes::EVSEACDCParameterID::ACTargetReactivePower;
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_TargetReactivePower = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_TargetReactivePower_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();
    HamJet::Types::InTechCCLTypes::PowerBipolar EVSE_TargetReactivePower_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_EVSEAcDcPower_ACTargetReactivePower() = default;

    /// Create a new parameter group filled with the given values
    CCL_EVSEAcDcPower_ACTargetReactivePower(HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetreactivepower, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetreactivepower_l2, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetreactivepower_l3);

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

    bool operator==(const CCL_EVSEAcDcPower_ACTargetReactivePower& other) const;

    bool operator!=(const CCL_EVSEAcDcPower_ACTargetReactivePower& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff0c
//////////////////////////////////////////////////////////////////////////////
struct CCL_Vdv261 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_Vdv261;

    /// Fields:
    HamJet::Types::InTechCCLTypes::TimeInterval EVSE_VDV261_Driveoff = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TimeInterval>();
    HamJet::Types::InTechCCLTypes::EVSEPrecondition EVSE_VDV261_Prec_Dsrd = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::EVSEPrecondition>();
    HamJet::Types::InTechCCLTypes::AirConditioningPrecondition EVSE_VDV261_Prec_Hvac = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::AirConditioningPrecondition>();
    HamJet::Types::InTechCCLTypes::TemperatureAmbient EVSE_VDV261_Ambienttemp = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TemperatureAmbient>();

    //Extension fields: The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_Vdv261() = default;

    /// Create a new parameter group filled with the given values
    CCL_Vdv261(HamJet::Types::InTechCCLTypes::TimeInterval evse_vdv261_driveoff, HamJet::Types::InTechCCLTypes::EVSEPrecondition evse_vdv261_prec_dsrd, HamJet::Types::InTechCCLTypes::AirConditioningPrecondition evse_vdv261_prec_hvac, HamJet::Types::InTechCCLTypes::TemperatureAmbient evse_vdv261_ambienttemp);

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

    bool operator==(const CCL_Vdv261& other) const;

    bool operator!=(const CCL_Vdv261& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff0d
//////////////////////////////////////////////////////////////////////////////
struct CCL_TemperatureResistors : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_TemperatureResistors;

    /// Fields:
    HamJet::Types::InTechCCLTypes::Resistance CCL_Pt1Resistor = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Resistance>();
    HamJet::Types::InTechCCLTypes::Resistance CCL_Pt2Resistor = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Resistance>();
    HamJet::Types::InTechCCLTypes::Resistance CCL_Pt3Resistor = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Resistance>();
    HamJet::Types::InTechCCLTypes::Resistance CCL_Pt4Resistor = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Resistance>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_TemperatureResistors() = default;

    /// Create a new parameter group filled with the given values
    CCL_TemperatureResistors(HamJet::Types::InTechCCLTypes::Resistance ccl_pt1resistor, HamJet::Types::InTechCCLTypes::Resistance ccl_pt2resistor, HamJet::Types::InTechCCLTypes::Resistance ccl_pt3resistor, HamJet::Types::InTechCCLTypes::Resistance ccl_pt4resistor);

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

    bool operator==(const CCL_TemperatureResistors& other) const;

    bool operator!=(const CCL_TemperatureResistors& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff10
//////////////////////////////////////////////////////////////////////////////
struct VCU_ChargingValues : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_ChargingValues;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CurrentBipolar VCU_EVTargetCurrent = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentBipolar>();
    HamJet::Types::InTechCCLTypes::Voltage VCU_EVTargetVoltage = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();
    HamJet::Types::InTechCCLTypes::StateOfCharge VCU_EVSOC = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::StateOfCharge>();
    HamJet::Types::InTechCCLTypes::VCUErrorNumber VCU_EVError = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::VCUErrorNumber>();
    HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar VCU_EVEnergyRequest = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_ChargingValues() = default;

    /// Create a new parameter group filled with the given values
    VCU_ChargingValues(HamJet::Types::InTechCCLTypes::CurrentBipolar vcu_evtargetcurrent, HamJet::Types::InTechCCLTypes::Voltage vcu_evtargetvoltage, HamJet::Types::InTechCCLTypes::StateOfCharge vcu_evsoc, HamJet::Types::InTechCCLTypes::VCUErrorNumber vcu_everror, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar vcu_evenergyrequest);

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

    bool operator==(const VCU_ChargingValues& other) const;

    bool operator!=(const VCU_ChargingValues& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff11
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitsSettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitsSettings;

    /// Fields:
    HamJet::Types::InTechCCLTypes::CurrentHigh VCU_EVMaximumCurrentLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMaximumPowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::Voltage VCU_EVMaximumVoltageLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();
    HamJet::Types::InTechCCLTypes::BatteryEnergy VCU_EVEnergyCapacity = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergy>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitsSettings() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitsSettings(HamJet::Types::InTechCCLTypes::CurrentHigh vcu_evmaximumcurrentlimit, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumpowerlimit, HamJet::Types::InTechCCLTypes::Voltage vcu_evmaximumvoltagelimit, HamJet::Types::InTechCCLTypes::BatteryEnergy vcu_evenergycapacity);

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

    bool operator==(const VCU_LimitsSettings& other) const;

    bool operator!=(const VCU_LimitsSettings& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff12
//////////////////////////////////////////////////////////////////////////////
struct VCU_ChargingPermission : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_ChargingPermission;

    /// Fields:
    bool VCU_LockPermission = HamJet::Types::Default<bool>();
    bool VCU_UnlockPermission = HamJet::Types::Default<bool>();
    bool VCU_HVReady = HamJet::Types::Default<bool>();
    bool VCU_ChargePermission = HamJet::Types::Default<bool>();
    HamJet::Types::InTechCCLTypes::RestartSignal VCU_RestartChargingCycle = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::RestartSignal>();
    bool VCU_PauseRequest = HamJet::Types::Default<bool>();
    bool VCU_Renegotiation = HamJet::Types::Default<bool>();
    HamJet::Types::InTechCCLTypes::SleepRequest VCU_SleepRequest = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SleepRequest>();
    HamJet::Types::InTechCCLTypes::SilentRequest VCU_SilentRequest = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SilentRequest>();
    HamJet::Types::InTechCCLTypes::FakeDisconnectDemand VCU_FakeDisconnect = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::FakeDisconnectDemand>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_ChargingPermission() = default;

    /// Create a new parameter group filled with the given values
    VCU_ChargingPermission(bool vcu_lockpermission, bool vcu_unlockpermission, bool vcu_hvready, bool vcu_chargepermission, HamJet::Types::InTechCCLTypes::RestartSignal vcu_restartchargingcycle, bool vcu_pauserequest, bool vcu_renegotiation, HamJet::Types::InTechCCLTypes::SleepRequest vcu_sleeprequest, HamJet::Types::InTechCCLTypes::SilentRequest vcu_silentrequest, HamJet::Types::InTechCCLTypes::FakeDisconnectDemand vcu_fakedisconnect);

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

    bool operator==(const VCU_ChargingPermission& other) const;

    bool operator!=(const VCU_ChargingPermission& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff13
//////////////////////////////////////////////////////////////////////////////
struct VCU_EVEnergyOfferSchedule : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_EVEnergyOfferSchedule;

    /// Fields:
    HamJet::Types::InTechCCLTypes::TimeIntervalLong VCU_EVPowerScheduleDuration = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TimeIntervalLong>();
    HamJet::Types::InTechCCLTypes::PowerScheduleIndex VCU_EVPowerScheduleIndex = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerScheduleIndex>();
    HamJet::Types::InTechCCLTypes::PowerBipolar VCU_EVPowerSchedulePower = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerBipolar>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_EVEnergyOfferSchedule() = default;

    /// Create a new parameter group filled with the given values
    VCU_EVEnergyOfferSchedule(HamJet::Types::InTechCCLTypes::TimeIntervalLong vcu_evpowerscheduleduration, HamJet::Types::InTechCCLTypes::PowerScheduleIndex vcu_evpowerscheduleindex, HamJet::Types::InTechCCLTypes::PowerBipolar vcu_evpowerschedulepower);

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

    bool operator==(const VCU_EVEnergyOfferSchedule& other) const;

    bool operator!=(const VCU_EVEnergyOfferSchedule& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff14
//////////////////////////////////////////////////////////////////////////////
struct VCU_StateOfCharge : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_StateOfCharge;

    /// Fields:
    HamJet::Types::InTechCCLTypes::TimeIntervalLongish VCU_EVRemainingTimeToBulkSoC = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TimeIntervalLongish>();
    HamJet::Types::InTechCCLTypes::Discrete VCU_EVCabinConditioning = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Discrete>();
    HamJet::Types::InTechCCLTypes::Discrete VCU_EVRESSConditioning = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Discrete>();
    HamJet::Types::InTechCCLTypes::StateOfCharge VCU_EVBulkSOC = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::StateOfCharge>();
    HamJet::Types::InTechCCLTypes::TimeIntervalLongish VCU_EVRemainingTimeToFullSoC = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TimeIntervalLongish>();
    HamJet::Types::InTechCCLTypes::Discrete VCU_EVBulkChargingComplete = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Discrete>();
    HamJet::Types::InTechCCLTypes::StateOfCharge VCU_EVFullSOC = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::StateOfCharge>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_StateOfCharge() = default;

    /// Create a new parameter group filled with the given values
    VCU_StateOfCharge(HamJet::Types::InTechCCLTypes::TimeIntervalLongish vcu_evremainingtimetobulksoc, HamJet::Types::InTechCCLTypes::Discrete vcu_evcabinconditioning, HamJet::Types::InTechCCLTypes::Discrete vcu_evressconditioning, HamJet::Types::InTechCCLTypes::StateOfCharge vcu_evbulksoc, HamJet::Types::InTechCCLTypes::TimeIntervalLongish vcu_evremainingtimetofullsoc, HamJet::Types::InTechCCLTypes::Discrete vcu_evbulkchargingcomplete, HamJet::Types::InTechCCLTypes::StateOfCharge vcu_evfullsoc);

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

    bool operator==(const VCU_StateOfCharge& other) const;

    bool operator!=(const VCU_StateOfCharge& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff15
//////////////////////////////////////////////////////////////////////////////
struct VCU_SafeSignals : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_SafeSignals;

    /// Fields:
    uint8_t VCU_CRC = HamJet::Types::Default<uint8_t>();
    HamJet::Types::InTechCCLTypes::CounterShort VCU_SequenceCounter = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CounterShort>();
    HamJet::Types::InTechCCLTypes::SwitchStateFeedback VCU_HVSW1State = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>();
    HamJet::Types::InTechCCLTypes::SwitchStateFeedback VCU_HVSW2State = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>();
    HamJet::Types::InTechCCLTypes::Voltage VCU_VehicleVoltage = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();
    HamJet::Types::InTechCCLTypes::Voltage VCU_InletVoltage = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Voltage>();
    bool VCU_EmergencySeparation = HamJet::Types::Default<bool>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_SafeSignals() = default;

    /// Create a new parameter group filled with the given values
    VCU_SafeSignals(uint8_t vcu_crc, HamJet::Types::InTechCCLTypes::CounterShort vcu_sequencecounter, HamJet::Types::InTechCCLTypes::SwitchStateFeedback vcu_hvsw1state, HamJet::Types::InTechCCLTypes::SwitchStateFeedback vcu_hvsw2state, HamJet::Types::InTechCCLTypes::Voltage vcu_vehiclevoltage, HamJet::Types::InTechCCLTypes::Voltage vcu_inletvoltage, bool vcu_emergencyseparation);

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

    bool operator==(const VCU_SafeSignals& other) const;

    bool operator!=(const VCU_SafeSignals& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff16
//////////////////////////////////////////////////////////////////////////////
struct VCU_LEDControl : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LEDControl;

    /// Fields:
    HamJet::Types::InTechCCLTypes::LEDBrightness VCU_LED1PWM = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::LEDBrightness>();
    HamJet::Types::InTechCCLTypes::LEDBrightness VCU_LED2PWM = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::LEDBrightness>();
    HamJet::Types::InTechCCLTypes::LEDBrightness VCU_LED3PWM = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::LEDBrightness>();
    HamJet::Types::InTechCCLTypes::LEDBrightness VCU_LED4PWM = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::LEDBrightness>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LEDControl() = default;

    /// Create a new parameter group filled with the given values
    VCU_LEDControl(HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led1pwm, HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led2pwm, HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led3pwm, HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led4pwm);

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

    bool operator==(const VCU_LEDControl& other) const;

    bool operator!=(const VCU_LEDControl& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff17
//////////////////////////////////////////////////////////////////////////////
struct VCU_EVCCID : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_EVCCID;

    /// Fields:
    uint64_t VCU_EVCCIDField = HamJet::Types::Default<uint64_t>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_EVCCID() = default;

    /// Create a new parameter group filled with the given values
    VCU_EVCCID(uint64_t vcu_evccidfield);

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

    bool operator==(const VCU_EVCCID& other) const;

    bool operator!=(const VCU_EVCCID& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the base variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  When received, the actual variant must be determined using the multiplex discriminant field 'VCU_VDV261_Mux'.
//  This PG should not be sent directly.: 0xff18
//////////////////////////////////////////////////////////////////////////////
struct VCU_Vdv261 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_Vdv261;

    /// Fields:
    HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_Vdv261() = default;

    /// Create a new parameter group filled with the given values
    VCU_Vdv261(HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID vcu_vdv261_mux);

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

    bool operator==(const VCU_Vdv261& other) const;

    bool operator!=(const VCU_Vdv261& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '0' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////
struct VCU_Vdv261_0 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_Vdv261_0;

    /// Fields:
    HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo0;
    HamJet::Types::InTechCCLTypes::IDSegment VCU_VDV261_Vin0 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_Vdv261_0() = default;

    /// Create a new parameter group filled with the given values
    VCU_Vdv261_0(HamJet::Types::InTechCCLTypes::IDSegment vcu_vdv261_vin0);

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

    bool operator==(const VCU_Vdv261_0& other) const;

    bool operator!=(const VCU_Vdv261_0& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '1' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////
struct VCU_Vdv261_1 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_Vdv261_1;

    /// Fields:
    HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo1;
    HamJet::Types::InTechCCLTypes::IDSegment VCU_VDV261_Vin1 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::IDSegment>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_Vdv261_1() = default;

    /// Create a new parameter group filled with the given values
    VCU_Vdv261_1(HamJet::Types::InTechCCLTypes::IDSegment vcu_vdv261_vin1);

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

    bool operator==(const VCU_Vdv261_1& other) const;

    bool operator!=(const VCU_Vdv261_1& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '2' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////
struct VCU_Vdv261_2 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_Vdv261_2;

    /// Fields:
    HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo2;
    HamJet::Types::InTechCCLTypes::VDC261FinalIDSegmentTruncated VCU_VDV261_Vin2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::VDC261FinalIDSegmentTruncated>();
    HamJet::Types::InTechCCLTypes::DistanceOdometer VCU_VDV261_Odo = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::DistanceOdometer>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_Vdv261_2() = default;

    /// Create a new parameter group filled with the given values
    VCU_Vdv261_2(HamJet::Types::InTechCCLTypes::VDC261FinalIDSegmentTruncated vcu_vdv261_vin2, HamJet::Types::InTechCCLTypes::DistanceOdometer vcu_vdv261_odo);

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

    bool operator==(const VCU_Vdv261_2& other) const;

    bool operator!=(const VCU_Vdv261_2& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '3' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////
struct VCU_Vdv261_3 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_Vdv261_3;

    /// Fields:
    HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo3;
    HamJet::Types::InTechCCLTypes::TimeIntervalShort VCU_VDV261_Prec_Reqtime = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TimeIntervalShort>();
    HamJet::Types::InTechCCLTypes::TimeIntervalShort VCU_VDV261_Bat_Reqtime = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::TimeIntervalShort>();
    HamJet::Types::InTechCCLTypes::VDV261ChargeState VCU_VDV261_Chrg_Stat = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::VDV261ChargeState>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_Vdv261_3() = default;

    /// Create a new parameter group filled with the given values
    VCU_Vdv261_3(HamJet::Types::InTechCCLTypes::TimeIntervalShort vcu_vdv261_prec_reqtime, HamJet::Types::InTechCCLTypes::TimeIntervalShort vcu_vdv261_bat_reqtime, HamJet::Types::InTechCCLTypes::VDV261ChargeState vcu_vdv261_chrg_stat);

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

    bool operator==(const VCU_Vdv261_3& other) const;

    bool operator!=(const VCU_Vdv261_3& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '4' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////
struct VCU_Vdv261_4 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_Vdv261_4;

    /// Fields:
    HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo4;
    HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse VCU_VDV261_Prec_Eamount = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse>();
    HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse VCU_VDV261_Bat_Eamount = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_Vdv261_4() = default;

    /// Create a new parameter group filled with the given values
    VCU_Vdv261_4(HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse vcu_vdv261_prec_eamount, HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse vcu_vdv261_bat_eamount);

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

    bool operator==(const VCU_Vdv261_4& other) const;

    bool operator!=(const VCU_Vdv261_4& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the base variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  When received, the actual variant must be determined using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux'.
//  This PG should not be sent directly.: 0xff19
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitSettings_ISO20 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitSettings_ISO20;

    /// Fields:
    HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitSettings_ISO20() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitSettings_ISO20(HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID vcu_limitsettings_iso20_mux);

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

    bool operator==(const VCU_LimitSettings_ISO20& other) const;

    bool operator!=(const VCU_LimitSettings_ISO20& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '0' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitSettings_ISO20_0 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitSettings_ISO20_0;

    /// Fields:
    HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x0;
    HamJet::Types::InTechCCLTypes::CurrentHigh VCU_EVMinimumDischargeCurrentLim = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMaximumDischargePowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMinimumDischargePowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitSettings_ISO20_0() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitSettings_ISO20_0(HamJet::Types::InTechCCLTypes::CurrentHigh vcu_evminimumdischargecurrentlim, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumdischargepowerlimit, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumdischargepowerlimit);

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

    bool operator==(const VCU_LimitSettings_ISO20_0& other) const;

    bool operator!=(const VCU_LimitSettings_ISO20_0& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '1' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitSettings_ISO20_1 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitSettings_ISO20_1;

    /// Fields:
    HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x1;
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMaximumPowerLimit_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMaximumPowerLimit_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish VCU_EVMaximumV2XEnergyRequestLim = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitSettings_ISO20_1() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitSettings_ISO20_1(HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumpowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumpowerlimit_l3, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish vcu_evmaximumv2xenergyrequestlim);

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

    bool operator==(const VCU_LimitSettings_ISO20_1& other) const;

    bool operator!=(const VCU_LimitSettings_ISO20_1& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '2' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitSettings_ISO20_2 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitSettings_ISO20_2;

    /// Fields:
    HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x2;
    HamJet::Types::InTechCCLTypes::VoltageReducedRange VCU_EVMinimumVoltageLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::VoltageReducedRange>();
    HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar VCU_EVMinimumEnergyRequestLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar>();
    HamJet::Types::InTechCCLTypes::Current VCU_EVMinimumCurrentLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Current>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitSettings_ISO20_2() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitSettings_ISO20_2(HamJet::Types::InTechCCLTypes::VoltageReducedRange vcu_evminimumvoltagelimit, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar vcu_evminimumenergyrequestlimit, HamJet::Types::InTechCCLTypes::Current vcu_evminimumcurrentlimit);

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

    bool operator==(const VCU_LimitSettings_ISO20_2& other) const;

    bool operator!=(const VCU_LimitSettings_ISO20_2& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '3' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitSettings_ISO20_3 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitSettings_ISO20_3;

    /// Fields:
    HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x3;
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMinimumPowerLimit_L3 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMinimumPowerLimit_L2 = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();
    HamJet::Types::InTechCCLTypes::PowerHigh VCU_EVMinimumPowerLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::PowerHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitSettings_ISO20_3() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitSettings_ISO20_3(HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumpowerlimit_l3, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumpowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumpowerlimit);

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

    bool operator==(const VCU_LimitSettings_ISO20_3& other) const;

    bool operator!=(const VCU_LimitSettings_ISO20_3& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '4' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////
struct VCU_LimitSettings_ISO20_4 : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_LimitSettings_ISO20_4;

    /// Fields:
    HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x4;
    HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish VCU_EVMinimumV2XEnergyRequestLim = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish>();
    HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar VCU_EVMaximumEnergyRequestLimit = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar>();
    HamJet::Types::InTechCCLTypes::CurrentHigh VCU_EVMaximumDischargeCurrentLim = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::CurrentHigh>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_LimitSettings_ISO20_4() = default;

    /// Create a new parameter group filled with the given values
    VCU_LimitSettings_ISO20_4(HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish vcu_evminimumv2xenergyrequestlim, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar vcu_evmaximumenergyrequestlimit, HamJet::Types::InTechCCLTypes::CurrentHigh vcu_evmaximumdischargecurrentlim);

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

    bool operator==(const VCU_LimitSettings_ISO20_4& other) const;

    bool operator!=(const VCU_LimitSettings_ISO20_4& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff1a
//////////////////////////////////////////////////////////////////////////////
struct VCU_SecuritySettings : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNVCU_SecuritySettings;

    /// Fields:
    HamJet::Types::InTechCCLTypes::UnixTime VCU_SecurityUnixTime = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::UnixTime>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    VCU_SecuritySettings() = default;

    /// Create a new parameter group filled with the given values
    VCU_SecuritySettings(HamJet::Types::InTechCCLTypes::UnixTime vcu_securityunixtime);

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

    bool operator==(const VCU_SecuritySettings& other) const;

    bool operator!=(const VCU_SecuritySettings& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff1b
//////////////////////////////////////////////////////////////////////////////
struct CCL_ParameterChecksums : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCCL_ParameterChecksums;

    /// Fields:
    HamJet::Types::InTechCCLTypes::Checksum32 CCL_ParameterStructChecksum = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Checksum32>();
    HamJet::Types::InTechCCLTypes::Checksum32 CCL_ParameterValueChecksum = HamJet::Types::Default<HamJet::Types::InTechCCLTypes::Checksum32>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CCL_ParameterChecksums() = default;

    /// Create a new parameter group filled with the given values
    CCL_ParameterChecksums(HamJet::Types::InTechCCLTypes::Checksum32 ccl_parameterstructchecksum, HamJet::Types::InTechCCLTypes::Checksum32 ccl_parametervaluechecksum);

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

    bool operator==(const CCL_ParameterChecksums& other) const;

    bool operator!=(const CCL_ParameterChecksums& other) const { return !(*this == other); }

};


bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const InTechCCLProtocol::CCL_Shutdown& value )
    {
        if ( !HamJet::Types::IsValid( value.CCL_ErrorNumber ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_StatusCode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_ButtonState ) )
        {
            return false;
        }
        // CCL_ShutdownRequest is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_ChargingState& value )
    {
        if ( !HamJet::Types::IsValid( value.CCL_WakeUpReason ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_LockState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_HVSWState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_State ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_TargetCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_ChargingMode ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_ActualChargingProtocol ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_ProximityPinResistor ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_HVSWAllClosedFbk ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEChargingValues_1& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EnergyToBeDelivered ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_PeakCurrentRipple ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_CurrentRegTolerance ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_State ) )
        {
            return false;
        }
        // EVSE_PowerLimitAchieved is a built-in type and therefore always valid
        // EVSE_CurrentLimitAchieved is a built-in type and therefore always valid
        // EVSE_VoltageLimitAchieved is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEMaxLimits& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumCurrentLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumVoltageLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumPowerLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_PowerRampLimitation ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEMinLimits& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumCurrentLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumVoltageLimit ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_VersionInformation& value )
    {
        // CCL_HWVersion is a built-in type and therefore always valid
        // CCL_CANVersion is a built-in type and therefore always valid
        // CCL_SWMajorVersion is a built-in type and therefore always valid
        // CCL_SWBuildVersion is a built-in type and therefore always valid
        // CCL_SWMinorVersion is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_SafePlugStates& value )
    {
        // CCL_CRC is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.CCL_SequenceCounter ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_HVSW1StateRequest ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_HVSW2StateRequest ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_PlugState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_IL1State ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_IL2State ) )
        {
            return false;
        }
        // CCL_EmergencyShutdown is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.CCL_DeactivateEVIsoMeasurement ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_SafeProximityPinState ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEChargingValues_2& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_PresentCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_PresentVoltage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID_1& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID1 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID_2& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID_3& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID3 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID_4& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID4 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID_5& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID5 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEID_6& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID6 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_EVSEID_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_Temperature& value )
    {
        if ( !HamJet::Types::IsValid( value.CCL_InletDCTemperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_InletPT1Temperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_InletPT2Temperature ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_AuxiliaryTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_External_AC& value )
    {
        if ( !HamJet::Types::IsValid( value.CCL_ProximityPinState ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_ControlPilotState ) )
        {
            return false;
        }
        // CCL_ACChargingPossible is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.CCL_ControlPilotDutyCycle ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_InletACTemperature ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_DCMaxDischargeValues& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumDischargeCurrentLim ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumDischargePowerLimit ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_DCMinDischargeValues& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumDischargeCurrentLim ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumDischargePowerLimit ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACDCMinChargePower& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumChargePowerLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumChargePowerLimit_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MinimumChargePowerLimit_L3 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACMaxChargePower& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_NominalFrequency ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumChargePowerLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumChargePowerLimit_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumChargePowerLimit_L3 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACPresentActivePower& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_MaximumPowerAsymmetryLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_PresentActivePower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_PresentActivePower_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_PresentActivePower_L3 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetActivePower& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_TargetFrequency ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_TargetActivePower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_TargetActivePower_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_TargetActivePower_L3 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetReactivePower& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_ACDCPower_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_TargetReactivePower ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_TargetReactivePower_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_TargetReactivePower_L3 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_Vdv261& value )
    {
        if ( !HamJet::Types::IsValid( value.EVSE_VDV261_Driveoff ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_VDV261_Prec_Dsrd ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_VDV261_Prec_Hvac ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.EVSE_VDV261_Ambienttemp ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_TemperatureResistors& value )
    {
        if ( !HamJet::Types::IsValid( value.CCL_Pt1Resistor ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_Pt2Resistor ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_Pt3Resistor ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_Pt4Resistor ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_ChargingValues& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_EVTargetCurrent ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVTargetVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVSOC ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVError ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVEnergyRequest ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitsSettings& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumCurrentLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumPowerLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumVoltageLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVEnergyCapacity ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_ChargingPermission& value )
    {
        // VCU_LockPermission is a built-in type and therefore always valid
        // VCU_UnlockPermission is a built-in type and therefore always valid
        // VCU_HVReady is a built-in type and therefore always valid
        // VCU_ChargePermission is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.VCU_RestartChargingCycle ) )
        {
            return false;
        }
        // VCU_PauseRequest is a built-in type and therefore always valid
        // VCU_Renegotiation is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.VCU_SleepRequest ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_SilentRequest ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_FakeDisconnect ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_EVEnergyOfferSchedule& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_EVPowerScheduleDuration ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVPowerScheduleIndex ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVPowerSchedulePower ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_StateOfCharge& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_EVRemainingTimeToBulkSoC ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVCabinConditioning ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVRESSConditioning ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVBulkSOC ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVRemainingTimeToFullSoC ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVBulkChargingComplete ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVFullSOC ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_SafeSignals& value )
    {
        // VCU_CRC is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.VCU_SequenceCounter ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_HVSW1State ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_HVSW2State ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VehicleVoltage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_InletVoltage ) )
        {
            return false;
        }
        // VCU_EmergencySeparation is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LEDControl& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LED1PWM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_LED2PWM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_LED3PWM ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_LED4PWM ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_EVCCID& value )
    {
        // VCU_EVCCIDField is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_Vdv261& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_Vdv261_0& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Vin0 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_Vdv261_1& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Vin1 ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_Vdv261_2& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Vin2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Odo ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_Vdv261_3& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Prec_Reqtime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Bat_Reqtime ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Chrg_Stat ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_Vdv261_4& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Prec_Eamount ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_VDV261_Bat_Eamount ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitSettings_ISO20& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LimitSettings_ISO20_Mux ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitSettings_ISO20_0& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LimitSettings_ISO20_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumDischargeCurrentLim ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumDischargePowerLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumDischargePowerLimit ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitSettings_ISO20_1& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LimitSettings_ISO20_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumPowerLimit_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumPowerLimit_L3 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumV2XEnergyRequestLim ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitSettings_ISO20_2& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LimitSettings_ISO20_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumVoltageLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumEnergyRequestLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumCurrentLimit ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitSettings_ISO20_3& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LimitSettings_ISO20_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumPowerLimit_L3 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumPowerLimit_L2 ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumPowerLimit ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_LimitSettings_ISO20_4& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_LimitSettings_ISO20_Mux ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMinimumV2XEnergyRequestLim ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumEnergyRequestLimit ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.VCU_EVMaximumDischargeCurrentLim ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::VCU_SecuritySettings& value )
    {
        if ( !HamJet::Types::IsValid( value.VCU_SecurityUnixTime ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const InTechCCLProtocol::CCL_ParameterChecksums& value )
    {
        if ( !HamJet::Types::IsValid( value.CCL_ParameterStructChecksum ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.CCL_ParameterValueChecksum ) )
        {
            return false;
        }
        return true;
    }

}

