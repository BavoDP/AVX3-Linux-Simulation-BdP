/// Node Record for a LCULocalControl Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/LCULocalControlNodeRecord.cpp Definitions/LCULocalControlNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/LCULocalControlNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* LCULocalControlNodeRecord::pInvalidContentDescription;
    uint32_t LCULocalControlNodeRecord::EncodedSize() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += Vessel.SectionBitCount();
        // Binding
        bitCount += Binding.SectionBitCount();
        // Configuration
        bitCount += Configuration.SectionBitCount();
        // Context
        bitCount += Context.SectionBitCount();
        // Parameters
        bitCount += Parameters.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool LCULocalControlNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        // Context
        if ( result )
        {
            result = Context.UnpackSection( unpacker );
        }
        // Parameters
        if ( result )
        {
            result = Parameters.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t LCULocalControlNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool LCULocalControlNodeRecord::IsValid()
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
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        // Parameters
        if ( isValid )
        {
            isValid = Parameters.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t LCULocalControlNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t LCULocalControlNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void LCULocalControlNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::VesselSection::IsValid()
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


    uint32_t LCULocalControlNodeRecord::BindingSection::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // GearboxIsFitted
        1 +
        // ShaftEngagementControlIsFitted
        1 +
        // GearboxBackflushIsFitted
        1 +
        // ElectricBackflushIsFitted
        1 +
        // FFSIsFitted
        1;
        return bitCount;
    }
    bool LCULocalControlNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.GearboxIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GearboxBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ElectricBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.FFSIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
            isValid = HamJet::Types::IsValid( GearboxBackflushIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.GearboxBackflushIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricBackflushIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.ElectricBackflushIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FFSIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.FFSIsFitted";
            }
        }
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::BindingSection::JetControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SteeringBearingUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // ReverseHydraulicUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::BindingSection::UnpackData( JetControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetControllerDataBitCount() )
        {
            return false;
        }
        data.SteeringBearingUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.ReverseHydraulicUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::BindingSection::PackData( const JetControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::BindingSection::JetControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringBearingUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:JetController.SteeringBearingUnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseHydraulicUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:JetController.ReverseHydraulicUnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::BindingSection::ElectricMachineInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::BindingSection::UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricMachineInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::BindingSection::PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::BindingSection::ElectricMachineInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:ElectricMachineInterface.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion-Line
        bitCount += PropulsionLineDataBitCount();
        // Jet Controller
        bitCount += _OptionMetadataBitCount;
        if ( JetControllerIsFitted )
        {
            bitCount += JetControllerDataBitCount();
        }
        // Electric Machine Interface
        bitCount += _OptionMetadataBitCount;
        if ( ElectricMachineInterfaceIsFitted )
        {
            bitCount += ElectricMachineInterfaceDataBitCount();
        }
        return bitCount;
    }
    bool LCULocalControlNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion-Line
        if ( result )
        {
            result = UnpackData( PropulsionLine, unpacker );
        }
        // Jet Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            JetControllerIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( JetControllerIsFitted )
            {
                result = UnpackData( JetController, unpacker );
            }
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
    void LCULocalControlNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Propulsion-Line
        if ( isValid )
        {
            isValid = PropulsionLine.IsValid();
        }
        // Jet Controller
        if ( JetControllerIsFitted && isValid )
        {
            isValid = JetController.IsValid();
        }
        // Electric Machine Interface
        if ( ElectricMachineInterfaceIsFitted && isValid )
        {
            isValid = ElectricMachineInterface.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t LCULocalControlNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PropulsionType
        HamJet::Types::Width<HamJet::Types::HJTypes::VesselPropulsionType>() +
        // ShaftBrakeConfiguration
        HamJet::Types::Width<HamJet::Types::HJTypes::ShaftBrakeConfiguration>() +
        // JetRole
        HamJet::Types::Width<HamJet::Types::HJTypes::JetRole>();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        data.ShaftBrakeConfiguration = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ShaftBrakeConfiguration>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PropulsionType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.PropulsionType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftBrakeConfiguration );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ShaftBrakeConfiguration";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetRole );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.JetRole";
            }
        }
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void LCULocalControlNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        // Local
        if ( isValid )
        {
            isValid = Local.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Context Section


    uint32_t LCULocalControlNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ContextSection::LocalData::IsValid()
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
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void LCULocalControlNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ContextSection::IsValid()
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


    /// Parameters Section


    uint32_t LCULocalControlNodeRecord::ParametersSection::GearboxControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GearChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ParametersSection::UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxControlDataBitCount() )
        {
            return false;
        }
        data.GearChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::ParametersSection::PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ParametersSection::GearboxControlData::IsValid()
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
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::ParametersSection::SounderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Disabled
        1;
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ParametersSection::UnpackData( SounderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SounderDataBitCount() )
        {
            return false;
        }
        data.Disabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void LCULocalControlNodeRecord::ParametersSection::PackData( const SounderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ParametersSection::SounderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Disabled );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Sounder.Disabled";
            }
        }
        return isValid;
    }
    uint32_t LCULocalControlNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Gearbox Control
        bitCount += GearboxControlDataBitCount();
        // Sounder
        bitCount += SounderDataBitCount();
        return bitCount;
    }
    bool LCULocalControlNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Gearbox Control
        if ( result )
        {
            result = UnpackData( GearboxControl, unpacker );
        }
        // Sounder
        if ( result )
        {
            result = UnpackData( Sounder, unpacker );
        }
        return result;
    }
    void LCULocalControlNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool LCULocalControlNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Gearbox Control
        if ( isValid )
        {
            isValid = GearboxControl.IsValid();
        }
        // Sounder
        if ( isValid )
        {
            isValid = Sounder.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


}
// namespace AVX3


