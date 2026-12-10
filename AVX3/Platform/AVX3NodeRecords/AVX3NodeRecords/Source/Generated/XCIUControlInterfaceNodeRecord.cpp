/// Node Record for a XCIUControlInterface Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/XCIUControlInterfaceNodeRecord.cpp Definitions/XCIUControlInterfaceNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/XCIUControlInterfaceNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* XCIUControlInterfaceNodeRecord::pInvalidContentDescription;
    uint32_t XCIUControlInterfaceNodeRecord::EncodedSize() const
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
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool XCIUControlInterfaceNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        return result;
    }
    int32_t XCIUControlInterfaceNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool XCIUControlInterfaceNodeRecord::IsValid()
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
        return isValid;
    }
    /// Vessel Section


    uint32_t XCIUControlInterfaceNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::VesselSection::IsValid()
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


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::PropulsionLineDataBitCount() const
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
        // ReverseJetControlUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // SteeringJetControlUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        data.GearboxIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ReverseJetControlUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.SteeringJetControlUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.Location";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetRole );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.JetRole";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.GearboxIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftEngagementControlIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.ShaftEngagementControlIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseJetControlUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.ReverseJetControlUnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringJetControlUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.SteeringJetControlUnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::AdvancedControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::AdvancedControllerData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::AutopilotInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::UnpackData( AutopilotInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::PackData( const AutopilotInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::AutopilotInterfaceData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // AggregatedEnergyStorageSystemIsFitted
        1;
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.AggregatedEnergyStorageSystemIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::RemoteControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:RemoteController.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AggregatedEnergyStorageSystemIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:RemoteController.AggregatedEnergyStorageSystemIsFitted";
            }
        }
        return isValid;
    }
    /// Area Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Control Station Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection::IsValid()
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
        return isValid;
    }
    /// End of Control Station Section


    /// Operating Position Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::ContextData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AssociatedOperatorHMIIsFitted
        1;
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.AssociatedOperatorHMIIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AssociatedOperatorHMIIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatingPosition:Configuration.AssociatedOperatorHMIIsFitted";
            }
        }
        return isValid;
    }
    /// Operator HMI Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::ProviderData::IsValid()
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
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of Operator HMI Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Operator HMI
        bitCount += OperatorHMI.SectionBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::UnpackSection( Unpacker& unpacker )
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
        // Operator HMI
        if ( result )
        {
            result = OperatorHMI.UnpackSection( unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::OperatingPositionSection::IsValid()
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
        // Operator HMI
        if ( isValid )
        {
            isValid = OperatorHMI.IsValid();
        }
        return isValid;
    }
    /// End of Operating Position Section


    /// Standard Control Set Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::ContextDataBitCount() const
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
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::ContextData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::HelmDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HelmDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::HelmData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IsJETsenseControlPoint
        1;
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IsJETsenseControlPoint = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsJETsenseControlPoint );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: StandardControlSet:Configuration.IsJETsenseControlPoint";
            }
        }
        return isValid;
    }
    /// Targeted Inputs Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surface
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlSurface>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::InputTarget>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InputDataBitCount() )
        {
            return false;
        }
        data.Surface = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlSurface>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputTarget>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::SectionBitCount() const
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
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackSection( Unpacker& unpacker )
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
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::IsValid()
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


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Helm
        bitCount += HelmDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Targeted Inputs
        bitCount += TargetedInputsCountWidth;
        for (uint32_t i=0; i < TargetedInputsCount; i++)
        {
            bitCount += TargetedInputs[i].SectionBitCount();
        }
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::UnpackSection( Unpacker& unpacker )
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
        // Configuration
        if ( result )
        {
            result = UnpackData( Configuration, unpacker );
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
    void XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::StandardControlSetSection::IsValid()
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
        // Configuration
        if ( isValid )
        {
            isValid = Configuration.IsValid();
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


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextDataBitCount() const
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
    bool XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ThreeAxisControlSetSection::IsValid()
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


    /// Electrical System Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderData::IsValid()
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
    /// Electrical System Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextData::IsValid()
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
    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// End of Electrical System Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        // Electrical System
        bitCount += ElectricalSystem.SectionBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        // Electrical System
        if ( result )
        {
            result = ElectricalSystem.UnpackSection( unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::ElectricalSystemInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        // Electrical System
        if ( isValid )
        {
            isValid = ElectricalSystem.IsValid();
        }
        return isValid;
    }
    /// End of Electrical System Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
        bitCount += PropulsionLineCountWidth;
        for (uint32_t i=0; i < PropulsionLineCount; i++)
        {
            bitCount += PropulsionLineDataBitCount();
        }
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
        // Remote Controller
        bitCount += RemoteControllerCountWidth;
        for (uint32_t i=0; i < RemoteControllerCount; i++)
        {
            bitCount += RemoteControllerDataBitCount();
        }
        // Area
        bitCount += AreaCountWidth;
        for (uint32_t i=0; i < AreaCount; i++)
        {
            bitCount += Area[i].SectionBitCount();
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
        // Electrical System Interface
        bitCount += ElectricalSystemInterfaceCountWidth;
        for (uint32_t i=0; i < ElectricalSystemInterfaceCount; i++)
        {
            bitCount += ElectricalSystemInterface[i].SectionBitCount();
        }
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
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
                    result = UnpackData( PropulsionLine[i], unpacker );
                }
            }
        }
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
        // Remote Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= RemoteControllerCountWidth);
            RemoteControllerCount = result ? HamJet::Types::UnpackFrom<uint8_t, RemoteControllerCountWidth>( unpacker ) : 0;
            if ( RemoteControllerCount > MaximumRemoteControllerCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < RemoteControllerCount && result; i++)
                {
                    result = UnpackData( RemoteController[i], unpacker );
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
        return result;
    }
    void XCIUControlInterfaceNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line
        if ( ( PropulsionLineCount > MaximumPropulsionLineCount ) && isValid)
        {
            // Data specifies more than the maximum count of Propulsion Line
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:PropulsionLineCount";
        }
        else
        {
            for( uint32_t i=0; ( i < PropulsionLineCount ) && isValid; i++ )
            {
                isValid = PropulsionLine[i].IsValid();
            }
        }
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
        // Remote Controller
        if ( ( RemoteControllerCount > MaximumRemoteControllerCount ) && isValid)
        {
            // Data specifies more than the maximum count of Remote Controller
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:RemoteControllerCount";
        }
        else
        {
            for( uint32_t i=0; ( i < RemoteControllerCount ) && isValid; i++ )
            {
                isValid = RemoteController[i].IsValid();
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
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t XCIUControlInterfaceNodeRecord::ConfigurationSection::VesselDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PropulsionType
        HamJet::Types::Width<HamJet::Types::HJTypes::VesselPropulsionType>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ConfigurationSection::UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselDataBitCount() )
        {
            return false;
        }
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ConfigurationSection::PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ConfigurationSection::VesselData::IsValid()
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
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ConfigurationSection::ExternalControlStationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>() +
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ConfigurationSection::UnpackData( ExternalControlStationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ExternalControlStationDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ConfigurationSection::PackData( const ExternalControlStationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ConfigurationSection::ExternalControlStationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ExternalControlStation.AreaIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ExternalControlStation.ControlStationIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Name );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ExternalControlStation.Name";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += VesselDataBitCount();
        // External Control Station
        bitCount += _OptionMetadataBitCount;
        if ( ExternalControlStationIsFitted )
        {
            bitCount += ExternalControlStationDataBitCount();
        }
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Vessel
        if ( result )
        {
            result = UnpackData( Vessel, unpacker );
        }
        // External Control Station
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ExternalControlStationIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ExternalControlStationIsFitted )
            {
                result = UnpackData( ExternalControlStation, unpacker );
            }
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        // Vessel
        if ( isValid )
        {
            isValid = Vessel.IsValid();
        }
        // External Control Station
        if ( ExternalControlStationIsFitted && isValid )
        {
            isValid = ExternalControlStation.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Parameters Section


    /// J1939 Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::GatewayDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ArbitraryAddressCapable
        1 +
        // LowestArbitraryAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>() +
        // HighestArbitraryAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>() +
        // PreferredAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>() +
        // CAN1Termination
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( GatewayData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GatewayDataBitCount() )
        {
            return false;
        }
        data.ArbitraryAddressCapable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.LowestArbitraryAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        data.HighestArbitraryAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        data.PreferredAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        data.CAN1Termination = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const GatewayData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::GatewayData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ArbitraryAddressCapable );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Gateway.ArbitraryAddressCapable";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LowestArbitraryAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Gateway.LowestArbitraryAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighestArbitraryAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Gateway.HighestArbitraryAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PreferredAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Gateway.PreferredAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CAN1Termination );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Gateway.CAN1Termination";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::StationsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PreferredAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( StationsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < StationsDataBitCount() )
        {
            return false;
        }
        data.PreferredAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const StationsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::StationsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PreferredAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Stations.PreferredAddress";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::WaterjetsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PreferredAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( WaterjetsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < WaterjetsDataBitCount() )
        {
            return false;
        }
        data.PreferredAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const WaterjetsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::WaterjetsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PreferredAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Waterjets.PreferredAddress";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::EnginesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PreferredAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( EnginesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EnginesDataBitCount() )
        {
            return false;
        }
        data.PreferredAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const EnginesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::EnginesData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PreferredAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Engines.PreferredAddress";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::ElectricalSystemAlarmControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PreferredAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( ElectricalSystemAlarmControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricalSystemAlarmControllerDataBitCount() )
        {
            return false;
        }
        data.PreferredAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const ElectricalSystemAlarmControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::ElectricalSystemAlarmControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PreferredAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:ElectricalSystemAlarmController.PreferredAddress";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::AssociatedHMIsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SourceAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( AssociatedHMIsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AssociatedHMIsDataBitCount() )
        {
            return false;
        }
        data.SourceAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const AssociatedHMIsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::AssociatedHMIsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SourceAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:AssociatedHMIs.SourceAddress";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Gateway
        bitCount += GatewayDataBitCount();
        // Stations
        bitCount += StationsCountWidth;
        for (uint32_t i=0; i < StationsCount; i++)
        {
            bitCount += StationsDataBitCount();
        }
        // Waterjets
        bitCount += WaterjetsCountWidth;
        for (uint32_t i=0; i < WaterjetsCount; i++)
        {
            bitCount += WaterjetsDataBitCount();
        }
        // Engines
        bitCount += EnginesCountWidth;
        for (uint32_t i=0; i < EnginesCount; i++)
        {
            bitCount += EnginesDataBitCount();
        }
        // Electrical System Alarm Controller
        bitCount += ElectricalSystemAlarmControllerDataBitCount();
        // Associated HMIs
        bitCount += AssociatedHMIsCountWidth;
        for (uint32_t i=0; i < AssociatedHMIsCount; i++)
        {
            bitCount += AssociatedHMIsDataBitCount();
        }
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Gateway
        if ( result )
        {
            result = UnpackData( Gateway, unpacker );
        }
        // Stations
        if ( result )
        {
            result = (unpacker.RemainingBits() >= StationsCountWidth);
            StationsCount = result ? HamJet::Types::UnpackFrom<uint8_t, StationsCountWidth>( unpacker ) : 0;
            if ( StationsCount > MaximumStationsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < StationsCount && result; i++)
                {
                    result = UnpackData( Stations[i], unpacker );
                }
            }
        }
        // Waterjets
        if ( result )
        {
            result = (unpacker.RemainingBits() >= WaterjetsCountWidth);
            WaterjetsCount = result ? HamJet::Types::UnpackFrom<uint8_t, WaterjetsCountWidth>( unpacker ) : 0;
            if ( WaterjetsCount > MaximumWaterjetsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < WaterjetsCount && result; i++)
                {
                    result = UnpackData( Waterjets[i], unpacker );
                }
            }
        }
        // Engines
        if ( result )
        {
            result = (unpacker.RemainingBits() >= EnginesCountWidth);
            EnginesCount = result ? HamJet::Types::UnpackFrom<uint8_t, EnginesCountWidth>( unpacker ) : 0;
            if ( EnginesCount > MaximumEnginesCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < EnginesCount && result; i++)
                {
                    result = UnpackData( Engines[i], unpacker );
                }
            }
        }
        // Electrical System Alarm Controller
        if ( result )
        {
            result = UnpackData( ElectricalSystemAlarmController, unpacker );
        }
        // Associated HMIs
        if ( result )
        {
            result = (unpacker.RemainingBits() >= AssociatedHMIsCountWidth);
            AssociatedHMIsCount = result ? HamJet::Types::UnpackFrom<uint8_t, AssociatedHMIsCountWidth>( unpacker ) : 0;
            if ( AssociatedHMIsCount > MaximumAssociatedHMIsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < AssociatedHMIsCount && result; i++)
                {
                    result = UnpackData( AssociatedHMIs[i], unpacker );
                }
            }
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::IsValid()
    {
        bool isValid = true;
        // Gateway
        if ( isValid )
        {
            isValid = Gateway.IsValid();
        }
        // Stations
        if ( ( StationsCount > MaximumStationsCount ) && isValid)
        {
            // Data specifies more than the maximum count of Stations
            isValid = false;
            pInvalidContentDescription = "Invalid: J1939Interface:StationsCount";
        }
        else
        {
            for( uint32_t i=0; ( i < StationsCount ) && isValid; i++ )
            {
                isValid = Stations[i].IsValid();
            }
        }
        // Waterjets
        if ( ( WaterjetsCount > MaximumWaterjetsCount ) && isValid)
        {
            // Data specifies more than the maximum count of Waterjets
            isValid = false;
            pInvalidContentDescription = "Invalid: J1939Interface:WaterjetsCount";
        }
        else
        {
            for( uint32_t i=0; ( i < WaterjetsCount ) && isValid; i++ )
            {
                isValid = Waterjets[i].IsValid();
            }
        }
        // Engines
        if ( ( EnginesCount > MaximumEnginesCount ) && isValid)
        {
            // Data specifies more than the maximum count of Engines
            isValid = false;
            pInvalidContentDescription = "Invalid: J1939Interface:EnginesCount";
        }
        else
        {
            for( uint32_t i=0; ( i < EnginesCount ) && isValid; i++ )
            {
                isValid = Engines[i].IsValid();
            }
        }
        // Electrical System Alarm Controller
        if ( isValid )
        {
            isValid = ElectricalSystemAlarmController.IsValid();
        }
        // Associated HMIs
        if ( ( AssociatedHMIsCount > MaximumAssociatedHMIsCount ) && isValid)
        {
            // Data specifies more than the maximum count of Associated HMIs
            isValid = false;
            pInvalidContentDescription = "Invalid: J1939Interface:AssociatedHMIsCount";
        }
        else
        {
            for( uint32_t i=0; ( i < AssociatedHMIsCount ) && isValid; i++ )
            {
                isValid = AssociatedHMIs[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of J1939 Interface Section


    /// CAN2 Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::GatewayDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // CAN2Termination
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::UnpackData( GatewayData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GatewayDataBitCount() )
        {
            return false;
        }
        data.CAN2Termination = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::PackData( const GatewayData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::GatewayData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CAN2Termination );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CAN2Interface:Gateway.CAN2Termination";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Gateway
        bitCount += GatewayDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Gateway
        if ( result )
        {
            result = UnpackData( Gateway, unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::CAN2InterfaceSection::IsValid()
    {
        bool isValid = true;
        // Gateway
        if ( isValid )
        {
            isValid = Gateway.IsValid();
        }
        return isValid;
    }
    /// End of CAN2 Interface Section


    /// Gearbox Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::LimitsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ThrottleOutputEngageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // ThrottleOutputDisengageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::UnpackData( LimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LimitsDataBitCount() )
        {
            return false;
        }
        data.ThrottleOutputEngageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.ThrottleOutputDisengageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::PackData( const LimitsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::LimitsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleOutputEngageLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Limits.ThrottleOutputEngageLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleOutputDisengageLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Limits.ThrottleOutputDisengageLimit";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Limits
        bitCount += LimitsCountWidth;
        for (uint32_t i=0; i < LimitsCount; i++)
        {
            bitCount += LimitsDataBitCount();
        }
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Limits
        if ( result )
        {
            result = (unpacker.RemainingBits() >= LimitsCountWidth);
            LimitsCount = result ? HamJet::Types::UnpackFrom<uint8_t, LimitsCountWidth>( unpacker ) : 0;
            if ( LimitsCount > MaximumLimitsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < LimitsCount && result; i++)
                {
                    result = UnpackData( Limits[i], unpacker );
                }
            }
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::GearboxInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Limits
        if ( ( LimitsCount > MaximumLimitsCount ) && isValid)
        {
            // Data specifies more than the maximum count of Limits
            isValid = false;
            pInvalidContentDescription = "Invalid: GearboxInterface:LimitsCount";
        }
        else
        {
            for( uint32_t i=0; ( i < LimitsCount ) && isValid; i++ )
            {
                isValid = Limits[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Gearbox Interface Section


    /// Control Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::ThreeAxisControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ZeroInputDeadband
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalBipolar>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::UnpackData( ThreeAxisControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ThreeAxisControlDataBitCount() )
        {
            return false;
        }
        data.ZeroInputDeadband = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalBipolar>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::PackData( const ThreeAxisControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::ThreeAxisControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ZeroInputDeadband );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlInterface:ThreeAxisControl.ZeroInputDeadband";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Three Axis Control
        bitCount += ThreeAxisControlDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Three Axis Control
        if ( result )
        {
            result = UnpackData( ThreeAxisControl, unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ControlInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Three Axis Control
        if ( isValid )
        {
            isValid = ThreeAxisControl.IsValid();
        }
        return isValid;
    }
    /// End of Control Interface Section


    /// External Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::RangeFeedbackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselSpeedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::UnpackData( RangeFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RangeFeedbackDataBitCount() )
        {
            return false;
        }
        data.VesselSpeedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        return true;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::PackData( const RangeFeedbackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::RangeFeedbackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VesselSpeedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalInterface:RangeFeedback.VesselSpeedThreshold";
            }
        }
        return isValid;
    }
    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Range Feedback
        bitCount += RangeFeedbackDataBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Range Feedback
        if ( result )
        {
            result = UnpackData( RangeFeedback, unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Range Feedback
        if ( isValid )
        {
            isValid = RangeFeedback.IsValid();
        }
        return isValid;
    }
    /// End of External Interface Section


    uint32_t XCIUControlInterfaceNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // J1939 Interface
        bitCount += J1939Interface.SectionBitCount();
        // CAN2 Interface
        bitCount += CAN2Interface.SectionBitCount();
        // Gearbox Interface
        bitCount += GearboxInterface.SectionBitCount();
        // Control Interface
        bitCount += ControlInterface.SectionBitCount();
        // External Interface
        bitCount += ExternalInterface.SectionBitCount();
        return bitCount;
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // J1939 Interface
        if ( result )
        {
            result = J1939Interface.UnpackSection( unpacker );
        }
        // CAN2 Interface
        if ( result )
        {
            result = CAN2Interface.UnpackSection( unpacker );
        }
        // Gearbox Interface
        if ( result )
        {
            result = GearboxInterface.UnpackSection( unpacker );
        }
        // Control Interface
        if ( result )
        {
            result = ControlInterface.UnpackSection( unpacker );
        }
        // External Interface
        if ( result )
        {
            result = ExternalInterface.UnpackSection( unpacker );
        }
        return result;
    }
    void XCIUControlInterfaceNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool XCIUControlInterfaceNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // J1939 Interface
        if ( isValid )
        {
            isValid = J1939Interface.IsValid();
        }
        // CAN2 Interface
        if ( isValid )
        {
            isValid = CAN2Interface.IsValid();
        }
        // Gearbox Interface
        if ( isValid )
        {
            isValid = GearboxInterface.IsValid();
        }
        // Control Interface
        if ( isValid )
        {
            isValid = ControlInterface.IsValid();
        }
        // External Interface
        if ( isValid )
        {
            isValid = ExternalInterface.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


}
// namespace AVX3


