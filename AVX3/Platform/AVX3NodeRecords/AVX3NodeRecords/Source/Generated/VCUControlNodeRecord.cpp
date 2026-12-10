/// Node Record for a VCUControl Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/VCUControlNodeRecord.cpp Definitions/VCUControlNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/VCUControlNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* VCUControlNodeRecord::pInvalidContentDescription;
    uint32_t VCUControlNodeRecord::EncodedSize() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += Vessel.SectionBitCount();
        // Binding
        bitCount += Binding.SectionBitCount();
        // Configuration
        bitCount += Configuration.SectionBitCount();
        // Parameters
        bitCount += Parameters.SectionBitCount();
        // System Ring Bus Cross Segment Units
        bitCount += SystemRingBusCrossSegmentUnits.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool VCUControlNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        // Configuration
        if ( result )
        {
            result = Configuration.UnpackSection( unpacker );
        }
        // Parameters
        if ( result )
        {
            result = Parameters.UnpackSection( unpacker );
        }
        // System Ring Bus Cross Segment Units
        if ( result )
        {
            result = SystemRingBusCrossSegmentUnits.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t VCUControlNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool VCUControlNodeRecord::IsValid()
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
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
        }
        // Parameters
        if ( isValid )
        {
            isValid = Parameters.IsValid();
        }
        // System Ring Bus Cross Segment Units
        if ( isValid )
        {
            isValid = SystemRingBusCrossSegmentUnits.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t VCUControlNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool VCUControlNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t VCUControlNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::VesselSection::IsValid()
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


    uint32_t VCUControlNodeRecord::BindingSection::AdvancedControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::AdvancedControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:AdvancedController.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::AutopilotInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( AutopilotInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const AutopilotInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::AutopilotInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:AutopilotInterface.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::VesselIOExpanderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( VesselIOExpanderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselIOExpanderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const VesselIOExpanderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::VesselIOExpanderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:VesselIOExpander.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::IntegratedBridgeSystemInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( IntegratedBridgeSystemInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IntegratedBridgeSystemInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const IntegratedBridgeSystemInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::IntegratedBridgeSystemInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:IntegratedBridgeSystemInterface.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::VoyageDataRecorderInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoyageDataRecorderInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::VoyageDataRecorderInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:VoyageDataRecorderInterface.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::PeerRemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( PeerRemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PeerRemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const PeerRemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::PeerRemoteControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PeerRemoteController.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::LocalRemoteNetworkExtenderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( LocalRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalRemoteNetworkExtenderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const LocalRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::LocalRemoteNetworkExtenderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:LocalRemoteNetworkExtender.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::PeerRemoteNetworkExtenderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackData( PeerRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PeerRemoteNetworkExtenderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PackData( const PeerRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::PeerRemoteNetworkExtenderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PeerRemoteNetworkExtender.UnitDesignReference";
            }
        }
        return isValid;
    }
    /// Propulsion Line Section


    uint32_t VCUControlNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>() +
        // JetRole
        HamJet::Types::Width<HamJet::Types::HJTypes::JetRole>() +
        // GearboxIsFitted
        1 +
        // ShaftEngagementControlIsFitted
        1 +
        // GearboxBackflushIsFitted
        1 +
        // ElectricBackflushIsFitted
        1 +
        // ElectricMachineCoupling
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricMachineCoupling>() +
        // ShaftBrakeConfiguration
        HamJet::Types::Width<HamJet::Types::HJTypes::ShaftBrakeConfiguration>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::PropulsionLineSection::UnpackData( PropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        data.GearboxIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GearboxBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ElectricBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ElectricMachineCoupling = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricMachineCoupling>( unpacker );
        data.ShaftBrakeConfiguration = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ShaftBrakeConfiguration>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PropulsionLineSection::PackData( const PropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.Location";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetRole );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.JetRole";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.GearboxIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftEngagementControlIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.ShaftEngagementControlIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxBackflushIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.GearboxBackflushIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricBackflushIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.ElectricBackflushIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricMachineCoupling );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.ElectricMachineCoupling";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftBrakeConfiguration );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.ShaftBrakeConfiguration";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::PropulsionLineSection::ElectricMachineInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // InverterCount
        HamJet::Types::Width<HamJet::Types::HJTypes::CountShorter>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::PropulsionLineSection::UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricMachineInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.InverterCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CountShorter>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::PropulsionLineSection::PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::PropulsionLineSection::ElectricMachineInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:ElectricMachineInterface.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InverterCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:ElectricMachineInterface.InverterCount";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::PropulsionLineSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Controller
        bitCount += PropulsionControllerDataBitCount();
        // Electric Machine Interface
        bitCount += _OptionMetadataBitCount;
        if ( ElectricMachineInterfaceIsFitted )
        {
            bitCount += ElectricMachineInterfaceDataBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::PropulsionLineSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Controller
        if ( result )
        {
            result = UnpackData( PropulsionController, unpacker );
        }
        // Electric Machine Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ElectricMachineInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ElectricMachineInterfaceIsFitted )
            {
                result = UnpackData( ElectricMachineInterface, unpacker );
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::PropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::PropulsionLineSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Controller
        if ( isValid )
        {
            isValid = PropulsionController.IsValid();
        }
        // Electric Machine Interface
        if ( ElectricMachineInterfaceIsFitted && isValid )
        {
            isValid = ElectricMachineInterface.IsValid();
        }
        return isValid;
    }
    /// End of Propulsion Line Section


    /// Electrical System Interface Section


    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystemInterface:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Identifier
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Identifier = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Identifier );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystemInterface:Context.Identifier";
            }
        }
        return isValid;
    }
    /// Electrical System Section


    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Scope );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystem:Context.Scope";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ElectricalControlSystemCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.ElectricalControlSystemCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricalControlSystemCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystem:Configuration.ElectricalControlSystemCount";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::EnergyStorageSystemDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // StringGroupCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // StringCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( EnergyStorageSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EnergyStorageSystemDataBitCount() )
        {
            return false;
        }
        data.StringGroupCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.StringCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const EnergyStorageSystemData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::EnergyStorageSystemData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StringGroupCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystem:EnergyStorageSystem.StringGroupCount";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StringCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystem:EnergyStorageSystem.StringCount";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Energy Storage System
        bitCount += _OptionMetadataBitCount;
        if ( EnergyStorageSystemIsFitted )
        {
            bitCount += EnergyStorageSystemDataBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Configuration
        if ( result )
        {
            result = UnpackData( Configuration, unpacker );
        }
        // Energy Storage System
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            EnergyStorageSystemIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( EnergyStorageSystemIsFitted )
            {
                result = UnpackData( EnergyStorageSystem, unpacker );
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
        }
        // Energy Storage System
        if ( EnergyStorageSystemIsFitted && isValid )
        {
            isValid = EnergyStorageSystem.IsValid();
        }
        return isValid;
    }
    /// End of Electrical System Section


    uint32_t VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        // Context
        bitCount += ContextDataBitCount();
        // Electrical System
        bitCount += ElectricalSystem.SectionBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Electrical System
        if ( result )
        {
            result = ElectricalSystem.UnpackSection( unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Electrical System
        if ( isValid )
        {
            isValid = ElectricalSystem.IsValid();
        }
        return isValid;
    }
    /// End of Electrical System Interface Section


    /// Area Section


    uint32_t VCUControlNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void VCUControlNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Engineering Station Section


    uint32_t VCUControlNodeRecord::BindingSection::EngineeringStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::EngineeringStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineeringStation:Context.AreaIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::EngineeringStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Role
        HamJet::Types::Width<HamJet::Types::HJTypes::EngineeringStationRole>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::EngineeringStationRole>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::EngineeringStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Role );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineeringStation:Configuration.Role";
            }
        }
        return isValid;
    }
    /// Engineer HMI Section


    uint32_t VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineerHMI:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::EngineerHMISection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of Engineer HMI Section


    uint32_t VCUControlNodeRecord::BindingSection::EngineeringStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Engineer HMI
        bitCount += EngineerHMI.SectionBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Configuration
        if ( result )
        {
            result = UnpackData( Configuration, unpacker );
        }
        // Engineer HMI
        if ( result )
        {
            result = EngineerHMI.UnpackSection( unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::EngineeringStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::EngineeringStationSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
        }
        // Engineer HMI
        if ( isValid )
        {
            isValid = EngineerHMI.IsValid();
        }
        return isValid;
    }
    /// End of Engineering Station Section


    /// Control Station Section


    uint32_t VCUControlNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Context.AreaIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IgnoreLock
        1 +
        // AutopilotIsAllowed
        1 +
        // DP1IsAllowed
        1 +
        // DP2IsAllowed
        1 +
        // DP3IsAllowed
        1 +
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IgnoreLock = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AutopilotIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.DP1IsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.DP2IsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.DP3IsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IgnoreLock );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.IgnoreLock";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutopilotIsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.AutopilotIsAllowed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DP1IsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.DP1IsAllowed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DP2IsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.DP2IsAllowed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DP3IsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.DP3IsAllowed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Name );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.Name";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ControlStationSection::BackupControlSetDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( BackupControlSetData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BackupControlSetDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ControlStationSection::PackData( const BackupControlSetData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::BackupControlSetData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:BackupControlSet.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Target );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:BackupControlSet.Target";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ControlStationSection::FireFightingControlSetDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( FireFightingControlSetData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FireFightingControlSetDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ControlStationSection::PackData( const FireFightingControlSetData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::FireFightingControlSetData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:FireFightingControlSet.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Target );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:FireFightingControlSet.Target";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Backup Control Set
        bitCount += BackupControlSetCountWidth;
        for (uint32_t i=0; i < BackupControlSetCount; i++)
        {
            bitCount += BackupControlSetDataBitCount();
        }
        // Fire Fighting Control Set
        bitCount += FireFightingControlSetCountWidth;
        for (uint32_t i=0; i < FireFightingControlSetCount; i++)
        {
            bitCount += FireFightingControlSetDataBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Configuration
        if ( result )
        {
            result = UnpackData( Configuration, unpacker );
        }
        // Backup Control Set
        if ( result )
        {
            result = (unpacker.RemainingBits() >= BackupControlSetCountWidth);
            BackupControlSetCount = result ? HamJet::Types::UnpackFrom<uint8_t, BackupControlSetCountWidth>( unpacker ) : 0;
            if ( BackupControlSetCount > MaximumBackupControlSetCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < BackupControlSetCount && result; i++)
                {
                    result = UnpackData( BackupControlSet[i], unpacker );
                }
            }
        }
        // Fire Fighting Control Set
        if ( result )
        {
            result = (unpacker.RemainingBits() >= FireFightingControlSetCountWidth);
            FireFightingControlSetCount = result ? HamJet::Types::UnpackFrom<uint8_t, FireFightingControlSetCountWidth>( unpacker ) : 0;
            if ( FireFightingControlSetCount > MaximumFireFightingControlSetCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < FireFightingControlSetCount && result; i++)
                {
                    result = UnpackData( FireFightingControlSet[i], unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ControlStationSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
        }
        // Backup Control Set
        if ( ( BackupControlSetCount > MaximumBackupControlSetCount ) && isValid)
        {
            // Data specifies more than the maximum count of Backup Control Set
            isValid = false;
            pInvalidContentDescription = "Invalid: ControlStation:BackupControlSetCount";
        }
        else
        {
            for( uint32_t i=0; ( i < BackupControlSetCount ) && isValid; i++ )
            {
                isValid = BackupControlSet[i].IsValid();
            }
        }
        // Fire Fighting Control Set
        if ( ( FireFightingControlSetCount > MaximumFireFightingControlSetCount ) && isValid)
        {
            // Data specifies more than the maximum count of Fire Fighting Control Set
            isValid = false;
            pInvalidContentDescription = "Invalid: ControlStation:FireFightingControlSetCount";
        }
        else
        {
            for( uint32_t i=0; ( i < FireFightingControlSetCount ) && isValid; i++ )
            {
                isValid = FireFightingControlSet[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Control Station Section


    /// Operating Position Section


    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatingPosition:Context.AreaIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatingPosition:Context.ControlStationIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IsAftFacing
        1 +
        // FiFiIsAllowed
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IsAftFacing = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.FiFiIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsAftFacing );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatingPosition:Configuration.IsAftFacing";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FiFiIsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatingPosition:Configuration.FiFiIsAllowed";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::AssociatedOperatorHMIDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( AssociatedOperatorHMIData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AssociatedOperatorHMIDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const AssociatedOperatorHMIData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::AssociatedOperatorHMIData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatingPosition:AssociatedOperatorHMI.UnitDesignReference";
            }
        }
        return isValid;
    }
    /// Operator HMI Section


    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Role
        HamJet::Types::Width<HamJet::Types::AVX3Types::OperatorHMIRole>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::OperatorHMIRole>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatorHMI:Provider.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Role );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatorHMI:Provider.Role";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::GearboxInputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackData( GearboxInputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxInputDataBitCount() )
        {
            return false;
        }
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackData( const GearboxInputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::GearboxInputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Target );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatorHMI:GearboxInput.Target";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        // Gearbox Input
        bitCount += GearboxInputCountWidth;
        for (uint32_t i=0; i < GearboxInputCount; i++)
        {
            bitCount += GearboxInputDataBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        // Gearbox Input
        if ( result )
        {
            result = (unpacker.RemainingBits() >= GearboxInputCountWidth);
            GearboxInputCount = result ? HamJet::Types::UnpackFrom<uint8_t, GearboxInputCountWidth>( unpacker ) : 0;
            if ( GearboxInputCount > MaximumGearboxInputCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < GearboxInputCount && result; i++)
                {
                    result = UnpackData( GearboxInput[i], unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        // Gearbox Input
        if ( ( GearboxInputCount > MaximumGearboxInputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Gearbox Input
            isValid = false;
            pInvalidContentDescription = "Invalid: OperatorHMI:GearboxInputCount";
        }
        else
        {
            for( uint32_t i=0; ( i < GearboxInputCount ) && isValid; i++ )
            {
                isValid = GearboxInput[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Operator HMI Section


    uint32_t VCUControlNodeRecord::BindingSection::OperatingPositionSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Associated Operator HMI
        bitCount += _OptionMetadataBitCount;
        if ( AssociatedOperatorHMIIsFitted )
        {
            bitCount += AssociatedOperatorHMIDataBitCount();
        }
        // Operator HMI
        bitCount += OperatorHMICountWidth;
        for (uint32_t i=0; i < OperatorHMICount; i++)
        {
            bitCount += OperatorHMI[i].SectionBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Configuration
        if ( result )
        {
            result = UnpackData( Configuration, unpacker );
        }
        // Associated Operator HMI
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            AssociatedOperatorHMIIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( AssociatedOperatorHMIIsFitted )
            {
                result = UnpackData( AssociatedOperatorHMI, unpacker );
            }
        }
        // Operator HMI
        if ( result )
        {
            result = (unpacker.RemainingBits() >= OperatorHMICountWidth);
            OperatorHMICount = result ? HamJet::Types::UnpackFrom<uint8_t, OperatorHMICountWidth>( unpacker ) : 0;
            if ( OperatorHMICount > MaximumOperatorHMICount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < OperatorHMICount && result; i++)
                {
                    result = OperatorHMI[i].UnpackSection( unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::OperatingPositionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::OperatingPositionSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
        }
        // Associated Operator HMI
        if ( AssociatedOperatorHMIIsFitted && isValid )
        {
            isValid = AssociatedOperatorHMI.IsValid();
        }
        // Operator HMI
        if ( ( OperatorHMICount > MaximumOperatorHMICount ) && isValid )
        {
            // Data specifies more than the maximum count of Operator HMI
            isValid = false;
            pInvalidContentDescription = "Invalid: OperatorHMICount";
        }
        else
        {
            for (uint32_t i=0; ( i < OperatorHMICount ) && isValid; i++)
            {
                isValid = OperatorHMI[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Operating Position Section


    /// Standard Control Set Section


    uint32_t VCUControlNodeRecord::BindingSection::StandardControlSetSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>() +
        // OperatingPositionIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::OperatingPositionIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        data.OperatingPositionIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OperatingPositionIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::StandardControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: StandardControlSet:Context.AreaIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: StandardControlSet:Context.ControlStationIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OperatingPositionIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: StandardControlSet:Context.OperatingPositionIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::StandardControlSetSection::HelmDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HelmDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::StandardControlSetSection::PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::HelmData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: StandardControlSet:Helm.UnitDesignReference";
            }
        }
        return isValid;
    }
    /// Targeted Inputs Section


    uint32_t VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: TargetedInputs:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surface
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlSurface>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::InputTarget>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InputDataBitCount() )
        {
            return false;
        }
        data.Surface = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlSurface>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputTarget>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Surface );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: TargetedInputs:Input.Surface";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Target );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: TargetedInputs:Input.Target";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        // Input
        bitCount += InputCountWidth;
        for (uint32_t i=0; i < InputCount; i++)
        {
            bitCount += InputDataBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        // Input
        if ( result )
        {
            result = (unpacker.RemainingBits() >= InputCountWidth);
            InputCount = result ? HamJet::Types::UnpackFrom<uint8_t, InputCountWidth>( unpacker ) : 0;
            if ( InputCount > MaximumInputCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < InputCount && result; i++)
                {
                    result = UnpackData( Input[i], unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        // Input
        if ( ( InputCount > MaximumInputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Input
            isValid = false;
            pInvalidContentDescription = "Invalid: TargetedInputs:InputCount";
        }
        else
        {
            for( uint32_t i=0; ( i < InputCount ) && isValid; i++ )
            {
                isValid = Input[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Targeted Inputs Section


    uint32_t VCUControlNodeRecord::BindingSection::StandardControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Helm
        bitCount += HelmDataBitCount();
        // Targeted Inputs
        bitCount += TargetedInputsCountWidth;
        for (uint32_t i=0; i < TargetedInputsCount; i++)
        {
            bitCount += TargetedInputs[i].SectionBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Helm
        if ( result )
        {
            result = UnpackData( Helm, unpacker );
        }
        // Targeted Inputs
        if ( result )
        {
            result = (unpacker.RemainingBits() >= TargetedInputsCountWidth);
            TargetedInputsCount = result ? HamJet::Types::UnpackFrom<uint8_t, TargetedInputsCountWidth>( unpacker ) : 0;
            if ( TargetedInputsCount > MaximumTargetedInputsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < TargetedInputsCount && result; i++)
                {
                    result = TargetedInputs[i].UnpackSection( unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::StandardControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::StandardControlSetSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Helm
        if ( isValid )
        {
            isValid = Helm.IsValid();
        }
        // Targeted Inputs
        if ( ( TargetedInputsCount > MaximumTargetedInputsCount ) && isValid )
        {
            // Data specifies more than the maximum count of Targeted Inputs
            isValid = false;
            pInvalidContentDescription = "Invalid: TargetedInputsCount";
        }
        else
        {
            for (uint32_t i=0; ( i < TargetedInputsCount ) && isValid; i++)
            {
                isValid = TargetedInputs[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Standard Control Set Section


    /// Three Axis Control Set Section


    uint32_t VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>() +
        // OperatingPositionIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::OperatingPositionIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        data.OperatingPositionIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OperatingPositionIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ThreeAxisControlSet:Context.AreaIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ThreeAxisControlSet:Context.ControlStationIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OperatingPositionIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ThreeAxisControlSet:Context.OperatingPositionIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ThreeAxisControlSet:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of Three Axis Control Set Section


    /// External Illumination Control Interface Section


    uint32_t VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalIlluminationControlInterface:Context.AreaIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalIlluminationControlInterface:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalIlluminationControlInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of External Illumination Control Interface Section


    /// External Control Station Section


    uint32_t VCUControlNodeRecord::BindingSection::ExternalControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalControlStation:Context.AreaIndex";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ExternalControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IgnoreLock
        1 +
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IgnoreLock = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IgnoreLock );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalControlStation:Configuration.IgnoreLock";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Name );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalControlStation:Configuration.Name";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ExternalControlStationSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalControlStation:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::BindingSection::ExternalControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Configuration
        if ( result )
        {
            result = UnpackData( Configuration, unpacker );
        }
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::ExternalControlStationSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
        }
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of External Control Station Section


    uint32_t VCUControlNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Advanced Controller
        bitCount += AdvancedControllerCountWidth;
        for (uint32_t i=0; i < AdvancedControllerCount; i++)
        {
            bitCount += AdvancedControllerDataBitCount();
        }
        // Autopilot Interface
        bitCount += _OptionMetadataBitCount;
        if ( AutopilotInterfaceIsFitted )
        {
            bitCount += AutopilotInterfaceDataBitCount();
        }
        // Vessel IO Expander
        bitCount += VesselIOExpanderCountWidth;
        for (uint32_t i=0; i < VesselIOExpanderCount; i++)
        {
            bitCount += VesselIOExpanderDataBitCount();
        }
        // Integrated Bridge System Interface
        bitCount += _OptionMetadataBitCount;
        if ( IntegratedBridgeSystemInterfaceIsFitted )
        {
            bitCount += IntegratedBridgeSystemInterfaceDataBitCount();
        }
        // Voyage Data Recorder Interface
        bitCount += _OptionMetadataBitCount;
        if ( VoyageDataRecorderInterfaceIsFitted )
        {
            bitCount += VoyageDataRecorderInterfaceDataBitCount();
        }
        // Peer Remote Controller
        bitCount += PeerRemoteControllerDataBitCount();
        // Local Remote Network Extender
        bitCount += LocalRemoteNetworkExtenderCountWidth;
        for (uint32_t i=0; i < LocalRemoteNetworkExtenderCount; i++)
        {
            bitCount += LocalRemoteNetworkExtenderDataBitCount();
        }
        // Peer Remote Network Extender
        bitCount += PeerRemoteNetworkExtenderCountWidth;
        for (uint32_t i=0; i < PeerRemoteNetworkExtenderCount; i++)
        {
            bitCount += PeerRemoteNetworkExtenderDataBitCount();
        }
        // Propulsion Line
        bitCount += PropulsionLineCountWidth;
        for (uint32_t i=0; i < PropulsionLineCount; i++)
        {
            bitCount += PropulsionLine[i].SectionBitCount();
        }
        // Electrical System Interface
        bitCount += ElectricalSystemInterfaceCountWidth;
        for (uint32_t i=0; i < ElectricalSystemInterfaceCount; i++)
        {
            bitCount += ElectricalSystemInterface[i].SectionBitCount();
        }
        // Area
        bitCount += AreaCountWidth;
        for (uint32_t i=0; i < AreaCount; i++)
        {
            bitCount += Area[i].SectionBitCount();
        }
        // Engineering Station
        bitCount += EngineeringStationCountWidth;
        for (uint32_t i=0; i < EngineeringStationCount; i++)
        {
            bitCount += EngineeringStation[i].SectionBitCount();
        }
        // Control Station
        bitCount += ControlStationCountWidth;
        for (uint32_t i=0; i < ControlStationCount; i++)
        {
            bitCount += ControlStation[i].SectionBitCount();
        }
        // Operating Position
        bitCount += OperatingPositionCountWidth;
        for (uint32_t i=0; i < OperatingPositionCount; i++)
        {
            bitCount += OperatingPosition[i].SectionBitCount();
        }
        // Standard Control Set
        bitCount += StandardControlSetCountWidth;
        for (uint32_t i=0; i < StandardControlSetCount; i++)
        {
            bitCount += StandardControlSet[i].SectionBitCount();
        }
        // Three Axis Control Set
        bitCount += ThreeAxisControlSetCountWidth;
        for (uint32_t i=0; i < ThreeAxisControlSetCount; i++)
        {
            bitCount += ThreeAxisControlSet[i].SectionBitCount();
        }
        // External Illumination Control Interface
        bitCount += ExternalIlluminationControlInterfaceCountWidth;
        for (uint32_t i=0; i < ExternalIlluminationControlInterfaceCount; i++)
        {
            bitCount += ExternalIlluminationControlInterface[i].SectionBitCount();
        }
        // External Control Station
        bitCount += ExternalControlStationCountWidth;
        for (uint32_t i=0; i < ExternalControlStationCount; i++)
        {
            bitCount += ExternalControlStation[i].SectionBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Advanced Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= AdvancedControllerCountWidth);
            AdvancedControllerCount = result ? HamJet::Types::UnpackFrom<uint8_t, AdvancedControllerCountWidth>( unpacker ) : 0;
            if ( AdvancedControllerCount > MaximumAdvancedControllerCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < AdvancedControllerCount && result; i++)
                {
                    result = UnpackData( AdvancedController[i], unpacker );
                }
            }
        }
        // Autopilot Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            AutopilotInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( AutopilotInterfaceIsFitted )
            {
                result = UnpackData( AutopilotInterface, unpacker );
            }
        }
        // Vessel IO Expander
        if ( result )
        {
            result = (unpacker.RemainingBits() >= VesselIOExpanderCountWidth);
            VesselIOExpanderCount = result ? HamJet::Types::UnpackFrom<uint8_t, VesselIOExpanderCountWidth>( unpacker ) : 0;
            if ( VesselIOExpanderCount > MaximumVesselIOExpanderCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < VesselIOExpanderCount && result; i++)
                {
                    result = UnpackData( VesselIOExpander[i], unpacker );
                }
            }
        }
        // Integrated Bridge System Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            IntegratedBridgeSystemInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( IntegratedBridgeSystemInterfaceIsFitted )
            {
                result = UnpackData( IntegratedBridgeSystemInterface, unpacker );
            }
        }
        // Voyage Data Recorder Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            VoyageDataRecorderInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( VoyageDataRecorderInterfaceIsFitted )
            {
                result = UnpackData( VoyageDataRecorderInterface, unpacker );
            }
        }
        // Peer Remote Controller
        if ( result )
        {
            result = UnpackData( PeerRemoteController, unpacker );
        }
        // Local Remote Network Extender
        if ( result )
        {
            result = (unpacker.RemainingBits() >= LocalRemoteNetworkExtenderCountWidth);
            LocalRemoteNetworkExtenderCount = result ? HamJet::Types::UnpackFrom<uint8_t, LocalRemoteNetworkExtenderCountWidth>( unpacker ) : 0;
            if ( LocalRemoteNetworkExtenderCount > MaximumLocalRemoteNetworkExtenderCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < LocalRemoteNetworkExtenderCount && result; i++)
                {
                    result = UnpackData( LocalRemoteNetworkExtender[i], unpacker );
                }
            }
        }
        // Peer Remote Network Extender
        if ( result )
        {
            result = (unpacker.RemainingBits() >= PeerRemoteNetworkExtenderCountWidth);
            PeerRemoteNetworkExtenderCount = result ? HamJet::Types::UnpackFrom<uint8_t, PeerRemoteNetworkExtenderCountWidth>( unpacker ) : 0;
            if ( PeerRemoteNetworkExtenderCount > MaximumPeerRemoteNetworkExtenderCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < PeerRemoteNetworkExtenderCount && result; i++)
                {
                    result = UnpackData( PeerRemoteNetworkExtender[i], unpacker );
                }
            }
        }
        // Propulsion Line
        if ( result )
        {
            result = (unpacker.RemainingBits() >= PropulsionLineCountWidth);
            PropulsionLineCount = result ? HamJet::Types::UnpackFrom<uint8_t, PropulsionLineCountWidth>( unpacker ) : 0;
            if ( PropulsionLineCount > MaximumPropulsionLineCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < PropulsionLineCount && result; i++)
                {
                    result = PropulsionLine[i].UnpackSection( unpacker );
                }
            }
        }
        // Electrical System Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ElectricalSystemInterfaceCountWidth);
            ElectricalSystemInterfaceCount = result ? HamJet::Types::UnpackFrom<uint8_t, ElectricalSystemInterfaceCountWidth>( unpacker ) : 0;
            if ( ElectricalSystemInterfaceCount > MaximumElectricalSystemInterfaceCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ElectricalSystemInterfaceCount && result; i++)
                {
                    result = ElectricalSystemInterface[i].UnpackSection( unpacker );
                }
            }
        }
        // Area
        if ( result )
        {
            result = (unpacker.RemainingBits() >= AreaCountWidth);
            AreaCount = result ? HamJet::Types::UnpackFrom<uint8_t, AreaCountWidth>( unpacker ) : 0;
            if ( AreaCount > MaximumAreaCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < AreaCount && result; i++)
                {
                    result = Area[i].UnpackSection( unpacker );
                }
            }
        }
        // Engineering Station
        if ( result )
        {
            result = (unpacker.RemainingBits() >= EngineeringStationCountWidth);
            EngineeringStationCount = result ? HamJet::Types::UnpackFrom<uint8_t, EngineeringStationCountWidth>( unpacker ) : 0;
            if ( EngineeringStationCount > MaximumEngineeringStationCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < EngineeringStationCount && result; i++)
                {
                    result = EngineeringStation[i].UnpackSection( unpacker );
                }
            }
        }
        // Control Station
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ControlStationCountWidth);
            ControlStationCount = result ? HamJet::Types::UnpackFrom<uint8_t, ControlStationCountWidth>( unpacker ) : 0;
            if ( ControlStationCount > MaximumControlStationCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ControlStationCount && result; i++)
                {
                    result = ControlStation[i].UnpackSection( unpacker );
                }
            }
        }
        // Operating Position
        if ( result )
        {
            result = (unpacker.RemainingBits() >= OperatingPositionCountWidth);
            OperatingPositionCount = result ? HamJet::Types::UnpackFrom<uint8_t, OperatingPositionCountWidth>( unpacker ) : 0;
            if ( OperatingPositionCount > MaximumOperatingPositionCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < OperatingPositionCount && result; i++)
                {
                    result = OperatingPosition[i].UnpackSection( unpacker );
                }
            }
        }
        // Standard Control Set
        if ( result )
        {
            result = (unpacker.RemainingBits() >= StandardControlSetCountWidth);
            StandardControlSetCount = result ? HamJet::Types::UnpackFrom<uint8_t, StandardControlSetCountWidth>( unpacker ) : 0;
            if ( StandardControlSetCount > MaximumStandardControlSetCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < StandardControlSetCount && result; i++)
                {
                    result = StandardControlSet[i].UnpackSection( unpacker );
                }
            }
        }
        // Three Axis Control Set
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ThreeAxisControlSetCountWidth);
            ThreeAxisControlSetCount = result ? HamJet::Types::UnpackFrom<uint8_t, ThreeAxisControlSetCountWidth>( unpacker ) : 0;
            if ( ThreeAxisControlSetCount > MaximumThreeAxisControlSetCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ThreeAxisControlSetCount && result; i++)
                {
                    result = ThreeAxisControlSet[i].UnpackSection( unpacker );
                }
            }
        }
        // External Illumination Control Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ExternalIlluminationControlInterfaceCountWidth);
            ExternalIlluminationControlInterfaceCount = result ? HamJet::Types::UnpackFrom<uint8_t, ExternalIlluminationControlInterfaceCountWidth>( unpacker ) : 0;
            if ( ExternalIlluminationControlInterfaceCount > MaximumExternalIlluminationControlInterfaceCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ExternalIlluminationControlInterfaceCount && result; i++)
                {
                    result = ExternalIlluminationControlInterface[i].UnpackSection( unpacker );
                }
            }
        }
        // External Control Station
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ExternalControlStationCountWidth);
            ExternalControlStationCount = result ? HamJet::Types::UnpackFrom<uint8_t, ExternalControlStationCountWidth>( unpacker ) : 0;
            if ( ExternalControlStationCount > MaximumExternalControlStationCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ExternalControlStationCount && result; i++)
                {
                    result = ExternalControlStation[i].UnpackSection( unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Advanced Controller
        if ( ( AdvancedControllerCount > MaximumAdvancedControllerCount ) && isValid)
        {
            // Data specifies more than the maximum count of Advanced Controller
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:AdvancedControllerCount";
        }
        else
        {
            for( uint32_t i=0; ( i < AdvancedControllerCount ) && isValid; i++ )
            {
                isValid = AdvancedController[i].IsValid();
            }
        }
        // Autopilot Interface
        if ( AutopilotInterfaceIsFitted && isValid )
        {
            isValid = AutopilotInterface.IsValid();
        }
        // Vessel IO Expander
        if ( ( VesselIOExpanderCount > MaximumVesselIOExpanderCount ) && isValid)
        {
            // Data specifies more than the maximum count of Vessel IO Expander
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:VesselIOExpanderCount";
        }
        else
        {
            for( uint32_t i=0; ( i < VesselIOExpanderCount ) && isValid; i++ )
            {
                isValid = VesselIOExpander[i].IsValid();
            }
        }
        // Integrated Bridge System Interface
        if ( IntegratedBridgeSystemInterfaceIsFitted && isValid )
        {
            isValid = IntegratedBridgeSystemInterface.IsValid();
        }
        // Voyage Data Recorder Interface
        if ( VoyageDataRecorderInterfaceIsFitted && isValid )
        {
            isValid = VoyageDataRecorderInterface.IsValid();
        }
        // Peer Remote Controller
        if ( isValid )
        {
            isValid = PeerRemoteController.IsValid();
        }
        // Local Remote Network Extender
        if ( ( LocalRemoteNetworkExtenderCount > MaximumLocalRemoteNetworkExtenderCount ) && isValid)
        {
            // Data specifies more than the maximum count of Local Remote Network Extender
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:LocalRemoteNetworkExtenderCount";
        }
        else
        {
            for( uint32_t i=0; ( i < LocalRemoteNetworkExtenderCount ) && isValid; i++ )
            {
                isValid = LocalRemoteNetworkExtender[i].IsValid();
            }
        }
        // Peer Remote Network Extender
        if ( ( PeerRemoteNetworkExtenderCount > MaximumPeerRemoteNetworkExtenderCount ) && isValid)
        {
            // Data specifies more than the maximum count of Peer Remote Network Extender
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:PeerRemoteNetworkExtenderCount";
        }
        else
        {
            for( uint32_t i=0; ( i < PeerRemoteNetworkExtenderCount ) && isValid; i++ )
            {
                isValid = PeerRemoteNetworkExtender[i].IsValid();
            }
        }
        // Propulsion Line
        if ( ( PropulsionLineCount > MaximumPropulsionLineCount ) && isValid )
        {
            // Data specifies more than the maximum count of Propulsion Line
            isValid = false;
            pInvalidContentDescription = "Invalid: PropulsionLineCount";
        }
        else
        {
            for (uint32_t i=0; ( i < PropulsionLineCount ) && isValid; i++)
            {
                isValid = PropulsionLine[i].IsValid();
            }
        }
        // Electrical System Interface
        if ( ( ElectricalSystemInterfaceCount > MaximumElectricalSystemInterfaceCount ) && isValid )
        {
            // Data specifies more than the maximum count of Electrical System Interface
            isValid = false;
            pInvalidContentDescription = "Invalid: ElectricalSystemInterfaceCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ElectricalSystemInterfaceCount ) && isValid; i++)
            {
                isValid = ElectricalSystemInterface[i].IsValid();
            }
        }
        // Area
        if ( ( AreaCount > MaximumAreaCount ) && isValid )
        {
            // Data specifies more than the maximum count of Area
            isValid = false;
            pInvalidContentDescription = "Invalid: AreaCount";
        }
        else
        {
            for (uint32_t i=0; ( i < AreaCount ) && isValid; i++)
            {
                isValid = Area[i].IsValid();
            }
        }
        // Engineering Station
        if ( ( EngineeringStationCount > MaximumEngineeringStationCount ) && isValid )
        {
            // Data specifies more than the maximum count of Engineering Station
            isValid = false;
            pInvalidContentDescription = "Invalid: EngineeringStationCount";
        }
        else
        {
            for (uint32_t i=0; ( i < EngineeringStationCount ) && isValid; i++)
            {
                isValid = EngineeringStation[i].IsValid();
            }
        }
        // Control Station
        if ( ( ControlStationCount > MaximumControlStationCount ) && isValid )
        {
            // Data specifies more than the maximum count of Control Station
            isValid = false;
            pInvalidContentDescription = "Invalid: ControlStationCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ControlStationCount ) && isValid; i++)
            {
                isValid = ControlStation[i].IsValid();
            }
        }
        // Operating Position
        if ( ( OperatingPositionCount > MaximumOperatingPositionCount ) && isValid )
        {
            // Data specifies more than the maximum count of Operating Position
            isValid = false;
            pInvalidContentDescription = "Invalid: OperatingPositionCount";
        }
        else
        {
            for (uint32_t i=0; ( i < OperatingPositionCount ) && isValid; i++)
            {
                isValid = OperatingPosition[i].IsValid();
            }
        }
        // Standard Control Set
        if ( ( StandardControlSetCount > MaximumStandardControlSetCount ) && isValid )
        {
            // Data specifies more than the maximum count of Standard Control Set
            isValid = false;
            pInvalidContentDescription = "Invalid: StandardControlSetCount";
        }
        else
        {
            for (uint32_t i=0; ( i < StandardControlSetCount ) && isValid; i++)
            {
                isValid = StandardControlSet[i].IsValid();
            }
        }
        // Three Axis Control Set
        if ( ( ThreeAxisControlSetCount > MaximumThreeAxisControlSetCount ) && isValid )
        {
            // Data specifies more than the maximum count of Three Axis Control Set
            isValid = false;
            pInvalidContentDescription = "Invalid: ThreeAxisControlSetCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ThreeAxisControlSetCount ) && isValid; i++)
            {
                isValid = ThreeAxisControlSet[i].IsValid();
            }
        }
        // External Illumination Control Interface
        if ( ( ExternalIlluminationControlInterfaceCount > MaximumExternalIlluminationControlInterfaceCount ) && isValid )
        {
            // Data specifies more than the maximum count of External Illumination Control Interface
            isValid = false;
            pInvalidContentDescription = "Invalid: ExternalIlluminationControlInterfaceCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ExternalIlluminationControlInterfaceCount ) && isValid; i++)
            {
                isValid = ExternalIlluminationControlInterface[i].IsValid();
            }
        }
        // External Control Station
        if ( ( ExternalControlStationCount > MaximumExternalControlStationCount ) && isValid )
        {
            // Data specifies more than the maximum count of External Control Station
            isValid = false;
            pInvalidContentDescription = "Invalid: ExternalControlStationCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ExternalControlStationCount ) && isValid; i++)
            {
                isValid = ExternalControlStation[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t VCUControlNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ThrustVectorControlMethodIsEnabled
        1 +
        // IsLockable
        1 +
        // IsExemptFromRegistration
        1 +
        // SDUBackupIsFitted
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.ThrustVectorControlMethodIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.IsLockable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.IsExemptFromRegistration = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.SDUBackupIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrustVectorControlMethodIsEnabled );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ThrustVectorControlMethodIsEnabled";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsLockable );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.IsLockable";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsExemptFromRegistration );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.IsExemptFromRegistration";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SDUBackupIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.SDUBackupIsFitted";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ConfigurationSection::VesselDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PropulsionType
        HamJet::Types::Width<HamJet::Types::HJTypes::VesselPropulsionType>() +
        // HybridBoostModeIsFitted
        1 +
        // HybridGenerationModeIsFitted
        1 +
        // HybridAutomaticModeIsFitted
        1 +
        // HybridPowerModeDependsOnBatterySOC
        1 +
        // HybridBoostModeRequiresButtonHold
        1 +
        // FFSIsFitted
        1 +
        // DPIsFitted
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::ConfigurationSection::UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselDataBitCount() )
        {
            return false;
        }
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        data.HybridBoostModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridGenerationModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridAutomaticModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridPowerModeDependsOnBatterySOC = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridBoostModeRequiresButtonHold = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.FFSIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.DPIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ConfigurationSection::PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ConfigurationSection::VesselData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PropulsionType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.PropulsionType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridBoostModeIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.HybridBoostModeIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridGenerationModeIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.HybridGenerationModeIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridAutomaticModeIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.HybridAutomaticModeIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridPowerModeDependsOnBatterySOC );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.HybridPowerModeDependsOnBatterySOC";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridBoostModeRequiresButtonHold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.HybridBoostModeRequiresButtonHold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FFSIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.FFSIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DPIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.DPIsFitted";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        // Vessel
        bitCount += VesselDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        // Vessel
        if ( result )
        {
            result = UnpackData( Vessel, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        // Local
        if ( isValid )
        {
            isValid = Local.IsValid();
        }
        // Vessel
        if ( isValid )
        {
            isValid = Vessel.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Parameters Section


    uint32_t VCUControlNodeRecord::ParametersSection::AutopilotDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EngageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // AutopilotPreventsDP
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( AutopilotData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotDataBitCount() )
        {
            return false;
        }
        data.EngageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.AutopilotPreventsDP = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const AutopilotData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::AutopilotData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngageLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Autopilot.EngageLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutopilotPreventsDP );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Autopilot.AutopilotPreventsDP";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::StandardControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // HelmWheelCurveId
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // HelmJoystickCurveId
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // HelmTillerCurveId
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // SteeringJoystickCurveId
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // BucketAssistedSteeringOn
        1 +
        // LeverWidth
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // CentreDemandAllocationIsCalculated
        1 +
        // CentreDemandAllocationBias
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // CombinedLeverMaximumAsternThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( StandardControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < StandardControlDataBitCount() )
        {
            return false;
        }
        data.HelmWheelCurveId = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.HelmJoystickCurveId = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.HelmTillerCurveId = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.SteeringJoystickCurveId = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.BucketAssistedSteeringOn = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.LeverWidth = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.CentreDemandAllocationIsCalculated = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.CentreDemandAllocationBias = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.CombinedLeverMaximumAsternThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const StandardControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::StandardControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HelmWheelCurveId );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.HelmWheelCurveId";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HelmJoystickCurveId );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.HelmJoystickCurveId";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HelmTillerCurveId );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.HelmTillerCurveId";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringJoystickCurveId );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.SteeringJoystickCurveId";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketAssistedSteeringOn );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.BucketAssistedSteeringOn";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LeverWidth );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.LeverWidth";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CentreDemandAllocationIsCalculated );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.CentreDemandAllocationIsCalculated";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CentreDemandAllocationBias );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.CentreDemandAllocationBias";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CombinedLeverMaximumAsternThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.CombinedLeverMaximumAsternThrottle";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::ThrottleLeverCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Input
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // Demand
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( ThrottleLeverCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ThrottleLeverCurveDataBitCount() )
        {
            return false;
        }
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.Demand = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const ThrottleLeverCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::ThrottleLeverCurveData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThrottleLeverCurve.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Demand );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThrottleLeverCurve.Demand";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::ThreeAxisControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // InitialMaximumSwayThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // InitialMaximumAheadThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // InitialMaximumAsternThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // InitialMaximumYawThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // InitialSwayHeadingCompensation
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegrees>() +
        // InitialSwaySurgeCompensation
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // FullAheadDemand
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // ZeroInputDeadband
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalBipolar>() +
        // InitialMaximumThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // IdleThrottleMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // FullThrottleMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( ThreeAxisControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ThreeAxisControlDataBitCount() )
        {
            return false;
        }
        data.InitialMaximumSwayThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.InitialMaximumAheadThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.InitialMaximumAsternThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.InitialMaximumYawThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.InitialSwayHeadingCompensation = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegrees>( unpacker );
        data.InitialSwaySurgeCompensation = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.FullAheadDemand = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.ZeroInputDeadband = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalBipolar>( unpacker );
        data.InitialMaximumThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.IdleThrottleMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.FullThrottleMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const ThreeAxisControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::ThreeAxisControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumSwayThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialMaximumSwayThrottle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumAheadThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialMaximumAheadThrottle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumAsternThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialMaximumAsternThrottle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumYawThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialMaximumYawThrottle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialSwayHeadingCompensation );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialSwayHeadingCompensation";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialSwaySurgeCompensation );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialSwaySurgeCompensation";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullAheadDemand );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.FullAheadDemand";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ZeroInputDeadband );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.ZeroInputDeadband";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.InitialMaximumThrottle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleThrottleMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.IdleThrottleMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullThrottleMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisControl.FullThrottleMinimum";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::GearboxControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GearChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // ElectricShaftEngagementWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AutomaticShaftEngagementReverseDuctThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageBipolarShortish>() +
        // AutomaticShaftEngagementThrottleThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortFine>() +
        // AutomaticShaftEngagementDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AutomaticShaftDisengagementDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxControlDataBitCount() )
        {
            return false;
        }
        data.GearChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.ElectricShaftEngagementWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AutomaticShaftEngagementReverseDuctThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageBipolarShortish>( unpacker );
        data.AutomaticShaftEngagementThrottleThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortFine>( unpacker );
        data.AutomaticShaftEngagementDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AutomaticShaftDisengagementDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::GearboxControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearChangeWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxControl.GearChangeWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricShaftEngagementWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxControl.ElectricShaftEngagementWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticShaftEngagementReverseDuctThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxControl.AutomaticShaftEngagementReverseDuctThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticShaftEngagementThrottleThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxControl.AutomaticShaftEngagementThrottleThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticShaftEngagementDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxControl.AutomaticShaftEngagementDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticShaftDisengagementDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxControl.AutomaticShaftDisengagementDelay";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::EngineControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // MaximumIdleThrottleAdjustment
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // AdvancedControlIdleThrottleLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // AdvancedControlIdleThrottleJack
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( EngineControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EngineControlDataBitCount() )
        {
            return false;
        }
        data.MaximumIdleThrottleAdjustment = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.AdvancedControlIdleThrottleLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.AdvancedControlIdleThrottleJack = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const EngineControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::EngineControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumIdleThrottleAdjustment );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EngineControl.MaximumIdleThrottleAdjustment";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AdvancedControlIdleThrottleLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EngineControl.AdvancedControlIdleThrottleLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AdvancedControlIdleThrottleJack );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EngineControl.AdvancedControlIdleThrottleJack";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::HMIDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IlluminationOffIsAllowed
        1 +
        // NightVisionModeIsAllowed
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( HMIData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HMIDataBitCount() )
        {
            return false;
        }
        data.IlluminationOffIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.NightVisionModeIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const HMIData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::HMIData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IlluminationOffIsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HMI.IlluminationOffIsAllowed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NightVisionModeIsAllowed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HMI.NightVisionModeIsAllowed";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::AdvancedControlsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SettleTimeout
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // SurgeStationaryLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>() +
        // SwayStationaryLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>() +
        // YawStationaryLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::AngularVelocity>() +
        // OnlyUseOuterPropulsionLines
        1 +
        // AllowAdvancedControlsInElectricMode
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( AdvancedControlsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControlsDataBitCount() )
        {
            return false;
        }
        data.SettleTimeout = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.SurgeStationaryLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        data.SwayStationaryLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        data.YawStationaryLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngularVelocity>( unpacker );
        data.OnlyUseOuterPropulsionLines = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowAdvancedControlsInElectricMode = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const AdvancedControlsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::AdvancedControlsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SettleTimeout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.SettleTimeout";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SurgeStationaryLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.SurgeStationaryLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SwayStationaryLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.SwayStationaryLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( YawStationaryLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.YawStationaryLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OnlyUseOuterPropulsionLines );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.OnlyUseOuterPropulsionLines";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AllowAdvancedControlsInElectricMode );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.AllowAdvancedControlsInElectricMode";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::JetOffsetsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // InX
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthHigh>() +
        // InY
        HamJet::Types::Width<HamJet::Types::HJTypes::Length>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( JetOffsetsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetOffsetsDataBitCount() )
        {
            return false;
        }
        data.InX = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthHigh>( unpacker );
        data.InY = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Length>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const JetOffsetsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::JetOffsetsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InX );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:JetOffsets.InX";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InY );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:JetOffsets.InY";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::ShoreChargingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ChargePermissionExpiryTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackData( ShoreChargingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ShoreChargingDataBitCount() )
        {
            return false;
        }
        data.ChargePermissionExpiryTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::PackData( const ShoreChargingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::ShoreChargingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ChargePermissionExpiryTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreCharging.ChargePermissionExpiryTime";
            }
        }
        return isValid;
    }
    /// Fire Fighting Section


    uint32_t VCUControlNodeRecord::ParametersSection::FireFightingSection::FiFiThrottleDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // Sensitivity
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHighShort>();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::FireFightingSection::UnpackData( FiFiThrottleData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FiFiThrottleDataBitCount() )
        {
            return false;
        }
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.Sensitivity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHighShort>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::FireFightingSection::PackData( const FiFiThrottleData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::FireFightingSection::FiFiThrottleData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FireFighting:FiFiThrottle.Maximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Sensitivity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FireFighting:FiFiThrottle.Sensitivity";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::FireFightingSection::FFSControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // FiFiIsAllowedInThreeAxisControl
        1;
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::FireFightingSection::UnpackData( FFSControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FFSControlDataBitCount() )
        {
            return false;
        }
        data.FiFiIsAllowedInThreeAxisControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::ParametersSection::FireFightingSection::PackData( const FFSControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::FireFightingSection::FFSControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FiFiIsAllowedInThreeAxisControl );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: FireFighting:FFSControl.FiFiIsAllowedInThreeAxisControl";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::ParametersSection::FireFightingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // FiFi Throttle
        bitCount += FiFiThrottleCountWidth;
        for (uint32_t i=0; i < FiFiThrottleCount; i++)
        {
            bitCount += FiFiThrottleDataBitCount();
        }
        // FFS Control
        bitCount += FFSControlDataBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::FireFightingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // FiFi Throttle
        if ( result )
        {
            result = (unpacker.RemainingBits() >= FiFiThrottleCountWidth);
            FiFiThrottleCount = result ? HamJet::Types::UnpackFrom<uint8_t, FiFiThrottleCountWidth>( unpacker ) : 0;
            if ( FiFiThrottleCount > MaximumFiFiThrottleCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < FiFiThrottleCount && result; i++)
                {
                    result = UnpackData( FiFiThrottle[i], unpacker );
                }
            }
        }
        // FFS Control
        if ( result )
        {
            result = UnpackData( FFSControl, unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::ParametersSection::FireFightingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::FireFightingSection::IsValid()
    {
        bool isValid = true;
        // FiFi Throttle
        if ( ( FiFiThrottleCount > MaximumFiFiThrottleCount ) && isValid)
        {
            // Data specifies more than the maximum count of FiFi Throttle
            isValid = false;
            pInvalidContentDescription = "Invalid: FireFighting:FiFiThrottleCount";
        }
        else
        {
            for( uint32_t i=0; ( i < FiFiThrottleCount ) && isValid; i++ )
            {
                isValid = FiFiThrottle[i].IsValid();
            }
        }
        // FFS Control
        if ( isValid )
        {
            isValid = FFSControl.IsValid();
        }
        return isValid;
    }
    /// End of Fire Fighting Section


    uint32_t VCUControlNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Autopilot
        bitCount += AutopilotDataBitCount();
        // StandardControl
        bitCount += StandardControlDataBitCount();
        // Throttle Lever Curve
        bitCount += ThrottleLeverCurveCountWidth;
        for (uint32_t i=0; i < ThrottleLeverCurveCount; i++)
        {
            bitCount += ThrottleLeverCurveDataBitCount();
        }
        // ThreeAxisControl
        bitCount += ThreeAxisControlDataBitCount();
        // Gearbox Control
        bitCount += GearboxControlDataBitCount();
        // Engine Control
        bitCount += EngineControlDataBitCount();
        // HMI
        bitCount += HMIDataBitCount();
        // Advanced Controls
        bitCount += AdvancedControlsDataBitCount();
        // Jet Offsets
        bitCount += JetOffsetsCountWidth;
        for (uint32_t i=0; i < JetOffsetsCount; i++)
        {
            bitCount += JetOffsetsDataBitCount();
        }
        // Shore Charging
        bitCount += ShoreChargingDataBitCount();
        // Fire Fighting
        bitCount += FireFighting.SectionBitCount();
        return bitCount;
    }
    bool VCUControlNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Autopilot
        if ( result )
        {
            result = UnpackData( Autopilot, unpacker );
        }
        // StandardControl
        if ( result )
        {
            result = UnpackData( StandardControl, unpacker );
        }
        // Throttle Lever Curve
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ThrottleLeverCurveCountWidth);
            ThrottleLeverCurveCount = result ? HamJet::Types::UnpackFrom<uint8_t, ThrottleLeverCurveCountWidth>( unpacker ) : 0;
            if ( ThrottleLeverCurveCount > MaximumThrottleLeverCurveCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ThrottleLeverCurveCount && result; i++)
                {
                    result = UnpackData( ThrottleLeverCurve[i], unpacker );
                }
            }
        }
        // ThreeAxisControl
        if ( result )
        {
            result = UnpackData( ThreeAxisControl, unpacker );
        }
        // Gearbox Control
        if ( result )
        {
            result = UnpackData( GearboxControl, unpacker );
        }
        // Engine Control
        if ( result )
        {
            result = UnpackData( EngineControl, unpacker );
        }
        // HMI
        if ( result )
        {
            result = UnpackData( HMI, unpacker );
        }
        // Advanced Controls
        if ( result )
        {
            result = UnpackData( AdvancedControls, unpacker );
        }
        // Jet Offsets
        if ( result )
        {
            result = (unpacker.RemainingBits() >= JetOffsetsCountWidth);
            JetOffsetsCount = result ? HamJet::Types::UnpackFrom<uint8_t, JetOffsetsCountWidth>( unpacker ) : 0;
            if ( JetOffsetsCount > MaximumJetOffsetsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < JetOffsetsCount && result; i++)
                {
                    result = UnpackData( JetOffsets[i], unpacker );
                }
            }
        }
        // Shore Charging
        if ( result )
        {
            result = UnpackData( ShoreCharging, unpacker );
        }
        // Fire Fighting
        if ( result )
        {
            result = FireFighting.UnpackSection( unpacker );
        }
        return result;
    }
    void VCUControlNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Autopilot
        if ( isValid )
        {
            isValid = Autopilot.IsValid();
        }
        // StandardControl
        if ( isValid )
        {
            isValid = StandardControl.IsValid();
        }
        // Throttle Lever Curve
        if ( ( ThrottleLeverCurveCount > MaximumThrottleLeverCurveCount ) && isValid)
        {
            // Data specifies more than the maximum count of Throttle Lever Curve
            isValid = false;
            pInvalidContentDescription = "Invalid: Parameters:ThrottleLeverCurveCount";
        }
        else
        {
            for( uint32_t i=0; ( i < ThrottleLeverCurveCount ) && isValid; i++ )
            {
                isValid = ThrottleLeverCurve[i].IsValid();
            }
        }
        // ThreeAxisControl
        if ( isValid )
        {
            isValid = ThreeAxisControl.IsValid();
        }
        // Gearbox Control
        if ( isValid )
        {
            isValid = GearboxControl.IsValid();
        }
        // Engine Control
        if ( isValid )
        {
            isValid = EngineControl.IsValid();
        }
        // HMI
        if ( isValid )
        {
            isValid = HMI.IsValid();
        }
        // Advanced Controls
        if ( isValid )
        {
            isValid = AdvancedControls.IsValid();
        }
        // Jet Offsets
        if ( ( JetOffsetsCount > MaximumJetOffsetsCount ) && isValid)
        {
            // Data specifies more than the maximum count of Jet Offsets
            isValid = false;
            pInvalidContentDescription = "Invalid: Parameters:JetOffsetsCount";
        }
        else
        {
            for( uint32_t i=0; ( i < JetOffsetsCount ) && isValid; i++ )
            {
                isValid = JetOffsets[i].IsValid();
            }
        }
        // Shore Charging
        if ( isValid )
        {
            isValid = ShoreCharging.IsValid();
        }
        // Fire Fighting
        if ( isValid )
        {
            isValid = FireFighting.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// System Ring Bus Cross Segment Units Section


    uint32_t VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::ExpectedUnitDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitType
        HamJet::Types::Width<HamJet::Types::AVX3Types::UnitType>() +
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // SystemContext
        HamJet::Types::Width<HamJet::Types::AVX3Types::SystemContext>();
        return bitCount;
    }
    bool VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::UnpackData( ExpectedUnitData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ExpectedUnitDataBitCount() )
        {
            return false;
        }
        data.UnitType = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::UnitType>( unpacker );
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.SystemContext = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::SystemContext>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::PackData( const ExpectedUnitData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::ExpectedUnitData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SystemRingBusCrossSegmentUnits:ExpectedUnit.UnitType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SystemRingBusCrossSegmentUnits:ExpectedUnit.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SystemContext );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SystemRingBusCrossSegmentUnits:ExpectedUnit.SystemContext";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::IgnoredUnitDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::UnpackData( IgnoredUnitData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IgnoredUnitDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::PackData( const IgnoredUnitData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::IgnoredUnitData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SystemRingBusCrossSegmentUnits:IgnoredUnit.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Expected Unit
        bitCount += ExpectedUnitCountWidth;
        for (uint32_t i=0; i < ExpectedUnitCount; i++)
        {
            bitCount += ExpectedUnitDataBitCount();
        }
        // Ignored Unit
        bitCount += IgnoredUnitCountWidth;
        for (uint32_t i=0; i < IgnoredUnitCount; i++)
        {
            bitCount += IgnoredUnitDataBitCount();
        }
        return bitCount;
    }
    bool VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Expected Unit
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ExpectedUnitCountWidth);
            ExpectedUnitCount = result ? HamJet::Types::UnpackFrom<uint8_t, ExpectedUnitCountWidth>( unpacker ) : 0;
            if ( ExpectedUnitCount > MaximumExpectedUnitCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ExpectedUnitCount && result; i++)
                {
                    result = UnpackData( ExpectedUnit[i], unpacker );
                }
            }
        }
        // Ignored Unit
        if ( result )
        {
            result = (unpacker.RemainingBits() >= IgnoredUnitCountWidth);
            IgnoredUnitCount = result ? HamJet::Types::UnpackFrom<uint8_t, IgnoredUnitCountWidth>( unpacker ) : 0;
            if ( IgnoredUnitCount > MaximumIgnoredUnitCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < IgnoredUnitCount && result; i++)
                {
                    result = UnpackData( IgnoredUnit[i], unpacker );
                }
            }
        }
        return result;
    }
    void VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::IsValid()
    {
        bool isValid = true;
        // Expected Unit
        if ( ( ExpectedUnitCount > MaximumExpectedUnitCount ) && isValid)
        {
            // Data specifies more than the maximum count of Expected Unit
            isValid = false;
            pInvalidContentDescription = "Invalid: SystemRingBusCrossSegmentUnits:ExpectedUnitCount";
        }
        else
        {
            for( uint32_t i=0; ( i < ExpectedUnitCount ) && isValid; i++ )
            {
                isValid = ExpectedUnit[i].IsValid();
            }
        }
        // Ignored Unit
        if ( ( IgnoredUnitCount > MaximumIgnoredUnitCount ) && isValid)
        {
            // Data specifies more than the maximum count of Ignored Unit
            isValid = false;
            pInvalidContentDescription = "Invalid: SystemRingBusCrossSegmentUnits:IgnoredUnitCount";
        }
        else
        {
            for( uint32_t i=0; ( i < IgnoredUnitCount ) && isValid; i++ )
            {
                isValid = IgnoredUnit[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of System Ring Bus Cross Segment Units Section


}
// namespace AVX3


