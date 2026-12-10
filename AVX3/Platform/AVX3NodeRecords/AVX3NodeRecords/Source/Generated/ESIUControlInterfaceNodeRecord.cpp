/// Node Record for a ESIUControlInterface Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/ESIUControlInterfaceNodeRecord.cpp Definitions/ESIUControlInterfaceNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* ESIUControlInterfaceNodeRecord::pInvalidContentDescription;
    uint32_t ESIUControlInterfaceNodeRecord::EncodedSize() const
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
        // Context
        bitCount += Context.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool ESIUControlInterfaceNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        // Context
        if ( result )
        {
            result = Context.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t ESIUControlInterfaceNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool ESIUControlInterfaceNodeRecord::IsValid()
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
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t ESIUControlInterfaceNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t ESIUControlInterfaceNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::VesselSection::IsValid()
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


    /// AVX3 Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>() +
        // JetRole
        HamJet::Types::Width<HamJet::Types::HJTypes::JetRole>() +
        // ShaftEngagementControlIsFitted
        1 +
        // InverterCount
        HamJet::Types::Width<HamJet::Types::HJTypes::CountShorter>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InverterCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CountShorter>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::PropulsionLineData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AVX3:PropulsionLine.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AVX3:PropulsionLine.Location";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetRole );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AVX3:PropulsionLine.JetRole";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftEngagementControlIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AVX3:PropulsionLine.ShaftEngagementControlIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InverterCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AVX3:PropulsionLine.InverterCount";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::RemoteControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AVX3:RemoteController.UnitDesignReference";
            }
        }
        return isValid;
    }
    /// Area Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion-Line
        bitCount += PropulsionLineCountWidth;
        for (uint32_t i=0; i < PropulsionLineCount; i++)
        {
            bitCount += PropulsionLineDataBitCount();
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
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion-Line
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
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::IsValid()
    {
        bool isValid = true;
        // Propulsion-Line
        if ( ( PropulsionLineCount > MaximumPropulsionLineCount ) && isValid)
        {
            // Data specifies more than the maximum count of Propulsion-Line
            isValid = false;
            pInvalidContentDescription = "Invalid: AVX3:PropulsionLineCount";
        }
        else
        {
            for( uint32_t i=0; ( i < PropulsionLineCount ) && isValid; i++ )
            {
                isValid = PropulsionLine[i].IsValid();
            }
        }
        // Remote Controller
        if ( ( RemoteControllerCount > MaximumRemoteControllerCount ) && isValid)
        {
            // Data specifies more than the maximum count of Remote Controller
            isValid = false;
            pInvalidContentDescription = "Invalid: AVX3:RemoteControllerCount";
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
        return isValid;
    }
    /// End of AVX3 Section


    /// XCP Electrical System Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Scope );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: XCPElectricalSystem:Context.Scope";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::ElectricalSystemControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AlarmIndicationIsFitted
        1;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::UnpackData( ElectricalSystemControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricalSystemControllerDataBitCount() )
        {
            return false;
        }
        data.AlarmIndicationIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::PackData( const ElectricalSystemControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::ElectricalSystemControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AlarmIndicationIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: XCPElectricalSystem:ElectricalSystemController.AlarmIndicationIsFitted";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::ElectricPropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>() +
        // AlarmIndicationIsFitted
        1 +
        // GearboxInterlockIsFitted
        1;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::UnpackData( ElectricPropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricPropulsionLineDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.AlarmIndicationIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GearboxInterlockIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::PackData( const ElectricPropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::ElectricPropulsionLineData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: XCPElectricalSystem:ElectricPropulsionLine.Location";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AlarmIndicationIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: XCPElectricalSystem:ElectricPropulsionLine.AlarmIndicationIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxInterlockIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: XCPElectricalSystem:ElectricPropulsionLine.GearboxInterlockIsFitted";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::EnergyStorageSystemDataBitCount() const
    {
        // Empty
        return 0;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::UnpackData( EnergyStorageSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EnergyStorageSystemDataBitCount() )
        {
            return false;
        }
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::PackData( const EnergyStorageSystemData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::EnergyStorageSystemData::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Electrical System Controller
        bitCount += ElectricalSystemControllerDataBitCount();
        // Electric Propulsion-Line
        bitCount += ElectricPropulsionLineCountWidth;
        for (uint32_t i=0; i < ElectricPropulsionLineCount; i++)
        {
            bitCount += ElectricPropulsionLineDataBitCount();
        }
        // Energy Storage System
        bitCount += _OptionMetadataBitCount;
        if ( EnergyStorageSystemIsFitted )
        {
            bitCount += EnergyStorageSystemDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Electrical System Controller
        if ( result )
        {
            result = UnpackData( ElectricalSystemController, unpacker );
        }
        // Electric Propulsion-Line
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ElectricPropulsionLineCountWidth);
            ElectricPropulsionLineCount = result ? HamJet::Types::UnpackFrom<uint8_t, ElectricPropulsionLineCountWidth>( unpacker ) : 0;
            if ( ElectricPropulsionLineCount > MaximumElectricPropulsionLineCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ElectricPropulsionLineCount && result; i++)
                {
                    result = UnpackData( ElectricPropulsionLine[i], unpacker );
                }
            }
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
    void ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Electrical System Controller
        if ( isValid )
        {
            isValid = ElectricalSystemController.IsValid();
        }
        // Electric Propulsion-Line
        if ( ( ElectricPropulsionLineCount > MaximumElectricPropulsionLineCount ) && isValid)
        {
            // Data specifies more than the maximum count of Electric Propulsion-Line
            isValid = false;
            pInvalidContentDescription = "Invalid: XCPElectricalSystem:ElectricPropulsionLineCount";
        }
        else
        {
            for( uint32_t i=0; ( i < ElectricPropulsionLineCount ) && isValid; i++ )
            {
                isValid = ElectricPropulsionLine[i].IsValid();
            }
        }
        // Energy Storage System
        if ( EnergyStorageSystemIsFitted && isValid )
        {
            isValid = EnergyStorageSystem.IsValid();
        }
        return isValid;
    }
    /// End of XCP Electrical System Section


    /// Danfoss ECS Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Scope );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:Context.Scope";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UseHoldingRegistersForReadOnly
        1;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.UseHoldingRegistersForReadOnly = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UseHoldingRegistersForReadOnly );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:Configuration.UseHoldingRegistersForReadOnly";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V1BatteryStringGroupDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V1BatteryStringGroupLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V1BatteryStringGroupData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V1BatteryStringGroupDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V1BatteryStringGroupLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V1BatteryStringGroupData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V1BatteryStringGroupData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V1BatteryStringGroup.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2BatteryStringGroupDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V2BatteryStringGroupLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V2BatteryStringGroupData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V2BatteryStringGroupDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V2BatteryStringGroupLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V2BatteryStringGroupData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2BatteryStringGroupData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V2BatteryStringGroup.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V1DCDCConverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V1DCDCConverterLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V1DCDCConverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V1DCDCConverterDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V1DCDCConverterLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V1DCDCConverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V1DCDCConverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V1DCDCConverter.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2DCDCConverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V2DCDCConverterLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V2DCDCConverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V2DCDCConverterDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V2DCDCConverterLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V2DCDCConverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2DCDCConverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V2DCDCConverter.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V1InverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V1InverterLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V1InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V1InverterDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V1InverterLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V1InverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V1InverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V1Inverter.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2InverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout1
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding>() +
        // Layout2
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V2InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V2InverterDataBitCount() )
        {
            return false;
        }
        data.Layout1 = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding>( unpacker );
        data.Layout2 = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V2InverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2InverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout1 );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V2Inverter.Layout1";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout2 );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V2Inverter.Layout2";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2HouseInverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout1
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding>() +
        // Layout2
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( V2HouseInverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < V2HouseInverterDataBitCount() )
        {
            return false;
        }
        data.Layout1 = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding>( unpacker );
        data.Layout2 = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const V2HouseInverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::V2HouseInverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout1 );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V2HouseInverter.Layout1";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout2 );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:V2HouseInverter.Layout2";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EditronControlSystemDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Binding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::EditronControlSystemBinding2>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackData( EditronControlSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EditronControlSystemDataBitCount() )
        {
            return false;
        }
        data.Binding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::EditronControlSystemBinding2>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackData( const EditronControlSystemData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EditronControlSystemData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Binding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DanfossECS:EditronControlSystem.Binding";
            }
        }
        return isValid;
    }
    /// Electric Propulsion Line Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>() +
        // ElectricPropulsionLine
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::ElectricPropulsionLineBinding2>() +
        // ElectricMachine
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::ElectricMachineBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.ElectricPropulsionLine = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::ElectricPropulsionLineBinding2>( unpacker );
        data.ElectricMachine = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::ElectricMachineBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricPropulsionLine:Binding.Location";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricPropulsionLine );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricPropulsionLine:Binding.ElectricPropulsionLine";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricMachine );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricPropulsionLine:Binding.ElectricMachine";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::InverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Binding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::PropulsionInverterBinding>() +
        // InverterBinding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::InverterBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::UnpackData( InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InverterDataBitCount() )
        {
            return false;
        }
        data.Binding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::PropulsionInverterBinding>( unpacker );
        data.InverterBinding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::InverterBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::PackData( const InverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::InverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Binding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricPropulsionLine:Inverter.Binding";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InverterBinding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricPropulsionLine:Inverter.InverterBinding";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        // Inverter
        bitCount += InverterCountWidth;
        for (uint32_t i=0; i < InverterCount; i++)
        {
            bitCount += InverterDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        // Inverter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= InverterCountWidth);
            InverterCount = result ? HamJet::Types::UnpackFrom<uint8_t, InverterCountWidth>( unpacker ) : 0;
            if ( InverterCount > MaximumInverterCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < InverterCount && result; i++)
                {
                    result = UnpackData( Inverter[i], unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ElectricPropulsionLineSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        // Inverter
        if ( ( InverterCount > MaximumInverterCount ) && isValid)
        {
            // Data specifies more than the maximum count of Inverter
            isValid = false;
            pInvalidContentDescription = "Invalid: ElectricPropulsionLine:InverterCount";
        }
        else
        {
            for( uint32_t i=0; ( i < InverterCount ) && isValid; i++ )
            {
                isValid = Inverter[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Electric Propulsion Line Section


    /// Energy Storage System Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EnergyStorageSystem
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::EnergyStorageSystemBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.EnergyStorageSystem = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::EnergyStorageSystemBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnergyStorageSystem );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EnergyStorageSystem:Binding.EnergyStorageSystem";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::BatteryStringGroupDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Binding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::BatteryStringGroupBinding2>() +
        // DCDCConverter
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::DCDCConverterBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::UnpackData( BatteryStringGroupData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BatteryStringGroupDataBitCount() )
        {
            return false;
        }
        data.Binding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::BatteryStringGroupBinding2>( unpacker );
        data.DCDCConverter = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::DCDCConverterBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::PackData( const BatteryStringGroupData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::BatteryStringGroupData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Binding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EnergyStorageSystem:BatteryStringGroup.Binding";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DCDCConverter );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EnergyStorageSystem:BatteryStringGroup.DCDCConverter";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        // Battery String Group
        bitCount += BatteryStringGroupCountWidth;
        for (uint32_t i=0; i < BatteryStringGroupCount; i++)
        {
            bitCount += BatteryStringGroupDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        // Battery String Group
        if ( result )
        {
            result = (unpacker.RemainingBits() >= BatteryStringGroupCountWidth);
            BatteryStringGroupCount = result ? HamJet::Types::UnpackFrom<uint8_t, BatteryStringGroupCountWidth>( unpacker ) : 0;
            if ( BatteryStringGroupCount > MaximumBatteryStringGroupCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < BatteryStringGroupCount && result; i++)
                {
                    result = UnpackData( BatteryStringGroup[i], unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::EnergyStorageSystemSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        // Battery String Group
        if ( ( BatteryStringGroupCount > MaximumBatteryStringGroupCount ) && isValid)
        {
            // Data specifies more than the maximum count of Battery String Group
            isValid = false;
            pInvalidContentDescription = "Invalid: EnergyStorageSystem:BatteryStringGroupCount";
        }
        else
        {
            for( uint32_t i=0; ( i < BatteryStringGroupCount ) && isValid; i++ )
            {
                isValid = BatteryStringGroup[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Energy Storage System Section


    /// AC House Load Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ACHouseLoad
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::ACHouseLoadBinding2>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.ACHouseLoad = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::ACHouseLoadBinding2>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ACHouseLoad );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ACHouseLoad:Binding.ACHouseLoad";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::InverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Binding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::HouseInverterBinding>() +
        // InverterBinding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::InverterBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::UnpackData( InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InverterDataBitCount() )
        {
            return false;
        }
        data.Binding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::HouseInverterBinding>( unpacker );
        data.InverterBinding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::InverterBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::PackData( const InverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::InverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Binding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ACHouseLoad:Inverter.Binding";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InverterBinding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ACHouseLoad:Inverter.InverterBinding";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        // Inverter
        bitCount += InverterCountWidth;
        for (uint32_t i=0; i < InverterCount; i++)
        {
            bitCount += InverterDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        // Inverter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= InverterCountWidth);
            InverterCount = result ? HamJet::Types::UnpackFrom<uint8_t, InverterCountWidth>( unpacker ) : 0;
            if ( InverterCount > MaximumInverterCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < InverterCount && result; i++)
                {
                    result = UnpackData( Inverter[i], unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::ACHouseLoadSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        // Inverter
        if ( ( InverterCount > MaximumInverterCount ) && isValid)
        {
            // Data specifies more than the maximum count of Inverter
            isValid = false;
            pInvalidContentDescription = "Invalid: ACHouseLoad:InverterCount";
        }
        else
        {
            for( uint32_t i=0; ( i < InverterCount ) && isValid; i++ )
            {
                isValid = Inverter[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of AC House Load Section


    /// Genset Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Genset
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::GensetBinding2>() +
        // ElectricMachine
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::ElectricMachineBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.Genset = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::GensetBinding2>( unpacker );
        data.ElectricMachine = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::ElectricMachineBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Genset );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Genset:Binding.Genset";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricMachine );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Genset:Binding.ElectricMachine";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::InverterDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Binding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::GensetInverterBinding>() +
        // InverterBinding
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::InverterBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::UnpackData( InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InverterDataBitCount() )
        {
            return false;
        }
        data.Binding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::GensetInverterBinding>( unpacker );
        data.InverterBinding = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::InverterBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::PackData( const InverterData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::InverterData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Binding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Genset:Inverter.Binding";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InverterBinding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Genset:Inverter.InverterBinding";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        // Inverter
        bitCount += InverterCountWidth;
        for (uint32_t i=0; i < InverterCount; i++)
        {
            bitCount += InverterDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        // Inverter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= InverterCountWidth);
            InverterCount = result ? HamJet::Types::UnpackFrom<uint8_t, InverterCountWidth>( unpacker ) : 0;
            if ( InverterCount > MaximumInverterCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < InverterCount && result; i++)
                {
                    result = UnpackData( Inverter[i], unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::GensetSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        // Inverter
        if ( ( InverterCount > MaximumInverterCount ) && isValid)
        {
            // Data specifies more than the maximum count of Inverter
            isValid = false;
            pInvalidContentDescription = "Invalid: Genset:InverterCount";
        }
        else
        {
            for( uint32_t i=0; ( i < InverterCount ) && isValid; i++ )
            {
                isValid = Inverter[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Genset Section


    /// DC Link Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DCLink
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::DCLinkMonitorBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.DCLink = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::DCLinkMonitorBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DCLink );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: DCLink:Binding.DCLink";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::DCLinkSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        return isValid;
    }
    /// End of DC Link Section


    /// SystemControl Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SystemControl
        HamJet::Types::Width<HamJet::Types::DanfossECSTypes::SystemControllerBinding2>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.SystemControl = HamJet::Types::UnpackFrom<HamJet::Types::DanfossECSTypes::SystemControllerBinding2>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SystemControl );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SystemControl:Binding.SystemControl";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SystemControlSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        return isValid;
    }
    /// End of SystemControl Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // V1 Battery String Group
        bitCount += _OptionMetadataBitCount;
        if ( V1BatteryStringGroupIsFitted )
        {
            bitCount += V1BatteryStringGroupDataBitCount();
        }
        // V2 Battery String Group
        bitCount += _OptionMetadataBitCount;
        if ( V2BatteryStringGroupIsFitted )
        {
            bitCount += V2BatteryStringGroupDataBitCount();
        }
        // V1 DC-DC Converter
        bitCount += _OptionMetadataBitCount;
        if ( V1DCDCConverterIsFitted )
        {
            bitCount += V1DCDCConverterDataBitCount();
        }
        // V2 DC-DC Converter
        bitCount += _OptionMetadataBitCount;
        if ( V2DCDCConverterIsFitted )
        {
            bitCount += V2DCDCConverterDataBitCount();
        }
        // V1 Inverter
        bitCount += _OptionMetadataBitCount;
        if ( V1InverterIsFitted )
        {
            bitCount += V1InverterDataBitCount();
        }
        // V2 Inverter
        bitCount += _OptionMetadataBitCount;
        if ( V2InverterIsFitted )
        {
            bitCount += V2InverterDataBitCount();
        }
        // V2 House Inverter
        bitCount += _OptionMetadataBitCount;
        if ( V2HouseInverterIsFitted )
        {
            bitCount += V2HouseInverterDataBitCount();
        }
        // Editron Control System
        bitCount += EditronControlSystemCountWidth;
        for (uint32_t i=0; i < EditronControlSystemCount; i++)
        {
            bitCount += EditronControlSystemDataBitCount();
        }
        // Electric Propulsion Line
        bitCount += ElectricPropulsionLineCountWidth;
        for (uint32_t i=0; i < ElectricPropulsionLineCount; i++)
        {
            bitCount += ElectricPropulsionLine[i].SectionBitCount();
        }
        // Energy Storage System
        bitCount += _OptionMetadataBitCount;
        if ( EnergyStorageSystemIsFitted )
        {
            bitCount += EnergyStorageSystem.SectionBitCount();
        }
        // AC House Load
        bitCount += ACHouseLoadCountWidth;
        for (uint32_t i=0; i < ACHouseLoadCount; i++)
        {
            bitCount += ACHouseLoad[i].SectionBitCount();
        }
        // Genset
        bitCount += _OptionMetadataBitCount;
        if ( GensetIsFitted )
        {
            bitCount += Genset.SectionBitCount();
        }
        // DC Link
        bitCount += _OptionMetadataBitCount;
        if ( DCLinkIsFitted )
        {
            bitCount += DCLink.SectionBitCount();
        }
        // SystemControl
        bitCount += _OptionMetadataBitCount;
        if ( SystemControlIsFitted )
        {
            bitCount += SystemControl.SectionBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::UnpackSection( Unpacker& unpacker )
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
        // V1 Battery String Group
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V1BatteryStringGroupIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V1BatteryStringGroupIsFitted )
            {
                result = UnpackData( V1BatteryStringGroup, unpacker );
            }
        }
        // V2 Battery String Group
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V2BatteryStringGroupIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V2BatteryStringGroupIsFitted )
            {
                result = UnpackData( V2BatteryStringGroup, unpacker );
            }
        }
        // V1 DC-DC Converter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V1DCDCConverterIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V1DCDCConverterIsFitted )
            {
                result = UnpackData( V1DCDCConverter, unpacker );
            }
        }
        // V2 DC-DC Converter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V2DCDCConverterIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V2DCDCConverterIsFitted )
            {
                result = UnpackData( V2DCDCConverter, unpacker );
            }
        }
        // V1 Inverter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V1InverterIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V1InverterIsFitted )
            {
                result = UnpackData( V1Inverter, unpacker );
            }
        }
        // V2 Inverter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V2InverterIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V2InverterIsFitted )
            {
                result = UnpackData( V2Inverter, unpacker );
            }
        }
        // V2 House Inverter
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            V2HouseInverterIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( V2HouseInverterIsFitted )
            {
                result = UnpackData( V2HouseInverter, unpacker );
            }
        }
        // Editron Control System
        if ( result )
        {
            result = (unpacker.RemainingBits() >= EditronControlSystemCountWidth);
            EditronControlSystemCount = result ? HamJet::Types::UnpackFrom<uint8_t, EditronControlSystemCountWidth>( unpacker ) : 0;
            if ( EditronControlSystemCount > MaximumEditronControlSystemCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < EditronControlSystemCount && result; i++)
                {
                    result = UnpackData( EditronControlSystem[i], unpacker );
                }
            }
        }
        // Electric Propulsion Line
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ElectricPropulsionLineCountWidth);
            ElectricPropulsionLineCount = result ? HamJet::Types::UnpackFrom<uint8_t, ElectricPropulsionLineCountWidth>( unpacker ) : 0;
            if ( ElectricPropulsionLineCount > MaximumElectricPropulsionLineCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ElectricPropulsionLineCount && result; i++)
                {
                    result = ElectricPropulsionLine[i].UnpackSection( unpacker );
                }
            }
        }
        // Energy Storage System
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            EnergyStorageSystemIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( EnergyStorageSystemIsFitted )
            {
                result = EnergyStorageSystem.UnpackSection( unpacker );
            }
        }
        // AC House Load
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ACHouseLoadCountWidth);
            ACHouseLoadCount = result ? HamJet::Types::UnpackFrom<uint8_t, ACHouseLoadCountWidth>( unpacker ) : 0;
            if ( ACHouseLoadCount > MaximumACHouseLoadCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ACHouseLoadCount && result; i++)
                {
                    result = ACHouseLoad[i].UnpackSection( unpacker );
                }
            }
        }
        // Genset
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            GensetIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( GensetIsFitted )
            {
                result = Genset.UnpackSection( unpacker );
            }
        }
        // DC Link
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            DCLinkIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( DCLinkIsFitted )
            {
                result = DCLink.UnpackSection( unpacker );
            }
        }
        // SystemControl
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            SystemControlIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( SystemControlIsFitted )
            {
                result = SystemControl.UnpackSection( unpacker );
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection::IsValid()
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
        // V1 Battery String Group
        if ( V1BatteryStringGroupIsFitted && isValid )
        {
            isValid = V1BatteryStringGroup.IsValid();
        }
        // V2 Battery String Group
        if ( V2BatteryStringGroupIsFitted && isValid )
        {
            isValid = V2BatteryStringGroup.IsValid();
        }
        // V1 DC-DC Converter
        if ( V1DCDCConverterIsFitted && isValid )
        {
            isValid = V1DCDCConverter.IsValid();
        }
        // V2 DC-DC Converter
        if ( V2DCDCConverterIsFitted && isValid )
        {
            isValid = V2DCDCConverter.IsValid();
        }
        // V1 Inverter
        if ( V1InverterIsFitted && isValid )
        {
            isValid = V1Inverter.IsValid();
        }
        // V2 Inverter
        if ( V2InverterIsFitted && isValid )
        {
            isValid = V2Inverter.IsValid();
        }
        // V2 House Inverter
        if ( V2HouseInverterIsFitted && isValid )
        {
            isValid = V2HouseInverter.IsValid();
        }
        // Editron Control System
        if ( ( EditronControlSystemCount > MaximumEditronControlSystemCount ) && isValid)
        {
            // Data specifies more than the maximum count of Editron Control System
            isValid = false;
            pInvalidContentDescription = "Invalid: DanfossECS:EditronControlSystemCount";
        }
        else
        {
            for( uint32_t i=0; ( i < EditronControlSystemCount ) && isValid; i++ )
            {
                isValid = EditronControlSystem[i].IsValid();
            }
        }
        // Electric Propulsion Line
        if ( ( ElectricPropulsionLineCount > MaximumElectricPropulsionLineCount ) && isValid )
        {
            // Data specifies more than the maximum count of Electric Propulsion Line
            isValid = false;
            pInvalidContentDescription = "Invalid: ElectricPropulsionLineCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ElectricPropulsionLineCount ) && isValid; i++)
            {
                isValid = ElectricPropulsionLine[i].IsValid();
            }
        }
        // Energy Storage System
        if ( EnergyStorageSystemIsFitted && isValid )
        {
            isValid = EnergyStorageSystem.IsValid();
        }
        // AC House Load
        if ( ( ACHouseLoadCount > MaximumACHouseLoadCount ) && isValid )
        {
            // Data specifies more than the maximum count of AC House Load
            isValid = false;
            pInvalidContentDescription = "Invalid: ACHouseLoadCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ACHouseLoadCount ) && isValid; i++)
            {
                isValid = ACHouseLoad[i].IsValid();
            }
        }
        // Genset
        if ( GensetIsFitted && isValid )
        {
            isValid = Genset.IsValid();
        }
        // DC Link
        if ( DCLinkIsFitted && isValid )
        {
            isValid = DCLink.IsValid();
        }
        // SystemControl
        if ( SystemControlIsFitted && isValid )
        {
            isValid = SystemControl.IsValid();
        }
        return isValid;
    }
    /// End of Danfoss ECS Section


    /// Corvus ESS Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>() +
        // ModbusInterfaceVersion
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::ModbusInterfaceVersion>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        data.ModbusInterfaceVersion = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::ModbusInterfaceVersion>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Scope );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Context.Scope";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ModbusInterfaceVersion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Context.ModbusInterfaceVersion";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen1BatterySystemControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen1BatterySystemControllerLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( Gen1BatterySystemControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < Gen1BatterySystemControllerDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen1BatterySystemControllerLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const Gen1BatterySystemControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen1BatterySystemControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen1BatterySystemController.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen4BatterySystemControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding>() +
        // FaultsLayout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerFaultsLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( Gen4BatterySystemControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < Gen4BatterySystemControllerDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding>( unpacker );
        data.FaultsLayout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerFaultsLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const Gen4BatterySystemControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen4BatterySystemControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen4BatterySystemController.Layout";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FaultsLayout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen4BatterySystemController.FaultsLayout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen1BatteryStringDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen1BatteryStringLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( Gen1BatteryStringData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < Gen1BatteryStringDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen1BatteryStringLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const Gen1BatteryStringData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen1BatteryStringData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen1BatteryString.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen4BatteryStringDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen4BatteryStringLayoutBinding>() +
        // FaultsLayout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen4BatteryStringFaultsLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( Gen4BatteryStringData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < Gen4BatteryStringDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen4BatteryStringLayoutBinding>( unpacker );
        data.FaultsLayout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen4BatteryStringFaultsLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const Gen4BatteryStringData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen4BatteryStringData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen4BatteryString.Layout";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FaultsLayout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen4BatteryString.FaultsLayout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen4BatteryStackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Layout
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::Gen4BatteryStackLayoutBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( Gen4BatteryStackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < Gen4BatteryStackDataBitCount() )
        {
            return false;
        }
        data.Layout = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::Gen4BatteryStackLayoutBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const Gen4BatteryStackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::Gen4BatteryStackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Layout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:Gen4BatteryStack.Layout";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Capacity
        HamJet::Types::Width<HamJet::Types::HJTypes::Energy>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackData( BatteryStringConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BatteryStringConfigurationDataBitCount() )
        {
            return false;
        }
        data.Capacity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Energy>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackData( const BatteryStringConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Capacity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: CorvusESS:BatteryStringConfiguration.Capacity";
            }
        }
        return isValid;
    }
    /// Battery System Controllers Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // BatterySystemController
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::BatterySystemControllerBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.BatterySystemController = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::BatterySystemControllerBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BatterySystemController );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: BatterySystemControllers:Binding.BatterySystemController";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::BatteryStackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Binding
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::BatteryStackBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::UnpackData( BatteryStackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BatteryStackDataBitCount() )
        {
            return false;
        }
        data.Binding = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::BatteryStackBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::PackData( const BatteryStackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::BatteryStackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Binding );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: BatterySystemControllers:BatteryStack.Binding";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        // Battery Stack
        bitCount += _OptionMetadataBitCount;
        if ( BatteryStackIsFitted )
        {
            bitCount += BatteryStackDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        // Battery Stack
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            BatteryStackIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( BatteryStackIsFitted )
            {
                result = UnpackData( BatteryStack, unpacker );
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        // Battery Stack
        if ( BatteryStackIsFitted && isValid )
        {
            isValid = BatteryStack.IsValid();
        }
        return isValid;
    }
    /// End of Battery System Controllers Section


    /// Battery Strings Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::BindingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // BatteryString
        HamJet::Types::Width<HamJet::Types::CorvusESSTypes::BatteryStringBinding>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BindingDataBitCount() )
        {
            return false;
        }
        data.BatteryString = HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::BatteryStringBinding>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::BindingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BatteryString );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: BatteryStrings:Binding.BatteryString";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Binding
        bitCount += BindingDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Binding
        if ( result )
        {
            result = UnpackData( Binding, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatteryStringsSection::IsValid()
    {
        bool isValid = true;
        // Binding
        if ( isValid )
        {
            isValid = Binding.IsValid();
        }
        return isValid;
    }
    /// End of Battery Strings Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Gen1 Battery System Controller
        bitCount += _OptionMetadataBitCount;
        if ( Gen1BatterySystemControllerIsFitted )
        {
            bitCount += Gen1BatterySystemControllerDataBitCount();
        }
        // Gen4 Battery System Controller
        bitCount += _OptionMetadataBitCount;
        if ( Gen4BatterySystemControllerIsFitted )
        {
            bitCount += Gen4BatterySystemControllerDataBitCount();
        }
        // Gen1 Battery String
        bitCount += _OptionMetadataBitCount;
        if ( Gen1BatteryStringIsFitted )
        {
            bitCount += Gen1BatteryStringDataBitCount();
        }
        // Gen4 Battery String
        bitCount += _OptionMetadataBitCount;
        if ( Gen4BatteryStringIsFitted )
        {
            bitCount += Gen4BatteryStringDataBitCount();
        }
        // Gen4 Battery Stack
        bitCount += _OptionMetadataBitCount;
        if ( Gen4BatteryStackIsFitted )
        {
            bitCount += Gen4BatteryStackDataBitCount();
        }
        // Battery String Configuration
        bitCount += BatteryStringConfigurationDataBitCount();
        // Battery System Controllers
        bitCount += BatterySystemControllersCountWidth;
        for (uint32_t i=0; i < BatterySystemControllersCount; i++)
        {
            bitCount += BatterySystemControllers[i].SectionBitCount();
        }
        // Battery Strings
        bitCount += BatteryStringsCountWidth;
        for (uint32_t i=0; i < BatteryStringsCount; i++)
        {
            bitCount += BatteryStrings[i].SectionBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        // Gen1 Battery System Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            Gen1BatterySystemControllerIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( Gen1BatterySystemControllerIsFitted )
            {
                result = UnpackData( Gen1BatterySystemController, unpacker );
            }
        }
        // Gen4 Battery System Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            Gen4BatterySystemControllerIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( Gen4BatterySystemControllerIsFitted )
            {
                result = UnpackData( Gen4BatterySystemController, unpacker );
            }
        }
        // Gen1 Battery String
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            Gen1BatteryStringIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( Gen1BatteryStringIsFitted )
            {
                result = UnpackData( Gen1BatteryString, unpacker );
            }
        }
        // Gen4 Battery String
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            Gen4BatteryStringIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( Gen4BatteryStringIsFitted )
            {
                result = UnpackData( Gen4BatteryString, unpacker );
            }
        }
        // Gen4 Battery Stack
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            Gen4BatteryStackIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( Gen4BatteryStackIsFitted )
            {
                result = UnpackData( Gen4BatteryStack, unpacker );
            }
        }
        // Battery String Configuration
        if ( result )
        {
            result = UnpackData( BatteryStringConfiguration, unpacker );
        }
        // Battery System Controllers
        if ( result )
        {
            result = (unpacker.RemainingBits() >= BatterySystemControllersCountWidth);
            BatterySystemControllersCount = result ? HamJet::Types::UnpackFrom<uint8_t, BatterySystemControllersCountWidth>( unpacker ) : 0;
            if ( BatterySystemControllersCount > MaximumBatterySystemControllersCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < BatterySystemControllersCount && result; i++)
                {
                    result = BatterySystemControllers[i].UnpackSection( unpacker );
                }
            }
        }
        // Battery Strings
        if ( result )
        {
            result = (unpacker.RemainingBits() >= BatteryStringsCountWidth);
            BatteryStringsCount = result ? HamJet::Types::UnpackFrom<uint8_t, BatteryStringsCountWidth>( unpacker ) : 0;
            if ( BatteryStringsCount > MaximumBatteryStringsCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < BatteryStringsCount && result; i++)
                {
                    result = BatteryStrings[i].UnpackSection( unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Gen1 Battery System Controller
        if ( Gen1BatterySystemControllerIsFitted && isValid )
        {
            isValid = Gen1BatterySystemController.IsValid();
        }
        // Gen4 Battery System Controller
        if ( Gen4BatterySystemControllerIsFitted && isValid )
        {
            isValid = Gen4BatterySystemController.IsValid();
        }
        // Gen1 Battery String
        if ( Gen1BatteryStringIsFitted && isValid )
        {
            isValid = Gen1BatteryString.IsValid();
        }
        // Gen4 Battery String
        if ( Gen4BatteryStringIsFitted && isValid )
        {
            isValid = Gen4BatteryString.IsValid();
        }
        // Gen4 Battery Stack
        if ( Gen4BatteryStackIsFitted && isValid )
        {
            isValid = Gen4BatteryStack.IsValid();
        }
        // Battery String Configuration
        if ( isValid )
        {
            isValid = BatteryStringConfiguration.IsValid();
        }
        // Battery System Controllers
        if ( ( BatterySystemControllersCount > MaximumBatterySystemControllersCount ) && isValid )
        {
            // Data specifies more than the maximum count of Battery System Controllers
            isValid = false;
            pInvalidContentDescription = "Invalid: BatterySystemControllersCount";
        }
        else
        {
            for (uint32_t i=0; ( i < BatterySystemControllersCount ) && isValid; i++)
            {
                isValid = BatterySystemControllers[i].IsValid();
            }
        }
        // Battery Strings
        if ( ( BatteryStringsCount > MaximumBatteryStringsCount ) && isValid )
        {
            // Data specifies more than the maximum count of Battery Strings
            isValid = false;
            pInvalidContentDescription = "Invalid: BatteryStringsCount";
        }
        else
        {
            for (uint32_t i=0; ( i < BatteryStringsCount ) && isValid; i++)
            {
                isValid = BatteryStrings[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Corvus ESS Section


    /// InTech CLL Section


    /// Charge Controller Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::ControllerConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Address
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>() +
        // CheckCRCOnSafePlugStates
        1;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::UnpackData( ControllerConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ControllerConfigurationDataBitCount() )
        {
            return false;
        }
        data.Address = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        data.CheckCRCOnSafePlugStates = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::PackData( const ControllerConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::ControllerConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Address );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ChargeController:ControllerConfiguration.Address";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CheckCRCOnSafePlugStates );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ChargeController:ControllerConfiguration.CheckCRCOnSafePlugStates";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::ControllerIDDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ElectricVesselCommunicationControllerID
        64;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::UnpackData( ControllerIDData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ControllerIDDataBitCount() )
        {
            return false;
        }
        data.ElectricVesselCommunicationControllerID = HamJet::Types::UnpackFrom<uint64_t, 64>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::PackData( const ControllerIDData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::ControllerIDData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricVesselCommunicationControllerID );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ChargeController:ControllerID.ElectricVesselCommunicationControllerID";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Controller Configuration
        bitCount += ControllerConfigurationDataBitCount();
        // Controller ID
        bitCount += _OptionMetadataBitCount;
        if ( ControllerIDIsFitted )
        {
            bitCount += ControllerIDDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Controller Configuration
        if ( result )
        {
            result = UnpackData( ControllerConfiguration, unpacker );
        }
        // Controller ID
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ControllerIDIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ControllerIDIsFitted )
            {
                result = UnpackData( ControllerID, unpacker );
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::ChargeControllerSection::IsValid()
    {
        bool isValid = true;
        // Controller Configuration
        if ( isValid )
        {
            isValid = ControllerConfiguration.IsValid();
        }
        // Controller ID
        if ( ControllerIDIsFitted && isValid )
        {
            isValid = ControllerID.IsValid();
        }
        return isValid;
    }
    /// End of Charge Controller Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Charge Controller
        bitCount += ChargeControllerCountWidth;
        for (uint32_t i=0; i < ChargeControllerCount; i++)
        {
            bitCount += ChargeController[i].SectionBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Charge Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ChargeControllerCountWidth);
            ChargeControllerCount = result ? HamJet::Types::UnpackFrom<uint8_t, ChargeControllerCountWidth>( unpacker ) : 0;
            if ( ChargeControllerCount > MaximumChargeControllerCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ChargeControllerCount && result; i++)
                {
                    result = ChargeController[i].UnpackSection( unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::IsValid()
    {
        bool isValid = true;
        // Charge Controller
        if ( ( ChargeControllerCount > MaximumChargeControllerCount ) && isValid )
        {
            // Data specifies more than the maximum count of Charge Controller
            isValid = false;
            pInvalidContentDescription = "Invalid: ChargeControllerCount";
        }
        else
        {
            for (uint32_t i=0; ( i < ChargeControllerCount ) && isValid; i++)
            {
                isValid = ChargeController[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of InTech CLL Section


    uint32_t ESIUControlInterfaceNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // AVX3
        bitCount += AVX3.SectionBitCount();
        // XCP Electrical System
        bitCount += _OptionMetadataBitCount;
        if ( XCPElectricalSystemIsFitted )
        {
            bitCount += XCPElectricalSystem.SectionBitCount();
        }
        // Danfoss ECS
        bitCount += _OptionMetadataBitCount;
        if ( DanfossECSIsFitted )
        {
            bitCount += DanfossECS.SectionBitCount();
        }
        // Corvus ESS
        bitCount += _OptionMetadataBitCount;
        if ( CorvusESSIsFitted )
        {
            bitCount += CorvusESS.SectionBitCount();
        }
        // InTech CLL
        bitCount += InTechCLL.SectionBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // AVX3
        if ( result )
        {
            result = AVX3.UnpackSection( unpacker );
        }
        // XCP Electrical System
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            XCPElectricalSystemIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( XCPElectricalSystemIsFitted )
            {
                result = XCPElectricalSystem.UnpackSection( unpacker );
            }
        }
        // Danfoss ECS
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            DanfossECSIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( DanfossECSIsFitted )
            {
                result = DanfossECS.UnpackSection( unpacker );
            }
        }
        // Corvus ESS
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            CorvusESSIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( CorvusESSIsFitted )
            {
                result = CorvusESS.UnpackSection( unpacker );
            }
        }
        // InTech CLL
        if ( result )
        {
            result = InTechCLL.UnpackSection( unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // AVX3
        if ( isValid )
        {
            isValid = AVX3.IsValid();
        }
        // XCP Electrical System
        if ( XCPElectricalSystemIsFitted && isValid )
        {
            isValid = XCPElectricalSystem.IsValid();
        }
        // Danfoss ECS
        if ( DanfossECSIsFitted && isValid )
        {
            isValid = DanfossECS.IsValid();
        }
        // Corvus ESS
        if ( CorvusESSIsFitted && isValid )
        {
            isValid = CorvusESS.IsValid();
        }
        // InTech CLL
        if ( isValid )
        {
            isValid = InTechCLL.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::EHDUInterfaceDataBitCount() const
    {
        // Empty
        return 0;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::UnpackData( EHDUInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EHDUInterfaceDataBitCount() )
        {
            return false;
        }
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::PackData( const EHDUInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::EHDUInterfaceData::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// Electrical Control System Section


    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::InterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemInterfaceType>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::UnpackData( InterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InterfaceDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemInterfaceType>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::PackData( const InterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::InterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:Interface.Type";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::ControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Strategy
        HamJet::Types::Width<HamJet::Types::AVX3Types::ElectricalSystemControlStrategy>() +
        // SwitchboardStartIsFitted
        1 +
        // GensetStartIsFitted
        1 +
        // StopIsFitted
        1 +
        // GensetWarmUpIsFitted
        1;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::UnpackData( ControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ControlDataBitCount() )
        {
            return false;
        }
        data.Strategy = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::ElectricalSystemControlStrategy>( unpacker );
        data.SwitchboardStartIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GensetStartIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.StopIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GensetWarmUpIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::PackData( const ControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::ControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Strategy );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:Control.Strategy";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SwitchboardStartIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:Control.SwitchboardStartIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetStartIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:Control.GensetStartIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StopIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:Control.StopIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetWarmUpIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:Control.GensetWarmUpIsFitted";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Interface
        bitCount += InterfaceDataBitCount();
        // Control
        bitCount += ControlDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Interface
        if ( result )
        {
            result = UnpackData( Interface, unpacker );
        }
        // Control
        if ( result )
        {
            result = UnpackData( Control, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::ElectricalControlSystemSection::IsValid()
    {
        bool isValid = true;
        // Interface
        if ( isValid )
        {
            isValid = Interface.IsValid();
        }
        // Control
        if ( isValid )
        {
            isValid = Control.IsValid();
        }
        return isValid;
    }
    /// End of Electrical Control System Section


    /// Energy Storage System Section


    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::InterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::UnpackData( InterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InterfaceDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::PackData( const InterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::InterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EnergyStorageSystem:Interface.Type";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Interface
        bitCount += InterfaceDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Interface
        if ( result )
        {
            result = UnpackData( Interface, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::EnergyStorageSystemSection::IsValid()
    {
        bool isValid = true;
        // Interface
        if ( isValid )
        {
            isValid = Interface.IsValid();
        }
        return isValid;
    }
    /// End of Energy Storage System Section


    uint32_t ESIUControlInterfaceNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // EHDU Interface
        bitCount += _OptionMetadataBitCount;
        if ( EHDUInterfaceIsFitted )
        {
            bitCount += EHDUInterfaceDataBitCount();
        }
        // Electrical Control System
        bitCount += ElectricalControlSystem.SectionBitCount();
        // Energy Storage System
        bitCount += EnergyStorageSystem.SectionBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // EHDU Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            EHDUInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( EHDUInterfaceIsFitted )
            {
                result = UnpackData( EHDUInterface, unpacker );
            }
        }
        // Electrical Control System
        if ( result )
        {
            result = ElectricalControlSystem.UnpackSection( unpacker );
        }
        // Energy Storage System
        if ( result )
        {
            result = EnergyStorageSystem.UnpackSection( unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        // EHDU Interface
        if ( EHDUInterfaceIsFitted && isValid )
        {
            isValid = EHDUInterface.IsValid();
        }
        // Electrical Control System
        if ( isValid )
        {
            isValid = ElectricalControlSystem.IsValid();
        }
        // Energy Storage System
        if ( isValid )
        {
            isValid = EnergyStorageSystem.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Parameters Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::InternetProtocolDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IPAddress
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>() +
        // NetworkMaskLength
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt6>() +
        // Gateway
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( InternetProtocolData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InternetProtocolDataBitCount() )
        {
            return false;
        }
        data.IPAddress = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        data.NetworkMaskLength = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt6>( unpacker );
        data.Gateway = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const InternetProtocolData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::InternetProtocolData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IPAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InternetProtocol.IPAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NetworkMaskLength );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InternetProtocol.NetworkMaskLength";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Gateway );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InternetProtocol.Gateway";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::BatteryDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SOCFullLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageBipolar>() +
        // SOCLowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageBipolar>() +
        // SOCLowLowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageBipolar>() +
        // BatteryConnectionMode
        HamJet::Types::Width<HamJet::Types::HJTypes::BatteryConnectionMode>() +
        // AutoDisconnectTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>() +
        // AutoConnectIsFitted
        1 +
        // TotalChargePowerLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( BatteryData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BatteryDataBitCount() )
        {
            return false;
        }
        data.SOCFullLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageBipolar>( unpacker );
        data.SOCLowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageBipolar>( unpacker );
        data.SOCLowLowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageBipolar>( unpacker );
        data.BatteryConnectionMode = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::BatteryConnectionMode>( unpacker );
        data.AutoDisconnectTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        data.AutoConnectIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.TotalChargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const BatteryData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::BatteryData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SOCFullLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.SOCFullLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SOCLowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.SOCLowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SOCLowLowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.SOCLowLowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BatteryConnectionMode );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.BatteryConnectionMode";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutoDisconnectTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.AutoDisconnectTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutoConnectIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.AutoConnectIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( TotalChargePowerLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Battery.TotalChargePowerLimit";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::DCLinkDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // LowVoltageWarningLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageVeryHigh>() +
        // LowVoltageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageVeryHigh>() +
        // HighVoltageWarningLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageVeryHigh>() +
        // HighVoltageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageVeryHigh>() +
        // RiseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( DCLinkData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DCLinkDataBitCount() )
        {
            return false;
        }
        data.LowVoltageWarningLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageVeryHigh>( unpacker );
        data.LowVoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageVeryHigh>( unpacker );
        data.HighVoltageWarningLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageVeryHigh>( unpacker );
        data.HighVoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageVeryHigh>( unpacker );
        data.RiseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const DCLinkData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::DCLinkData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LowVoltageWarningLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:DCLink.LowVoltageWarningLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LowVoltageLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:DCLink.LowVoltageLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighVoltageWarningLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:DCLink.HighVoltageWarningLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighVoltageLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:DCLink.HighVoltageLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RiseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:DCLink.RiseTime";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricMachineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ModeChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>() +
        // RPMFollowUpWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>() +
        // InvertRotationSense
        1;
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( ElectricMachineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricMachineDataBitCount() )
        {
            return false;
        }
        data.ModeChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        data.RPMFollowUpWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        data.InvertRotationSense = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const ElectricMachineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricMachineData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ModeChangeWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricMachine.ModeChangeWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RPMFollowUpWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricMachine.RPMFollowUpWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InvertRotationSense );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricMachine.InvertRotationSense";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalSystemDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ModeCommandAcknowledgeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalHighShortFine>() +
        // ModeCommandCompletionWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine>() +
        // ModeCommandAllowedTimeout
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine>() +
        // HouseLoadStartupWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalHighShortFine>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( ElectricalSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricalSystemDataBitCount() )
        {
            return false;
        }
        data.ModeCommandAcknowledgeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalHighShortFine>( unpacker );
        data.ModeCommandCompletionWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine>( unpacker );
        data.ModeCommandAllowedTimeout = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine>( unpacker );
        data.HouseLoadStartupWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalHighShortFine>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const ElectricalSystemData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalSystemData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ModeCommandAcknowledgeWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricalSystem.ModeCommandAcknowledgeWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ModeCommandCompletionWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricalSystem.ModeCommandCompletionWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ModeCommandAllowedTimeout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricalSystem.ModeCommandAllowedTimeout";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HouseLoadStartupWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ElectricalSystem.HouseLoadStartupWaitTime";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::GearboxRatiosDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DriveRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>() +
        // BackflushRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( GearboxRatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxRatiosDataBitCount() )
        {
            return false;
        }
        data.DriveRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.BackflushRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const GearboxRatiosData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::GearboxRatiosData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxRatios.DriveRatio";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxRatios.BackflushRatio";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ShoreChargingInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SourceAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>() +
        // VoltageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageVeryHigh>() +
        // CurrentLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentBipolarUltraHigh>() +
        // PowerLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
        // VoltageTarget
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageVeryHigh>() +
        // VoltageSlewRateLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageSlewRateVeryHighShort>() +
        // CurrentSlewRateLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentSlewRateUltraHighShort>() +
        // InitialCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentBipolarUltraHigh>() +
        // MaximumUnderconnectedCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShorter>() +
        // BatteryChargePowerControlMargin
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
        // PlugLockDelayTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalShorter>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( ShoreChargingInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ShoreChargingInterfaceDataBitCount() )
        {
            return false;
        }
        data.SourceAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        data.VoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageVeryHigh>( unpacker );
        data.CurrentLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentBipolarUltraHigh>( unpacker );
        data.PowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        data.VoltageTarget = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageVeryHigh>( unpacker );
        data.VoltageSlewRateLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageSlewRateVeryHighShort>( unpacker );
        data.CurrentSlewRateLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentSlewRateUltraHighShort>( unpacker );
        data.InitialCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentBipolarUltraHigh>( unpacker );
        data.MaximumUnderconnectedCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShorter>( unpacker );
        data.BatteryChargePowerControlMargin = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        data.PlugLockDelayTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalShorter>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const ShoreChargingInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ShoreChargingInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SourceAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.SourceAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.VoltageLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.CurrentLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.PowerLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageTarget );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.VoltageTarget";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageSlewRateLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.VoltageSlewRateLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentSlewRateLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.CurrentSlewRateLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialCurrent );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.InitialCurrent";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumUnderconnectedCurrent );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.MaximumUnderconnectedCurrent";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BatteryChargePowerControlMargin );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.BatteryChargePowerControlMargin";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PlugLockDelayTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ShoreChargingInterface.PlugLockDelayTime";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::BatteryChargeLevelsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DeadFlatIfBelowReportedSOC
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // FlatIfBelowReportedSOC
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // FullIfBelowReportedSOC
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // LowIfBelowUserSOC
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // MediumIfBelowUserSOC
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( BatteryChargeLevelsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BatteryChargeLevelsDataBitCount() )
        {
            return false;
        }
        data.DeadFlatIfBelowReportedSOC = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.FlatIfBelowReportedSOC = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.FullIfBelowReportedSOC = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.LowIfBelowUserSOC = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.MediumIfBelowUserSOC = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const BatteryChargeLevelsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::BatteryChargeLevelsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DeadFlatIfBelowReportedSOC );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:BatteryChargeLevels.DeadFlatIfBelowReportedSOC";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FlatIfBelowReportedSOC );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:BatteryChargeLevels.FlatIfBelowReportedSOC";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullIfBelowReportedSOC );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:BatteryChargeLevels.FullIfBelowReportedSOC";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LowIfBelowUserSOC );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:BatteryChargeLevels.LowIfBelowUserSOC";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MediumIfBelowUserSOC );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:BatteryChargeLevels.MediumIfBelowUserSOC";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::EnergyStorageSystemMonitoringDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // CellHighVoltageAlarmThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageLowShortish>() +
        // CellHighVoltageWarningThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageLowShortish>() +
        // CellLowVoltageWarningThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageLowShortish>() +
        // CellLowVoltageAlarmThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageLowShortish>() +
        // CellHighTemperatureAlarmThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // CellHighTemperatureWarningThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // CellLowTemperatureWarningThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // CellLowTemperatureAlarmThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackData( EnergyStorageSystemMonitoringData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EnergyStorageSystemMonitoringDataBitCount() )
        {
            return false;
        }
        data.CellHighVoltageAlarmThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageLowShortish>( unpacker );
        data.CellHighVoltageWarningThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageLowShortish>( unpacker );
        data.CellLowVoltageWarningThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageLowShortish>( unpacker );
        data.CellLowVoltageAlarmThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageLowShortish>( unpacker );
        data.CellHighTemperatureAlarmThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.CellHighTemperatureWarningThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.CellLowTemperatureWarningThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.CellLowTemperatureAlarmThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackData( const EnergyStorageSystemMonitoringData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::EnergyStorageSystemMonitoringData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellHighVoltageAlarmThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellHighVoltageAlarmThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellHighVoltageWarningThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellHighVoltageWarningThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellLowVoltageWarningThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellLowVoltageWarningThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellLowVoltageAlarmThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellLowVoltageAlarmThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellHighTemperatureAlarmThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellHighTemperatureAlarmThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellHighTemperatureWarningThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellHighTemperatureWarningThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellLowTemperatureWarningThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellLowTemperatureWarningThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CellLowTemperatureAlarmThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:EnergyStorageSystemMonitoring.CellLowTemperatureAlarmThreshold";
            }
        }
        return isValid;
    }
    /// Electrical Control System Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::ECSModbusTCPConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // MaximumRequestGap
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt16>() +
        // TargetCycleTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::UnpackData( ECSModbusTCPConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ECSModbusTCPConfigurationDataBitCount() )
        {
            return false;
        }
        data.MaximumRequestGap = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
        data.TargetCycleTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::PackData( const ECSModbusTCPConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::ECSModbusTCPConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumRequestGap );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:ECSModbusTCPConfiguration.MaximumRequestGap";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( TargetCycleTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:ECSModbusTCPConfiguration.TargetCycleTime";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::ECSModbusTCPSocketDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IPAddress
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>() +
        // Port
        HamJet::Types::Width<HamJet::Types::HJTypes::InternetPort>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::UnpackData( ECSModbusTCPSocketData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ECSModbusTCPSocketDataBitCount() )
        {
            return false;
        }
        data.IPAddress = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        data.Port = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InternetPort>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::PackData( const ECSModbusTCPSocketData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::ECSModbusTCPSocketData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IPAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:ECSModbusTCPSocket.IPAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Port );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:ECSModbusTCPSocket.Port";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::BSCModbusTCPConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // MaximumRequestGap
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt16>() +
        // TargetCycleTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::UnpackData( BSCModbusTCPConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BSCModbusTCPConfigurationDataBitCount() )
        {
            return false;
        }
        data.MaximumRequestGap = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
        data.TargetCycleTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::PackData( const BSCModbusTCPConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::BSCModbusTCPConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumRequestGap );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPConfiguration.MaximumRequestGap";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( TargetCycleTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPConfiguration.TargetCycleTime";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::BSCModbusTCPSocketSequenceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // BaseIPAddress
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>() +
        // BasePort
        HamJet::Types::Width<HamJet::Types::HJTypes::InternetPort>() +
        // IncrementIPAddress
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>() +
        // IncrementPort
        HamJet::Types::Width<HamJet::Types::HJTypes::InternetPort>() +
        // SecondaryBaseIPAddress
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>() +
        // SecondaryBasePort
        HamJet::Types::Width<HamJet::Types::HJTypes::InternetPort>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::UnpackData( BSCModbusTCPSocketSequenceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BSCModbusTCPSocketSequenceDataBitCount() )
        {
            return false;
        }
        data.BaseIPAddress = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        data.BasePort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InternetPort>( unpacker );
        data.IncrementIPAddress = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        data.IncrementPort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InternetPort>( unpacker );
        data.SecondaryBaseIPAddress = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        data.SecondaryBasePort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InternetPort>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::PackData( const BSCModbusTCPSocketSequenceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::BSCModbusTCPSocketSequenceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BaseIPAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPSocketSequence.BaseIPAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BasePort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPSocketSequence.BasePort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IncrementIPAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPSocketSequence.IncrementIPAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IncrementPort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPSocketSequence.IncrementPort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SecondaryBaseIPAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPSocketSequence.SecondaryBaseIPAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SecondaryBasePort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:BSCModbusTCPSocketSequence.SecondaryBasePort";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::RedundantPeerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IPAddress
        HamJet::Types::Width<HamJet::Types::HJTypes::IPv4Address>() +
        // NegotiationUDPPort
        HamJet::Types::Width<HamJet::Types::HJTypes::InternetPort>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::UnpackData( RedundantPeerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RedundantPeerDataBitCount() )
        {
            return false;
        }
        data.IPAddress = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::IPv4Address>( unpacker );
        data.NegotiationUDPPort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InternetPort>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::PackData( const RedundantPeerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::RedundantPeerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IPAddress );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:RedundantPeer.IPAddress";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NegotiationUDPPort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalControlSystem:RedundantPeer.NegotiationUDPPort";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // ECS Modbus TCP Configuration
        bitCount += ECSModbusTCPConfigurationDataBitCount();
        // ECS Modbus TCP Socket
        bitCount += ECSModbusTCPSocketCountWidth;
        for (uint32_t i=0; i < ECSModbusTCPSocketCount; i++)
        {
            bitCount += ECSModbusTCPSocketDataBitCount();
        }
        // BSC Modbus TCP Configuration
        bitCount += BSCModbusTCPConfigurationDataBitCount();
        // BSC Modbus TCP Socket Sequence
        bitCount += BSCModbusTCPSocketSequenceDataBitCount();
        // Redundant Peer
        bitCount += RedundantPeerDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // ECS Modbus TCP Configuration
        if ( result )
        {
            result = UnpackData( ECSModbusTCPConfiguration, unpacker );
        }
        // ECS Modbus TCP Socket
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ECSModbusTCPSocketCountWidth);
            ECSModbusTCPSocketCount = result ? HamJet::Types::UnpackFrom<uint8_t, ECSModbusTCPSocketCountWidth>( unpacker ) : 0;
            if ( ECSModbusTCPSocketCount > MaximumECSModbusTCPSocketCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ECSModbusTCPSocketCount && result; i++)
                {
                    result = UnpackData( ECSModbusTCPSocket[i], unpacker );
                }
            }
        }
        // BSC Modbus TCP Configuration
        if ( result )
        {
            result = UnpackData( BSCModbusTCPConfiguration, unpacker );
        }
        // BSC Modbus TCP Socket Sequence
        if ( result )
        {
            result = UnpackData( BSCModbusTCPSocketSequence, unpacker );
        }
        // Redundant Peer
        if ( result )
        {
            result = UnpackData( RedundantPeer, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ElectricalControlSystemSection::IsValid()
    {
        bool isValid = true;
        // ECS Modbus TCP Configuration
        if ( isValid )
        {
            isValid = ECSModbusTCPConfiguration.IsValid();
        }
        // ECS Modbus TCP Socket
        if ( ( ECSModbusTCPSocketCount > MaximumECSModbusTCPSocketCount ) && isValid)
        {
            // Data specifies more than the maximum count of ECS Modbus TCP Socket
            isValid = false;
            pInvalidContentDescription = "Invalid: ElectricalControlSystem:ECSModbusTCPSocketCount";
        }
        else
        {
            for( uint32_t i=0; ( i < ECSModbusTCPSocketCount ) && isValid; i++ )
            {
                isValid = ECSModbusTCPSocket[i].IsValid();
            }
        }
        // BSC Modbus TCP Configuration
        if ( isValid )
        {
            isValid = BSCModbusTCPConfiguration.IsValid();
        }
        // BSC Modbus TCP Socket Sequence
        if ( isValid )
        {
            isValid = BSCModbusTCPSocketSequence.IsValid();
        }
        // Redundant Peer
        if ( isValid )
        {
            isValid = RedundantPeer.IsValid();
        }
        return isValid;
    }
    /// End of Electrical Control System Section


    /// J1939 Interface Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::GatewayDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PreferredAddress
        HamJet::Types::Width<HamJet::Types::XCTypes::Address>() +
        // CAN1Termination
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>() +
        // CAN2Termination
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackData( GatewayData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GatewayDataBitCount() )
        {
            return false;
        }
        data.PreferredAddress = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
        data.CAN1Termination = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        data.CAN2Termination = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackData( const GatewayData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::GatewayData::IsValid()
    {
        bool isValid = true;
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CAN2Termination );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: J1939Interface:Gateway.CAN2Termination";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Gateway
        bitCount += GatewayDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Gateway
        if ( result )
        {
            result = UnpackData( Gateway, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection::IsValid()
    {
        bool isValid = true;
        // Gateway
        if ( isValid )
        {
            isValid = Gateway.IsValid();
        }
        return isValid;
    }
    /// End of J1939 Interface Section


    /// Series Hybrid Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // HybridModeGensetStartDelayOnEntry
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalHighShortFine>() +
        // HybridModeGensetStartDelayOnPowerChange
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalHighShortFine>() +
        // HybridModeGensetStopDelayOnPowerChange
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalHighShortFine>() +
        // HybridModeGensetHysteresis
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
        // GensetMinimumPower
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
        // GensetStartPower
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
        // GensetWarmUpPower
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
        // GensetWarmUpTimeLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::UnpackData( GensetControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GensetControlDataBitCount() )
        {
            return false;
        }
        data.HybridModeGensetStartDelayOnEntry = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalHighShortFine>( unpacker );
        data.HybridModeGensetStartDelayOnPowerChange = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalHighShortFine>( unpacker );
        data.HybridModeGensetStopDelayOnPowerChange = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalHighShortFine>( unpacker );
        data.HybridModeGensetHysteresis = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        data.GensetMinimumPower = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        data.GensetStartPower = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        data.GensetWarmUpPower = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        data.GensetWarmUpTimeLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::PackData( const GensetControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridModeGensetStartDelayOnEntry );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.HybridModeGensetStartDelayOnEntry";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridModeGensetStartDelayOnPowerChange );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.HybridModeGensetStartDelayOnPowerChange";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridModeGensetStopDelayOnPowerChange );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.HybridModeGensetStopDelayOnPowerChange";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HybridModeGensetHysteresis );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.HybridModeGensetHysteresis";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetMinimumPower );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.GensetMinimumPower";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetStartPower );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.GensetStartPower";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetWarmUpPower );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.GensetWarmUpPower";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetWarmUpTimeLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SeriesHybrid:GensetControl.GensetWarmUpTimeLimit";
            }
        }
        return isValid;
    }
    /// Genset Contribution Strategy 0 Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::PowerCurvePointDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Pair
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::UnpackData( PowerCurvePointData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PowerCurvePointDataBitCount() )
        {
            return false;
        }
        data.Pair = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::PackData( const PowerCurvePointData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::PowerCurvePointData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Pair );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GensetContributionStrategy0:PowerCurvePoint.Pair";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Power Curve Point
        bitCount += PowerCurvePointCountWidth;
        for (uint32_t i=0; i < PowerCurvePointCount; i++)
        {
            bitCount += PowerCurvePointDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Power Curve Point
        if ( result )
        {
            result = (unpacker.RemainingBits() >= PowerCurvePointCountWidth);
            PowerCurvePointCount = result ? HamJet::Types::UnpackFrom<uint8_t, PowerCurvePointCountWidth>( unpacker ) : 0;
            if ( PowerCurvePointCount > MaximumPowerCurvePointCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < PowerCurvePointCount && result; i++)
                {
                    result = UnpackData( PowerCurvePoint[i], unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::IsValid()
    {
        bool isValid = true;
        // Power Curve Point
        if ( ( PowerCurvePointCount > MaximumPowerCurvePointCount ) && isValid)
        {
            // Data specifies more than the maximum count of Power Curve Point
            isValid = false;
            pInvalidContentDescription = "Invalid: GensetContributionStrategy0:PowerCurvePointCount";
        }
        else
        {
            for( uint32_t i=0; ( i < PowerCurvePointCount ) && isValid; i++ )
            {
                isValid = PowerCurvePoint[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Genset Contribution Strategy 0 Section


    /// Genset Contribution Strategy 1 Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::PowerCurvePointDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Pair
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::UnpackData( PowerCurvePointData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PowerCurvePointDataBitCount() )
        {
            return false;
        }
        data.Pair = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::PackData( const PowerCurvePointData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::PowerCurvePointData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Pair );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GensetContributionStrategy1:PowerCurvePoint.Pair";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Power Curve Point
        bitCount += PowerCurvePointCountWidth;
        for (uint32_t i=0; i < PowerCurvePointCount; i++)
        {
            bitCount += PowerCurvePointDataBitCount();
        }
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Power Curve Point
        if ( result )
        {
            result = (unpacker.RemainingBits() >= PowerCurvePointCountWidth);
            PowerCurvePointCount = result ? HamJet::Types::UnpackFrom<uint8_t, PowerCurvePointCountWidth>( unpacker ) : 0;
            if ( PowerCurvePointCount > MaximumPowerCurvePointCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < PowerCurvePointCount && result; i++)
                {
                    result = UnpackData( PowerCurvePoint[i], unpacker );
                }
            }
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::IsValid()
    {
        bool isValid = true;
        // Power Curve Point
        if ( ( PowerCurvePointCount > MaximumPowerCurvePointCount ) && isValid)
        {
            // Data specifies more than the maximum count of Power Curve Point
            isValid = false;
            pInvalidContentDescription = "Invalid: GensetContributionStrategy1:PowerCurvePointCount";
        }
        else
        {
            for( uint32_t i=0; ( i < PowerCurvePointCount ) && isValid; i++ )
            {
                isValid = PowerCurvePoint[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Genset Contribution Strategy 1 Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Genset Control
        bitCount += GensetControlDataBitCount();
        // Genset Contribution Strategy 0
        bitCount += GensetContributionStrategy0.SectionBitCount();
        // Genset Contribution Strategy 1
        bitCount += GensetContributionStrategy1.SectionBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Genset Control
        if ( result )
        {
            result = UnpackData( GensetControl, unpacker );
        }
        // Genset Contribution Strategy 0
        if ( result )
        {
            result = GensetContributionStrategy0.UnpackSection( unpacker );
        }
        // Genset Contribution Strategy 1
        if ( result )
        {
            result = GensetContributionStrategy1.UnpackSection( unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::IsValid()
    {
        bool isValid = true;
        // Genset Control
        if ( isValid )
        {
            isValid = GensetControl.IsValid();
        }
        // Genset Contribution Strategy 0
        if ( isValid )
        {
            isValid = GensetContributionStrategy0.IsValid();
        }
        // Genset Contribution Strategy 1
        if ( isValid )
        {
            isValid = GensetContributionStrategy1.IsValid();
        }
        return isValid;
    }
    /// End of Series Hybrid Section


    /// External Interface Section


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::RangeFeedbackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // TimeConstant
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalShorter>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::UnpackData( RangeFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RangeFeedbackDataBitCount() )
        {
            return false;
        }
        data.TimeConstant = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalShorter>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::PackData( const RangeFeedbackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::RangeFeedbackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( TimeConstant );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExternalInterface:RangeFeedback.TimeConstant";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Range Feedback
        bitCount += RangeFeedbackDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Range Feedback
        if ( result )
        {
            result = UnpackData( RangeFeedback, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::ExternalInterfaceSection::IsValid()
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


    uint32_t ESIUControlInterfaceNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Internet Protocol
        bitCount += InternetProtocolDataBitCount();
        // Battery
        bitCount += BatteryDataBitCount();
        // DC-Link
        bitCount += DCLinkDataBitCount();
        // Electric Machine
        bitCount += ElectricMachineDataBitCount();
        // Electrical System
        bitCount += ElectricalSystemDataBitCount();
        // Gearbox Ratios
        bitCount += GearboxRatiosCountWidth;
        for (uint32_t i=0; i < GearboxRatiosCount; i++)
        {
            bitCount += GearboxRatiosDataBitCount();
        }
        // Shore Charging Interface
        bitCount += ShoreChargingInterfaceDataBitCount();
        // Battery Charge Levels
        bitCount += BatteryChargeLevelsDataBitCount();
        // Energy Storage System Monitoring
        bitCount += EnergyStorageSystemMonitoringDataBitCount();
        // Electrical Control System
        bitCount += ElectricalControlSystem.SectionBitCount();
        // J1939 Interface
        bitCount += J1939Interface.SectionBitCount();
        // Series Hybrid
        bitCount += SeriesHybrid.SectionBitCount();
        // External Interface
        bitCount += ExternalInterface.SectionBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Internet Protocol
        if ( result )
        {
            result = UnpackData( InternetProtocol, unpacker );
        }
        // Battery
        if ( result )
        {
            result = UnpackData( Battery, unpacker );
        }
        // DC-Link
        if ( result )
        {
            result = UnpackData( DCLink, unpacker );
        }
        // Electric Machine
        if ( result )
        {
            result = UnpackData( ElectricMachine, unpacker );
        }
        // Electrical System
        if ( result )
        {
            result = UnpackData( ElectricalSystem, unpacker );
        }
        // Gearbox Ratios
        if ( result )
        {
            result = (unpacker.RemainingBits() >= GearboxRatiosCountWidth);
            GearboxRatiosCount = result ? HamJet::Types::UnpackFrom<uint8_t, GearboxRatiosCountWidth>( unpacker ) : 0;
            if ( GearboxRatiosCount > MaximumGearboxRatiosCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < GearboxRatiosCount && result; i++)
                {
                    result = UnpackData( GearboxRatios[i], unpacker );
                }
            }
        }
        // Shore Charging Interface
        if ( result )
        {
            result = UnpackData( ShoreChargingInterface, unpacker );
        }
        // Battery Charge Levels
        if ( result )
        {
            result = UnpackData( BatteryChargeLevels, unpacker );
        }
        // Energy Storage System Monitoring
        if ( result )
        {
            result = UnpackData( EnergyStorageSystemMonitoring, unpacker );
        }
        // Electrical Control System
        if ( result )
        {
            result = ElectricalControlSystem.UnpackSection( unpacker );
        }
        // J1939 Interface
        if ( result )
        {
            result = J1939Interface.UnpackSection( unpacker );
        }
        // Series Hybrid
        if ( result )
        {
            result = SeriesHybrid.UnpackSection( unpacker );
        }
        // External Interface
        if ( result )
        {
            result = ExternalInterface.UnpackSection( unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Internet Protocol
        if ( isValid )
        {
            isValid = InternetProtocol.IsValid();
        }
        // Battery
        if ( isValid )
        {
            isValid = Battery.IsValid();
        }
        // DC-Link
        if ( isValid )
        {
            isValid = DCLink.IsValid();
        }
        // Electric Machine
        if ( isValid )
        {
            isValid = ElectricMachine.IsValid();
        }
        // Electrical System
        if ( isValid )
        {
            isValid = ElectricalSystem.IsValid();
        }
        // Gearbox Ratios
        if ( ( GearboxRatiosCount > MaximumGearboxRatiosCount ) && isValid)
        {
            // Data specifies more than the maximum count of Gearbox Ratios
            isValid = false;
            pInvalidContentDescription = "Invalid: Parameters:GearboxRatiosCount";
        }
        else
        {
            for( uint32_t i=0; ( i < GearboxRatiosCount ) && isValid; i++ )
            {
                isValid = GearboxRatios[i].IsValid();
            }
        }
        // Shore Charging Interface
        if ( isValid )
        {
            isValid = ShoreChargingInterface.IsValid();
        }
        // Battery Charge Levels
        if ( isValid )
        {
            isValid = BatteryChargeLevels.IsValid();
        }
        // Energy Storage System Monitoring
        if ( isValid )
        {
            isValid = EnergyStorageSystemMonitoring.IsValid();
        }
        // Electrical Control System
        if ( isValid )
        {
            isValid = ElectricalControlSystem.IsValid();
        }
        // J1939 Interface
        if ( isValid )
        {
            isValid = J1939Interface.IsValid();
        }
        // Series Hybrid
        if ( isValid )
        {
            isValid = SeriesHybrid.IsValid();
        }
        // External Interface
        if ( isValid )
        {
            isValid = ExternalInterface.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t ESIUControlInterfaceNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // XCIInstance
        HamJet::Types::Width<HamJet::Types::HJTypes::Instance>() +
        // ElectricalSystemInterfaceIdentifier
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>() +
        // Group
        HamJet::Types::Width<HamJet::Types::AVX3Types::Group>();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.XCIInstance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Instance>( unpacker );
        data.ElectricalSystemInterfaceIdentifier = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>( unpacker );
        data.Group = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::Group>( unpacker );
        return true;
    }
    void ESIUControlInterfaceNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ContextSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( XCIInstance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.XCIInstance";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricalSystemInterfaceIdentifier );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.ElectricalSystemInterfaceIdentifier";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Group );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.Group";
            }
        }
        return isValid;
    }
    uint32_t ESIUControlInterfaceNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool ESIUControlInterfaceNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void ESIUControlInterfaceNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ESIUControlInterfaceNodeRecord::ContextSection::IsValid()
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


