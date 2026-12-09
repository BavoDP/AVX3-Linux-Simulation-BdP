/// Parameter Group struct declaration for HJ Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.h.tmpl -o ./Interface/HJProtocol/Protocol.h -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///



#pragma once

// Includes

#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/BaseTypes.h"

#include "HJProtocol/PGN.h"
#include "BaseProtocol/IParameterGroup.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "HJTypes/Types.h"

#include "HJProtocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet::Protocols::HJProtocol
{
static constexpr const char* Version = "0.0";


//////////////////////////////////////////////////////////////////////////////
//  A simple Diagnostic that only reports the immediate value and it's status.
//  NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd0
//////////////////////////////////////////////////////////////////////////////
struct ValueDiagnostic : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNValueDiagnostic;

    /// Fields:
    HamJet::Types::HJTypes::DiagnosticCode Diagnostic = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticCode>();
    uint32_t Reading = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::FailureCode Failure = HamJet::Types::Default<HamJet::Types::HJTypes::FailureCode>();

    //Extension fields: 2022-EHXGlassBridge extension
    HamJet::Types::HJTypes::DiagnosticInstance Instance = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticInstance>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ValueDiagnostic() = default;

    /// Create a new parameter group filled with the given values
    ValueDiagnostic(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint32_t reading, HamJet::Types::HJTypes::FailureCode failure, HamJet::Types::HJTypes::DiagnosticInstance instance);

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

    bool operator==(const ValueDiagnostic& other) const;

    bool operator!=(const ValueDiagnostic& other) const { return !(*this == other); }

};

///
/// ParameterPairs for ValueDiagnostic Complex Requests and/or Commands
///
class ValueDiagnosticParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = ValueDiagnostic;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticCode, 1> Diagnostic;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticInstance, 4> Instance;

    /// Construct a new ValueDiagnosticParameterPairs with no values set
    ValueDiagnosticParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( ValueDiagnostic& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 2; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Diagnostic )>() +
                                               HamJet::Types::Width<decltype( Instance )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports a measured value and it's status.
//  NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd1
//////////////////////////////////////////////////////////////////////////////
struct LevelDiagnostic : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNLevelDiagnostic;

    /// Fields:
    HamJet::Types::HJTypes::DiagnosticCode Diagnostic = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticCode>();
    uint16_t Reading = HamJet::Types::Default<uint16_t>();
    uint16_t Average = HamJet::Types::Default<uint16_t>();
    HamJet::Types::HJTypes::FailureCode Failure = HamJet::Types::Default<HamJet::Types::HJTypes::FailureCode>();

    //Extension fields: 2022-EHXGlassBridge extension
    HamJet::Types::HJTypes::DiagnosticInstance Instance = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticInstance>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    LevelDiagnostic() = default;

    /// Create a new parameter group filled with the given values
    LevelDiagnostic(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint16_t reading, uint16_t average, HamJet::Types::HJTypes::FailureCode failure, HamJet::Types::HJTypes::DiagnosticInstance instance);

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

    bool operator==(const LevelDiagnostic& other) const;

    bool operator!=(const LevelDiagnostic& other) const { return !(*this == other); }

};

///
/// ParameterPairs for LevelDiagnostic Complex Requests and/or Commands
///
class LevelDiagnosticParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = LevelDiagnostic;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticCode, 1> Diagnostic;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticInstance, 5> Instance;

    /// Construct a new LevelDiagnosticParameterPairs with no values set
    LevelDiagnosticParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( LevelDiagnostic& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 2; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Diagnostic )>() +
                                               HamJet::Types::Width<decltype( Instance )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  Application Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - so that the same packing could also be
//  used in the Bootloader - tho' that would require a change to the Bootloader...
//  BUT if I had my time over, I would actually make this the same as the Bootloader.
//  I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  Hence, the addition of 'Application Version Extended'.: 0xfff0
//////////////////////////////////////////////////////////////////////////////
struct ApplicationVersion : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNApplicationVersion;

    /// Fields:
    uint8_t Major = HamJet::Types::Default<uint8_t>();
    uint16_t Minor = HamJet::Types::Default<uint16_t>();
    uint32_t Build = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::VersionStage Stage = HamJet::Types::Default<HamJet::Types::HJTypes::VersionStage>();
    HamJet::Types::HJTypes::PatchNumberShort PatchNumber = HamJet::Types::Default<HamJet::Types::HJTypes::PatchNumberShort>();

    static constexpr uint8_t MaxMajor = 15;
    static constexpr uint8_t MinMajor = 0;
    static constexpr uint16_t MaxMinor = 4095;
    static constexpr uint16_t MinMinor = 0;
    static constexpr uint32_t MaxBuild = 16777215;
    static constexpr uint32_t MinBuild = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ApplicationVersion() = default;

    /// Create a new parameter group filled with the given values
    ApplicationVersion(uint8_t major, uint16_t minor, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumberShort patchnumber);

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

    bool operator==(const ApplicationVersion& other) const;

    bool operator!=(const ApplicationVersion& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Bootloader Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - so that the same packing could also be
//  used in the Bootloader - tho' that would require a change to the Bootloader...
//  BUT if I had my time over, I would actually make this the same as the Bootloader.
//  I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  Hence, the addition of 'Bootloader Version Extended'.: 0xfff1
//////////////////////////////////////////////////////////////////////////////
struct BootloaderVersion : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBootloaderVersion;

    /// Fields:
    uint8_t Major = HamJet::Types::Default<uint8_t>();
    uint16_t Minor = HamJet::Types::Default<uint16_t>();
    uint32_t Build = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::VersionStage Stage = HamJet::Types::Default<HamJet::Types::HJTypes::VersionStage>();
    HamJet::Types::HJTypes::PatchNumberShort PatchNumber = HamJet::Types::Default<HamJet::Types::HJTypes::PatchNumberShort>();

    static constexpr uint8_t MaxMajor = 15;
    static constexpr uint8_t MinMajor = 0;
    static constexpr uint16_t MaxMinor = 4095;
    static constexpr uint16_t MinMinor = 0;
    static constexpr uint32_t MaxBuild = 16777215;
    static constexpr uint32_t MinBuild = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BootloaderVersion() = default;

    /// Create a new parameter group filled with the given values
    BootloaderVersion(uint8_t major, uint16_t minor, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumberShort patchnumber);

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

    bool operator==(const BootloaderVersion& other) const;

    bool operator!=(const BootloaderVersion& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Application Software Package information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - so that the same packing could also be used
//  in the Bootloader - tho' that would require a change to the Bootloader...
//  BUT if I had my time over, I would make this the same as the Bootloader.
//  I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
//  Hence, the addition of 'Package Version Extended'.: 0xfff2
//////////////////////////////////////////////////////////////////////////////
struct PackageVersion : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPackageVersion;

    /// Fields:
    uint16_t Set = HamJet::Types::Default<uint16_t>();
    uint32_t Build = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::VersionStage Stage = HamJet::Types::Default<HamJet::Types::HJTypes::VersionStage>();
    HamJet::Types::HJTypes::PatchNumberShort PatchNumber = HamJet::Types::Default<HamJet::Types::HJTypes::PatchNumberShort>();

    static constexpr uint32_t MaxBuild = 16777215;
    static constexpr uint32_t MinBuild = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PackageVersion() = default;

    /// Create a new parameter group filled with the given values
    PackageVersion(uint16_t set, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumberShort patchnumber);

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

    bool operator==(const PackageVersion& other) const;

    bool operator!=(const PackageVersion& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xfff3
//////////////////////////////////////////////////////////////////////////////
struct PoolCounters : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPoolCounters;

    /// Fields:
    uint8_t RXCANFramePoolMaxClaimed = HamJet::Types::Default<uint8_t>();
    uint16_t RXCANFramePoolRejectedClaims = HamJet::Types::Default<uint16_t>();
    uint8_t TXCANFramePoolMaxClaimed = HamJet::Types::Default<uint8_t>();
    uint16_t TXCANFramePoolRejectedClaims = HamJet::Types::Default<uint16_t>();
    uint8_t PDUPoolMaxClaimed = HamJet::Types::Default<uint8_t>();
    uint16_t PDUPoolRejectedClaims = HamJet::Types::Default<uint16_t>();

    static constexpr uint8_t MaxRXCANFramePoolMaxClaimed = 31;
    static constexpr uint8_t MinRXCANFramePoolMaxClaimed = 0;
    static constexpr uint16_t MaxRXCANFramePoolRejectedClaims = 32767;
    static constexpr uint16_t MinRXCANFramePoolRejectedClaims = 0;
    static constexpr uint8_t MaxTXCANFramePoolMaxClaimed = 31;
    static constexpr uint8_t MinTXCANFramePoolMaxClaimed = 0;
    static constexpr uint16_t MaxTXCANFramePoolRejectedClaims = 32767;
    static constexpr uint16_t MinTXCANFramePoolRejectedClaims = 0;
    static constexpr uint8_t MaxPDUPoolMaxClaimed = 127;
    static constexpr uint8_t MinPDUPoolMaxClaimed = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PoolCounters() = default;

    /// Create a new parameter group filled with the given values
    PoolCounters(uint8_t rxcanframepoolmaxclaimed, uint16_t rxcanframepoolrejectedclaims, uint8_t txcanframepoolmaxclaimed, uint16_t txcanframepoolrejectedclaims, uint8_t pdupoolmaxclaimed, uint16_t pdupoolrejectedclaims);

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

    bool operator==(const PoolCounters& other) const;

    bool operator!=(const PoolCounters& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xfff4
//////////////////////////////////////////////////////////////////////////////
struct PortCounters : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPortCounters;

    /// Fields:
    uint8_t PortID = HamJet::Types::Default<uint8_t>();
    uint32_t Fetched = HamJet::Types::Default<uint32_t>();
    uint32_t Sent = HamJet::Types::Default<uint32_t>();
    uint16_t Unsent = HamJet::Types::Default<uint16_t>();
    uint16_t Unfetched = HamJet::Types::Default<uint16_t>();

    static constexpr uint8_t MaxPortID = 15;
    static constexpr uint8_t MinPortID = 0;
    static constexpr uint32_t MaxFetched = 1048575;
    static constexpr uint32_t MinFetched = 0;
    static constexpr uint32_t MaxSent = 1048575;
    static constexpr uint32_t MinSent = 0;
    static constexpr uint16_t MaxUnsent = 1023;
    static constexpr uint16_t MinUnsent = 0;
    static constexpr uint16_t MaxUnfetched = 1023;
    static constexpr uint16_t MinUnfetched = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PortCounters() = default;

    /// Create a new parameter group filled with the given values
    PortCounters(uint8_t portid, uint32_t fetched, uint32_t sent, uint16_t unsent, uint16_t unfetched);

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

    bool operator==(const PortCounters& other) const;

    bool operator!=(const PortCounters& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Application Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
//  Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  This is intended to replace 'Application Version' (which will be deprecated) and provide an extended 'Patch' range as well as
//  limits that line up with the Bootloader's Software Version message limits.: 0xfff5
//////////////////////////////////////////////////////////////////////////////
struct ApplicationVersionExtended : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNApplicationVersionExtended;

    /// Fields:
    uint8_t Major = HamJet::Types::Default<uint8_t>();
    uint16_t Minor = HamJet::Types::Default<uint16_t>();
    HamJet::Types::HJTypes::PatchNumber Patch = HamJet::Types::Default<HamJet::Types::HJTypes::PatchNumber>();
    uint32_t Build = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::VersionStage Stage = HamJet::Types::Default<HamJet::Types::HJTypes::VersionStage>();

    static constexpr uint8_t MaxMajor = 63;
    static constexpr uint8_t MinMajor = 0;
    static constexpr uint16_t MaxMinor = 1023;
    static constexpr uint16_t MinMinor = 0;
    static constexpr uint32_t MaxBuild = 1048575;
    static constexpr uint32_t MinBuild = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ApplicationVersionExtended() = default;

    /// Create a new parameter group filled with the given values
    ApplicationVersionExtended(uint8_t major, uint16_t minor, HamJet::Types::HJTypes::PatchNumber patch, uint32_t build, HamJet::Types::HJTypes::VersionStage stage);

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

    bool operator==(const ApplicationVersionExtended& other) const;

    bool operator!=(const ApplicationVersionExtended& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Bootloader Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
//  Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  This is intended to replace 'Bootloader Version' (which will be deprecated) and provide an extended 'Patch' range as well as
//  limits that line up with the Bootloader's Software Version message limits.: 0xfff6
//////////////////////////////////////////////////////////////////////////////
struct BootloaderVersionExtended : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBootloaderVersionExtended;

    /// Fields:
    uint8_t Major = HamJet::Types::Default<uint8_t>();
    uint16_t Minor = HamJet::Types::Default<uint16_t>();
    HamJet::Types::HJTypes::PatchNumber Patch = HamJet::Types::Default<HamJet::Types::HJTypes::PatchNumber>();
    uint32_t Build = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::VersionStage Stage = HamJet::Types::Default<HamJet::Types::HJTypes::VersionStage>();

    static constexpr uint8_t MaxMajor = 63;
    static constexpr uint8_t MinMajor = 0;
    static constexpr uint16_t MaxMinor = 1023;
    static constexpr uint16_t MinMinor = 0;
    static constexpr uint32_t MaxBuild = 1048575;
    static constexpr uint32_t MinBuild = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BootloaderVersionExtended() = default;

    /// Create a new parameter group filled with the given values
    BootloaderVersionExtended(uint8_t major, uint16_t minor, HamJet::Types::HJTypes::PatchNumber patch, uint32_t build, HamJet::Types::HJTypes::VersionStage stage);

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

    bool operator==(const BootloaderVersionExtended& other) const;

    bool operator!=(const BootloaderVersionExtended& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Application Software Package information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - and exactly the same as the Bootloader.
//  I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
//  This is intended to replace 'Package Version' (which will be deprecated) and provide an extended 'Patch' range as well as
//  limits that line up with the Bootloader Package Version message limits.: 0xfff7
//////////////////////////////////////////////////////////////////////////////
struct PackageVersionExtended : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNPackageVersionExtended;

    /// Fields:
    uint16_t Set = HamJet::Types::Default<uint16_t>();
    uint32_t Build = HamJet::Types::Default<uint32_t>();
    HamJet::Types::HJTypes::VersionStage Stage = HamJet::Types::Default<HamJet::Types::HJTypes::VersionStage>();
    HamJet::Types::HJTypes::PatchNumber Patch = HamJet::Types::Default<HamJet::Types::HJTypes::PatchNumber>();

    static constexpr uint32_t MaxBuild = 1048575;
    static constexpr uint32_t MinBuild = 0;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    PackageVersionExtended() = default;

    /// Create a new parameter group filled with the given values
    PackageVersionExtended(uint16_t set, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumber patch);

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

    bool operator==(const PackageVersionExtended& other) const;

    bool operator!=(const PackageVersionExtended& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Message used to set or query CAN Termination state. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).: 0xfff8
//////////////////////////////////////////////////////////////////////////////
struct CANTermination : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNCANTermination;

    /// Fields:
    uint16_t Key = HamJet::Types::Default<uint16_t>();
    bool SetState = HamJet::Types::Default<bool>();
    HamJet::Types::HJTypes::Discrete State = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    CANTermination() = default;

    /// Create a new parameter group filled with the given values
    CANTermination(uint16_t key, bool setstate, HamJet::Types::HJTypes::Discrete state);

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

    static constexpr uint32_t MaxEncodedSize = 3;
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

    bool operator==(const CANTermination& other) const;

    bool operator!=(const CANTermination& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Used by external Tools to reformat the NV File System.
//  The Node must be "Stopped", "Non-Participating", or in an equivalent application defined safe state for this to work.
//  AVX3 performs the reformat based on handling a Request, but sends an Ack rather than the requested PG.
//  Other HJ Node Apps (possibly also future versions of AVX3), perform the reformat based on handling a Command.
//  Direct transmission of this PG (not as a Request or Command) has no effect for any implementations.
//  Requests/Commands for this PG must always be addressed to a specific Node on a Network, broadcast will be ignored (not even a NACK).: 0xfff9
//////////////////////////////////////////////////////////////////////////////
struct ReformatNVFileSystem : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNReformatNVFileSystem;

    /// Fields:


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ReformatNVFileSystem() = default;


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

    static constexpr uint32_t MaxEncodedSize = 0;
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

    bool operator==(const ReformatNVFileSystem& other) const;

    bool operator!=(const ReformatNVFileSystem& other) const { return !(*this == other); }

};

///
/// ParameterPairs for ReformatNVFileSystem Complex Requests and/or Commands
///
class ReformatNVFileSystemParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = ReformatNVFileSystem;

    // Empty Parameter pairs provide an interface but no backing data.
    ReformatNVFileSystemParameterPairs()
        : BaseParameterPairs( nullptr, 0 )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( ReformatNVFileSystem& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 0; };
};


//////////////////////////////////////////////////////////////////////////////
//  Used by external Tools to erase a directory from the NV File System.
//  Only used by Command so always addressed to a specific Node on a Network,
//  and in AVX3 the Node must be 'Stopped' for this to work.: 0xfffa
//////////////////////////////////////////////////////////////////////////////
struct NVEraseDirectory : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNNVEraseDirectory;

    /// Fields:
    HamJet::Types::HJTypes::DirectoryID Directory = HamJet::Types::Default<HamJet::Types::HJTypes::DirectoryID>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    NVEraseDirectory() = default;

    /// Create a new parameter group filled with the given values
    NVEraseDirectory(HamJet::Types::HJTypes::DirectoryID directory);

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

    bool operator==(const NVEraseDirectory& other) const;

    bool operator!=(const NVEraseDirectory& other) const { return !(*this == other); }

};

///
/// ParameterPairs for NVEraseDirectory Complex Requests and/or Commands
///
class NVEraseDirectoryParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = NVEraseDirectory;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DirectoryID, 1> Directory;

    /// Construct a new NVEraseDirectoryParameterPairs with no values set
    NVEraseDirectoryParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( NVEraseDirectory& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 1; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Directory )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  : 0xfffc
//////////////////////////////////////////////////////////////////////////////
struct HWVCommandBlock : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHWVCommandBlock;

    /// Fields:
    HamJet::RTE::Collections::Blob Block;

    static constexpr uint32_t BlockCapacity = 8;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HWVCommandBlock() = default;

    /// Create a new parameter group filled with the given values
    HWVCommandBlock(HamJet::RTE::Collections::Blob* block);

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

    // HWVCommandBlock is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 0;
        size += Block.Count();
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

    bool operator==(const HWVCommandBlock& other) const;

    bool operator!=(const HWVCommandBlock& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  : 0xfffd
//////////////////////////////////////////////////////////////////////////////
struct HWVDataBlock : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHWVDataBlock;

    /// Fields:
    HamJet::RTE::Collections::Blob Block;

    static constexpr uint32_t BlockCapacity = 8;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HWVDataBlock() = default;

    /// Create a new parameter group filled with the given values
    HWVDataBlock(HamJet::RTE::Collections::Blob* block);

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

    // HWVDataBlock is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 0;
        size += Block.Count();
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

    bool operator==(const HWVDataBlock& other) const;

    bool operator!=(const HWVDataBlock& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Command sent to or response sent by the Bootloader, OR Reset-to-Boot
//  commands sent to the application.
//  All Bootloader commands are encapsulated within this one PGN in a "NMEA2000 Group
//  Function" style, where the first field identifies the sub-command.
//  The "Sequence" field is used only for the Start Write and Write sub-commands.
//  Additional data (0-6 bytes) may be attached in the "Data" field.: 0xffff
//////////////////////////////////////////////////////////////////////////////
struct BootMessage : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNBootMessage;

    /// Fields:
    HamJet::Types::HJTypes::BootMessageID MessageID = HamJet::Types::Default<HamJet::Types::HJTypes::BootMessageID>();
    uint8_t Sequence = HamJet::Types::Default<uint8_t>();
    HamJet::RTE::Collections::Blob Data;

    static constexpr uint32_t DataCapacity = 6;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    BootMessage() = default;

    /// Create a new parameter group filled with the given values
    BootMessage(HamJet::Types::HJTypes::BootMessageID messageid, uint8_t sequence, HamJet::RTE::Collections::Blob* data);

    /// @return  The PGN for this parameter group.
    ///
    uint32_t PGN() const override { return ParameterGroupNumber; }

    /// @return  The priority of this parameter group.
    ///
    uint8_t Priority() const override { return (uint8_t)7; }

    /// @return  True if the parameter group should be sent using the
    ///          NMEA2000 fast packet algorithm, False otherwise.
    ///
    bool IsFastPacket() const override { return false; }

    // BootMessage is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 2;
        size += Data.Count();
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

    bool operator==(const BootMessage& other) const;

    bool operator!=(const BootMessage& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports the range of a simple value.: 0x1ffd0
//////////////////////////////////////////////////////////////////////////////
struct ValueDiagnosticRange : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNValueDiagnosticRange;

    /// Fields:
    HamJet::Types::HJTypes::DiagnosticCode Diagnostic = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticCode>();
    uint32_t Reading = HamJet::Types::Default<uint32_t>();
    uint16_t Count = HamJet::Types::Default<uint16_t>();
    uint32_t Maximum = HamJet::Types::Default<uint32_t>();
    uint32_t Average = HamJet::Types::Default<uint32_t>();
    uint32_t Minimum = HamJet::Types::Default<uint32_t>();
    uint32_t StandardDeviation = HamJet::Types::Default<uint32_t>();
    uint16_t FailureCount = HamJet::Types::Default<uint16_t>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    ValueDiagnosticRange() = default;

    /// Create a new parameter group filled with the given values
    ValueDiagnosticRange(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint32_t reading, uint16_t count, uint32_t maximum, uint32_t average, uint32_t minimum, uint32_t standarddeviation, uint16_t failurecount);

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

    static constexpr uint32_t MaxEncodedSize = 26;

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

    bool operator==(const ValueDiagnosticRange& other) const;

    bool operator!=(const ValueDiagnosticRange& other) const { return !(*this == other); }

};

///
/// ParameterPairs for ValueDiagnosticRange Complex Requests and/or Commands
///
class ValueDiagnosticRangeParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = ValueDiagnosticRange;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticCode, 1> Diagnostic;

    /// Construct a new ValueDiagnosticRangeParameterPairs with no values set
    ValueDiagnosticRangeParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( ValueDiagnosticRange& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 1; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Diagnostic )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports the range of a measured value.: 0x1ffd1
//////////////////////////////////////////////////////////////////////////////
struct LevelDiagnosticRange : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNLevelDiagnosticRange;

    /// Fields:
    HamJet::Types::HJTypes::DiagnosticCode Diagnostic = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticCode>();
    uint16_t Reading = HamJet::Types::Default<uint16_t>();
    uint16_t Count = HamJet::Types::Default<uint16_t>();
    uint16_t Maximum = HamJet::Types::Default<uint16_t>();
    uint16_t Average = HamJet::Types::Default<uint16_t>();
    uint16_t Minimum = HamJet::Types::Default<uint16_t>();
    uint16_t StandardDeviation = HamJet::Types::Default<uint16_t>();
    uint16_t FailureCount = HamJet::Types::Default<uint16_t>();


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    LevelDiagnosticRange() = default;

    /// Create a new parameter group filled with the given values
    LevelDiagnosticRange(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint16_t reading, uint16_t count, uint16_t maximum, uint16_t average, uint16_t minimum, uint16_t standarddeviation, uint16_t failurecount);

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

    static constexpr uint32_t MaxEncodedSize = 16;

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

    bool operator==(const LevelDiagnosticRange& other) const;

    bool operator!=(const LevelDiagnosticRange& other) const { return !(*this == other); }

};

///
/// ParameterPairs for LevelDiagnosticRange Complex Requests and/or Commands
///
class LevelDiagnosticRangeParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = LevelDiagnosticRange;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticCode, 1> Diagnostic;

    /// Construct a new LevelDiagnosticRangeParameterPairs with no values set
    LevelDiagnosticRangeParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( LevelDiagnosticRange& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 1; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Diagnostic )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports a null terminated UTF-8 string.: 0x1ffd2
//////////////////////////////////////////////////////////////////////////////
struct TextDiagnostic : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNTextDiagnostic;

    /// Fields:
    HamJet::Types::HJTypes::DiagnosticCode Diagnostic = HamJet::Types::Default<HamJet::Types::HJTypes::DiagnosticCode>();
    HamJet::Types::HJTypes::FailureCode Failure = HamJet::Types::Default<HamJet::Types::HJTypes::FailureCode>();
    HamJet::RTE::Collections::Blob Text;

    static constexpr uint32_t TextCapacity = 221;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    TextDiagnostic() = default;

    /// Create a new parameter group filled with the given values
    TextDiagnostic(HamJet::Types::HJTypes::DiagnosticCode diagnostic, HamJet::Types::HJTypes::FailureCode failure, HamJet::RTE::Collections::Blob* text);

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

    // TextDiagnostic is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 3;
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

    bool operator==(const TextDiagnostic& other) const;

    bool operator!=(const TextDiagnostic& other) const { return !(*this == other); }

};

///
/// ParameterPairs for TextDiagnostic Complex Requests and/or Commands
///
class TextDiagnosticParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = TextDiagnostic;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DiagnosticCode, 1> Diagnostic;

    /// Construct a new TextDiagnosticParameterPairs with no values set
    TextDiagnosticParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( TextDiagnostic& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 1; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Diagnostic )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  A label that contains a null terminated Text string as a blob of bytes: 0x1fff0
//////////////////////////////////////////////////////////////////////////////
struct Label : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNLabel;

    /// Fields:
    HamJet::Types::HJTypes::LabelType LabelType = HamJet::Types::Default<HamJet::Types::HJTypes::LabelType>();
    HamJet::RTE::Collections::Blob Text;

    static constexpr uint32_t TextCapacity = 222;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    Label() = default;

    /// Create a new parameter group filled with the given values
    Label(HamJet::Types::HJTypes::LabelType labeltype, HamJet::RTE::Collections::Blob* text);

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

    // Label is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 1;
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

    bool operator==(const Label& other) const;

    bool operator!=(const Label& other) const { return !(*this == other); }

};

///
/// ParameterPairs for Label Complex Requests and/or Commands
///
class LabelParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = Label;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::LabelType, 1> LabelType;

    /// Construct a new LabelParameterPairs with no values set
    LabelParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( Label& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 1; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( LabelType )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  Provides read file access to a nodes NV file system.
//  Only used with Request so always addressed to a specific Node on a Network: 0x1fff1
//////////////////////////////////////////////////////////////////////////////
struct NVFile : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNNVFile;

    /// Fields:
    HamJet::Types::HJTypes::DirectoryID Directory = HamJet::Types::Default<HamJet::Types::HJTypes::DirectoryID>();
    bool ReadNextFile = HamJet::Types::Default<bool>();
    HamJet::Types::HJTypes::FileID File = HamJet::Types::Default<HamJet::Types::HJTypes::FileID>();
    HamJet::RTE::Collections::Blob Content;


    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    NVFile() = default;

    /// Create a new parameter group filled with the given values
    NVFile(HamJet::Types::HJTypes::DirectoryID directory, bool readnextfile, HamJet::Types::HJTypes::FileID file, HamJet::RTE::Collections::Blob* content);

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

    // NVFile is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 5;
        size += Content.Count();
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

    bool operator==(const NVFile& other) const;

    bool operator!=(const NVFile& other) const { return !(*this == other); }

};

///
/// ParameterPairs for NVFile Complex Requests and/or Commands
///
class NVFileParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
{
public:
    using ParameterGroup = NVFile;

    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::DirectoryID, 1> Directory;
    HamJet::Protocols::BaseProtocol::NativeParameterPair<bool, 1, 5> ReadNextFile;
    HamJet::Protocols::BaseProtocol::ParameterPair<HamJet::Types::HJTypes::FileID, 3> File;

    /// Construct a new NVFileParameterPairs with no values set
    NVFileParameterPairs()
        : BaseParameterPairs( _data, _MaximumSize )
    { }

    /// Apply all Relevant Parameter Pairs to the given PG.
    /// Fields corresponding to not relevant Parameter Pairs will be left as-is.
    ///
    void ApplyRelevantFieldsToParameterGroup( NVFile& parameterGroup ) const;
    void Clear() override;
    HamJet::RTE::Collections::Blob* Pack() override;
    void Unpack(uint32_t numParamPairs) override;
    uint32_t MaxNumber() const override { return 3; };

private:
    static constexpr uint32_t _MaximumSize = ( HamJet::Types::Width<decltype( Directory )>() +
                                               HamJet::Types::Width<decltype( ReadNextFile )>() +
                                               HamJet::Types::Width<decltype( File )>() )
                                             / 8;
    /// The backing data for the packed Parameter Pairs
    uint8_t _data[_MaximumSize];
};


//////////////////////////////////////////////////////////////////////////////
//  Fast-Packet implementation of HWV Command Block @ 65532 [0xFFFC] (PGN = 0x1FFFC): 0x1fffc
//////////////////////////////////////////////////////////////////////////////
struct HWVCommand : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHWVCommand;

    /// Fields:
    HamJet::RTE::Collections::Blob Text;

    static constexpr uint32_t TextCapacity = 223;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HWVCommand() = default;

    /// Create a new parameter group filled with the given values
    HWVCommand(HamJet::RTE::Collections::Blob* text);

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

    // HWVCommand is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 0;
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

    bool operator==(const HWVCommand& other) const;

    bool operator!=(const HWVCommand& other) const { return !(*this == other); }

};


//////////////////////////////////////////////////////////////////////////////
//  Fast-Packet implementation of HWV Data Block @ 65533 [0xFFFD] (PGN = 0x1FFFD): 0x1fffd
//////////////////////////////////////////////////////////////////////////////
struct HWVData : public HamJet::Protocols::BaseProtocol::IParameterGroup
{
    static constexpr uint32_t ParameterGroupNumber = (uint32_t)PGNHWVData;

    /// Fields:
    HamJet::RTE::Collections::Blob Text;

    static constexpr uint32_t TextCapacity = 223;

    /// Create a new parameter group with all fields set to their defaults
    /// either as specified for this PG, or the default for the type.
    HWVData() = default;

    /// Create a new parameter group filled with the given values
    HWVData(HamJet::RTE::Collections::Blob* text);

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

    // HWVData is variable sized and does not provide a static MaxEncodedSize.

    /// @return  The total encoded size of this parameter group in bytes.
    ///
    uint32_t EncodedSize() const override
    {
        uint32_t size = 0;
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

    bool operator==(const HWVData& other) const;

    bool operator!=(const HWVData& other) const { return !(*this == other); }

};


bool IsFastPacketPGN( PGNumber PGN );


}

namespace HamJet::Protocols
{
    inline bool IsValid( const HJProtocol::ValueDiagnostic& value )
    {
        if ( !HamJet::Types::IsValid( value.Diagnostic ) )
        {
            return false;
        }
        // Reading is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Failure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Instance ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::LevelDiagnostic& value )
    {
        if ( !HamJet::Types::IsValid( value.Diagnostic ) )
        {
            return false;
        }
        // Reading is a built-in type and therefore always valid
        // Average is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Failure ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Instance ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::ApplicationVersion& value )
    {
        // Major is a built-in type and therefore always valid
        // Minor is a built-in type and therefore always valid
        // Build is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Stage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PatchNumber ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::BootloaderVersion& value )
    {
        // Major is a built-in type and therefore always valid
        // Minor is a built-in type and therefore always valid
        // Build is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Stage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PatchNumber ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::PackageVersion& value )
    {
        // Set is a built-in type and therefore always valid
        // Build is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Stage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.PatchNumber ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::PoolCounters& value )
    {
        // RXCANFramePoolMaxClaimed is a built-in type and therefore always valid
        // RXCANFramePoolRejectedClaims is a built-in type and therefore always valid
        // TXCANFramePoolMaxClaimed is a built-in type and therefore always valid
        // TXCANFramePoolRejectedClaims is a built-in type and therefore always valid
        // PDUPoolMaxClaimed is a built-in type and therefore always valid
        // PDUPoolRejectedClaims is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::PortCounters& value )
    {
        // PortID is a built-in type and therefore always valid
        // Fetched is a built-in type and therefore always valid
        // Sent is a built-in type and therefore always valid
        // Unsent is a built-in type and therefore always valid
        // Unfetched is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::ApplicationVersionExtended& value )
    {
        // Major is a built-in type and therefore always valid
        // Minor is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Patch ) )
        {
            return false;
        }
        // Build is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Stage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::BootloaderVersionExtended& value )
    {
        // Major is a built-in type and therefore always valid
        // Minor is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Patch ) )
        {
            return false;
        }
        // Build is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Stage ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::PackageVersionExtended& value )
    {
        // Set is a built-in type and therefore always valid
        // Build is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.Stage ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Patch ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::CANTermination& value )
    {
        // Key is a built-in type and therefore always valid
        // SetState is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.State ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::ReformatNVFileSystem& value )
    {
        return true;
    }
    inline bool IsValid( const HJProtocol::NVEraseDirectory& value )
    {
        if ( !HamJet::Types::IsValid( value.Directory ) )
        {
            return false;
        }
        return true;
    }
    inline bool IsValid( const HJProtocol::HWVCommandBlock& value )
    {
        // Block is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::HWVDataBlock& value )
    {
        // Block is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::BootMessage& value )
    {
        if ( !HamJet::Types::IsValid( value.MessageID ) )
        {
            return false;
        }
        // Sequence is a built-in type and therefore always valid
        // Data is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::ValueDiagnosticRange& value )
    {
        if ( !HamJet::Types::IsValid( value.Diagnostic ) )
        {
            return false;
        }
        // Reading is a built-in type and therefore always valid
        // Count is a built-in type and therefore always valid
        // Maximum is a built-in type and therefore always valid
        // Average is a built-in type and therefore always valid
        // Minimum is a built-in type and therefore always valid
        // StandardDeviation is a built-in type and therefore always valid
        // FailureCount is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::LevelDiagnosticRange& value )
    {
        if ( !HamJet::Types::IsValid( value.Diagnostic ) )
        {
            return false;
        }
        // Reading is a built-in type and therefore always valid
        // Count is a built-in type and therefore always valid
        // Maximum is a built-in type and therefore always valid
        // Average is a built-in type and therefore always valid
        // Minimum is a built-in type and therefore always valid
        // StandardDeviation is a built-in type and therefore always valid
        // FailureCount is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::TextDiagnostic& value )
    {
        if ( !HamJet::Types::IsValid( value.Diagnostic ) )
        {
            return false;
        }
        if ( !HamJet::Types::IsValid( value.Failure ) )
        {
            return false;
        }
        // Text is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::Label& value )
    {
        if ( !HamJet::Types::IsValid( value.LabelType ) )
        {
            return false;
        }
        // Text is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::NVFile& value )
    {
        if ( !HamJet::Types::IsValid( value.Directory ) )
        {
            return false;
        }
        // ReadNextFile is a built-in type and therefore always valid
        if ( !HamJet::Types::IsValid( value.File ) )
        {
            return false;
        }
        // Content is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::HWVCommand& value )
    {
        // Text is a built-in type and therefore always valid
        return true;
    }
    inline bool IsValid( const HJProtocol::HWVData& value )
    {
        // Text is a built-in type and therefore always valid
        return true;
    }

}

