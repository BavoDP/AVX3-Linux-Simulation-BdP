/// Node Record for a DPIUExternalInterface Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/DPIUExternalInterfaceNodeRecord.cpp Definitions/DPIUExternalInterfaceNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/DPIUExternalInterfaceNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* DPIUExternalInterfaceNodeRecord::pInvalidContentDescription;
    uint32_t DPIUExternalInterfaceNodeRecord::EncodedSize() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += Vessel.SectionBitCount();
        // Binding
        bitCount += Binding.SectionBitCount();
        // Parameters
        bitCount += Parameters.SectionBitCount();
        // Context
        bitCount += Context.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool DPIUExternalInterfaceNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
    {
        bool result = true;
        Unpacker unpacker( pbuffer, bufferLength );
        // Vessel
        if ( result )
        {
            result = Vessel.UnpackSection( unpacker );
        }
        // Binding
        if ( result )
        {
            result = Binding.UnpackSection( unpacker );
        }
        // Parameters
        if ( result )
        {
            result = Parameters.UnpackSection( unpacker );
        }
        // Context
        if ( result )
        {
            result = Context.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t DPIUExternalInterfaceNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool DPIUExternalInterfaceNodeRecord::IsValid()
    {
        bool isValid = true;
        pInvalidContentDescription = nullptr;
        // Vessel
        if ( isValid )
        {
            isValid = Vessel.IsValid();
        }
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        // Parameters
        if ( isValid )
        {
            isValid = Parameters.IsValid();
        }
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t DPIUExternalInterfaceNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::VesselSection::IdentityData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VesselKey );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Vessel:Identity.VesselKey";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void DPIUExternalInterfaceNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::VesselSection::IsValid()
    {
        bool isValid = true;
        // Identity
        if ( isValid )
        {
            isValid = Identity.IsValid();
        }
        return isValid;
    }
    /// End of Vessel Section


    /// Binding Section


    uint32_t DPIUExternalInterfaceNodeRecord::BindingSection::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::BindingSection::PropulsionLineData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
        bitCount += PropulsionLineDataBitCount();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Line
        if ( result )
        {
            result = UnpackData( PropulsionLine, unpacker );
        }
        return result;
    }
    void DPIUExternalInterfaceNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line
        if ( isValid )
        {
            isValid = PropulsionLine.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Parameters Section


    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::HandshakeSignalsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EnableInputDIO
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>() +
        // AllowedOutputDIO
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>() +
        // AvailableOutputDIO
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>() +
        // ReadyOutputDIO
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>() +
        // InputPowerSourceRelay
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::UnpackData( HandshakeSignalsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HandshakeSignalsDataBitCount() )
        {
            return false;
        }
        data.EnableInputDIO = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        data.AllowedOutputDIO = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        data.AvailableOutputDIO = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        data.ReadyOutputDIO = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        data.InputPowerSourceRelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::PackData( const HandshakeSignalsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::HandshakeSignalsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnableInputDIO );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HandshakeSignals.EnableInputDIO";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AllowedOutputDIO );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HandshakeSignals.AllowedOutputDIO";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AvailableOutputDIO );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HandshakeSignals.AvailableOutputDIO";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReadyOutputDIO );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HandshakeSignals.ReadyOutputDIO";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputPowerSourceRelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HandshakeSignals.InputPowerSourceRelay";
            }
        }
        return isValid;
    }
    /// Demand Signals Section


    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AllocationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AzimuthDemandAIN
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>() +
        // MagnitudeDemandAIN
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::UnpackData( AllocationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AllocationDataBitCount() )
        {
            return false;
        }
        data.AzimuthDemandAIN = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        data.MagnitudeDemandAIN = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::PackData( const AllocationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AllocationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AzimuthDemandAIN );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:Allocation.AzimuthDemandAIN";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MagnitudeDemandAIN );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:Allocation.MagnitudeDemandAIN";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogIOType>() +
        // VoltageMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageOORLowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageOORHighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // CurrentMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentOORLowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentOORHighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::UnpackData( AzimuthDemandData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AzimuthDemandDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogIOType>( unpacker );
        data.VoltageMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageOORLowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageOORHighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.CurrentMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentOORLowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentOORHighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::PackData( const AzimuthDemandData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.VoltageMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.VoltageMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageOORLowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.VoltageOORLowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageOORHighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.VoltageOORHighLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.CurrentMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.CurrentMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentOORLowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.CurrentOORLowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentOORHighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:AzimuthDemand.CurrentOORHighLimit";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogIOType>() +
        // VoltageMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageOORLowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageOORHighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // CurrentMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentOORLowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentOORHighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::UnpackData( MagnitudeDemandData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < MagnitudeDemandDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogIOType>( unpacker );
        data.VoltageMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageOORLowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageOORHighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.CurrentMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentOORLowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentOORHighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::PackData( const MagnitudeDemandData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.VoltageMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.VoltageMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageOORLowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.VoltageOORLowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageOORHighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.VoltageOORHighLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.CurrentMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.CurrentMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentOORLowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.CurrentOORLowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentOORHighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DemandSignals:MagnitudeDemand.CurrentOORHighLimit";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Allocation
        bitCount += AllocationDataBitCount();
        // Azimuth Demand
        bitCount += AzimuthDemandDataBitCount();
        // Magnitude Demand
        bitCount += MagnitudeDemandDataBitCount();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Allocation
        if ( result )
        {
            result = UnpackData( Allocation, unpacker );
        }
        // Azimuth Demand
        if ( result )
        {
            result = UnpackData( AzimuthDemand, unpacker );
        }
        // Magnitude Demand
        if ( result )
        {
            result = UnpackData( MagnitudeDemand, unpacker );
        }
        return result;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::IsValid()
    {
        bool isValid = true;
        // Allocation
        if ( isValid )
        {
            isValid = Allocation.IsValid();
        }
        // Azimuth Demand
        if ( isValid )
        {
            isValid = AzimuthDemand.IsValid();
        }
        // Magnitude Demand
        if ( isValid )
        {
            isValid = MagnitudeDemand.IsValid();
        }
        return isValid;
    }
    /// End of Demand Signals Section


    /// Feedback Signals Section


    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::AllocationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AzimuthFeedbackAOUT
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>() +
        // MagnitudeFeedbackAOUT
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt4>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::UnpackData( AllocationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AllocationDataBitCount() )
        {
            return false;
        }
        data.AzimuthFeedbackAOUT = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        data.MagnitudeFeedbackAOUT = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt4>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::PackData( const AllocationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::AllocationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AzimuthFeedbackAOUT );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:Allocation.AzimuthFeedbackAOUT";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MagnitudeFeedbackAOUT );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:Allocation.MagnitudeFeedbackAOUT";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::AzimuthFeedbackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogIOType>() +
        // VoltageMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // CurrentMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::UnpackData( AzimuthFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AzimuthFeedbackDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogIOType>( unpacker );
        data.VoltageMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.CurrentMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::PackData( const AzimuthFeedbackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::AzimuthFeedbackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:AzimuthFeedback.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:AzimuthFeedback.VoltageMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:AzimuthFeedback.VoltageMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:AzimuthFeedback.CurrentMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:AzimuthFeedback.CurrentMaximum";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::MagnitudeFeedbackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogIOType>() +
        // VoltageMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // CurrentMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::UnpackData( MagnitudeFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < MagnitudeFeedbackDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogIOType>( unpacker );
        data.VoltageMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.CurrentMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::PackData( const MagnitudeFeedbackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::MagnitudeFeedbackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:MagnitudeFeedback.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:MagnitudeFeedback.VoltageMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:MagnitudeFeedback.VoltageMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:MagnitudeFeedback.CurrentMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FeedbackSignals:MagnitudeFeedback.CurrentMaximum";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Allocation
        bitCount += AllocationDataBitCount();
        // Azimuth Feedback
        bitCount += AzimuthFeedbackDataBitCount();
        // Magnitude Feedback
        bitCount += MagnitudeFeedbackDataBitCount();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Allocation
        if ( result )
        {
            result = UnpackData( Allocation, unpacker );
        }
        // Azimuth Feedback
        if ( result )
        {
            result = UnpackData( AzimuthFeedback, unpacker );
        }
        // Magnitude Feedback
        if ( result )
        {
            result = UnpackData( MagnitudeFeedback, unpacker );
        }
        return result;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::FeedbackSignalsSection::IsValid()
    {
        bool isValid = true;
        // Allocation
        if ( isValid )
        {
            isValid = Allocation.IsValid();
        }
        // Azimuth Feedback
        if ( isValid )
        {
            isValid = AzimuthFeedback.IsValid();
        }
        // Magnitude Feedback
        if ( isValid )
        {
            isValid = MagnitudeFeedback.IsValid();
        }
        return isValid;
    }
    /// End of Feedback Signals Section


    uint32_t DPIUExternalInterfaceNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Handshake Signals
        bitCount += HandshakeSignalsDataBitCount();
        // Demand Signals
        bitCount += DemandSignals.SectionBitCount();
        // Feedback Signals
        bitCount += FeedbackSignals.SectionBitCount();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Handshake Signals
        if ( result )
        {
            result = UnpackData( HandshakeSignals, unpacker );
        }
        // Demand Signals
        if ( result )
        {
            result = DemandSignals.UnpackSection( unpacker );
        }
        // Feedback Signals
        if ( result )
        {
            result = FeedbackSignals.UnpackSection( unpacker );
        }
        return result;
    }
    void DPIUExternalInterfaceNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Handshake Signals
        if ( isValid )
        {
            isValid = HandshakeSignals.IsValid();
        }
        // Demand Signals
        if ( isValid )
        {
            isValid = DemandSignals.IsValid();
        }
        // Feedback Signals
        if ( isValid )
        {
            isValid = FeedbackSignals.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t DPIUExternalInterfaceNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>() +
        // ControlPriority
        HamJet::Types::Width<HamJet::Types::HJTypes::DirectPropulsionControlPriority>();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.ControlPriority = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DirectPropulsionControlPriority>( unpacker );
        return true;
    }
    void DPIUExternalInterfaceNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ContextSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.Location";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlPriority );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.ControlPriority";
            }
        }
        return isValid;
    }
    uint32_t DPIUExternalInterfaceNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool DPIUExternalInterfaceNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void DPIUExternalInterfaceNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool DPIUExternalInterfaceNodeRecord::ContextSection::IsValid()
    {
        bool isValid = true;
        // Local
        if ( isValid )
        {
            isValid = Local.IsValid();
        }
        return isValid;
    }
    /// End of Context Section


}
// namespace AVX3


