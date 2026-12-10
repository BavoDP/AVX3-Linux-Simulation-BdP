/// Node Record for a SDUDisplay Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/SDUDisplayNodeRecord.cpp Definitions/SDUDisplayNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/SDUDisplayNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* SDUDisplayNodeRecord::pInvalidContentDescription;
    uint32_t SDUDisplayNodeRecord::EncodedSize() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += Vessel.SectionBitCount();
        // Binding
        bitCount += Binding.SectionBitCount();
        // Parameters
        bitCount += Parameters.SectionBitCount();
        // Configuration
        bitCount += Configuration.SectionBitCount();
        // Context
        bitCount += Context.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool SDUDisplayNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        return result;
    }
    int32_t SDUDisplayNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool SDUDisplayNodeRecord::IsValid()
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
        return isValid;
    }
    /// Vessel Section


    uint32_t SDUDisplayNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::VesselSection::IsValid()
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


    uint32_t SDUDisplayNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // AggregatedEnergyStorageSystemIsFitted
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.AggregatedEnergyStorageSystemIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::AdvancedControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::AdvancedControllerData::IsValid()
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
    /// Propulsion Line Section


    uint32_t SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerDataBitCount() const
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
        // ShaftEngagementSoftkey
        HamJet::Types::Width<HamJet::Types::AVX3Types::SoftkeyInstance>() +
        // FFSIsFitted
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::UnpackData( PropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShaftEngagementSoftkey = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::SoftkeyInstance>( unpacker );
        data.FFSIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PackData( const PropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerData::IsValid()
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
            isValid = HamJet::Types::IsValid( ShaftEngagementControlIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.ShaftEngagementControlIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftEngagementSoftkey );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.ShaftEngagementSoftkey";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FFSIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionController.FFSIsFitted";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::JetControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SteeringBearingUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // ReverseHydraulicUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::UnpackData( JetControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetControllerDataBitCount() )
        {
            return false;
        }
        data.SteeringBearingUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.ReverseHydraulicUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PackData( const JetControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::JetControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringBearingUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:JetController.SteeringBearingUnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseHydraulicUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:JetController.ReverseHydraulicUnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::ElectricMachineInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricMachineInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::ElectricMachineInterfaceData::IsValid()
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
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::SensorsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // HydraulicOilTemperatureSensorIsFitted
        1 +
        // HydraulicOilPressureSensorIsFitted
        1 +
        // HydraulicOilLevelSensorIsFitted
        1 +
        // BearingOilTemperatureSensorIsFitted
        1 +
        // BearingOilPressureSensorIsFitted
        1 +
        // BearingOilLevelSensorIsFitted
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::UnpackData( SensorsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SensorsDataBitCount() )
        {
            return false;
        }
        data.HydraulicOilTemperatureSensorIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HydraulicOilPressureSensorIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HydraulicOilLevelSensorIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.BearingOilTemperatureSensorIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.BearingOilPressureSensorIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.BearingOilLevelSensorIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PackData( const SensorsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::SensorsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HydraulicOilTemperatureSensorIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Sensors.HydraulicOilTemperatureSensorIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HydraulicOilPressureSensorIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Sensors.HydraulicOilPressureSensorIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HydraulicOilLevelSensorIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Sensors.HydraulicOilLevelSensorIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BearingOilTemperatureSensorIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Sensors.BearingOilTemperatureSensorIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BearingOilPressureSensorIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Sensors.BearingOilPressureSensorIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BearingOilLevelSensorIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Sensors.BearingOilLevelSensorIsFitted";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Controller
        bitCount += PropulsionControllerDataBitCount();
        // Jet Controller
        bitCount += JetControllerDataBitCount();
        // Electric Machine Interface
        bitCount += _OptionMetadataBitCount;
        if ( ElectricMachineInterfaceIsFitted )
        {
            bitCount += ElectricMachineInterfaceDataBitCount();
        }
        // Sensors
        bitCount += SensorsDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Controller
        if ( result )
        {
            result = UnpackData( PropulsionController, unpacker );
        }
        // Jet Controller
        if ( result )
        {
            result = UnpackData( JetController, unpacker );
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
        // Sensors
        if ( result )
        {
            result = UnpackData( Sensors, unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::PropulsionLineSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Controller
        if ( isValid )
        {
            isValid = PropulsionController.IsValid();
        }
        // Jet Controller
        if ( isValid )
        {
            isValid = JetController.IsValid();
        }
        // Electric Machine Interface
        if ( ElectricMachineInterfaceIsFitted && isValid )
        {
            isValid = ElectricMachineInterface.IsValid();
        }
        // Sensors
        if ( isValid )
        {
            isValid = Sensors.IsValid();
        }
        return isValid;
    }
    /// End of Propulsion Line Section


    /// Area Section


    uint32_t SDUDisplayNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void SDUDisplayNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Control Station Section


    uint32_t SDUDisplayNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ControlStationSection::ConfigurationData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ControlStationSection::IsValid()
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


    /// Engineering Station Section


    uint32_t SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Role
        HamJet::Types::Width<HamJet::Types::HJTypes::EngineeringStationRole>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::EngineeringStationRole>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::ConfigurationData::IsValid()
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
    /// Engineer Support Interface Section


    uint32_t SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineerSupportInterface:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::EngineerSupportInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of Engineer Support Interface Section


    uint32_t SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Engineer Support Interface
        bitCount += EngineerSupportInterface.SectionBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::UnpackSection( Unpacker& unpacker )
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
        // Engineer Support Interface
        if ( result )
        {
            result = EngineerSupportInterface.UnpackSection( unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::EngineeringStationSection::IsValid()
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
        // Engineer Support Interface
        if ( isValid )
        {
            isValid = EngineerSupportInterface.IsValid();
        }
        return isValid;
    }
    /// End of Engineering Station Section


    /// Operating Position Section


    uint32_t SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IsAftFacing
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IsAftFacing = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::ConfigurationData::IsValid()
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
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatingPositionSection::IsValid()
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
    /// End of Operating Position Section


    /// Standard Control Set Section


    uint32_t SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::ContextDataBitCount() const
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
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::HelmDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HelmDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::HelmData::IsValid()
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


    uint32_t SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surface
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlSurface>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::InputTarget>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InputDataBitCount() )
        {
            return false;
        }
        data.Surface = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlSurface>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputTarget>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::SectionBitCount() const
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
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::IsValid()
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


    uint32_t SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::SectionBitCount() const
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
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::StandardControlSetSection::IsValid()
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


    uint32_t SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextDataBitCount() const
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
    bool SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ThreeAxisControlSetSection::IsValid()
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


    /// Operator Support Interface Section


    uint32_t SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::ContextData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatorSupportInterface:Context.AreaIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatorSupportInterface:Context.ControlStationIndex";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: OperatorSupportInterface:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::OperatorSupportInterfaceSection::IsValid()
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
    /// End of Operator Support Interface Section


    /// External Control Station Section


    uint32_t SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::ProviderData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::SectionBitCount() const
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
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ExternalControlStationSection::IsValid()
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


    /// Associated Alarm Ack Or Silence HMI Section


    uint32_t SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::ProviderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AssociatedAlarmAckOrSilenceHMI:Provider.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Provider
        if ( result )
        {
            result = UnpackData( Provider, unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMISection::IsValid()
    {
        bool isValid = true;
        // Provider
        if ( isValid )
        {
            isValid = Provider.IsValid();
        }
        return isValid;
    }
    /// End of Associated Alarm Ack Or Silence HMI Section


    /// Electrical System Interface Section


    uint32_t SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Identifier
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Identifier = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ContextData::IsValid()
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


    uint32_t SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextData::IsValid()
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
    uint32_t SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EnergyStorageSystemIsFitted
        1 +
        // ShoreChargingIsFitted
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.EnergyStorageSystemIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShoreChargingIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnergyStorageSystemIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystem:Configuration.EnergyStorageSystemIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShoreChargingIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ElectricalSystem:Configuration.ShoreChargingIsFitted";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::IsValid()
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
    /// End of Electrical System Section


    uint32_t SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::SectionBitCount() const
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
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackSection( Unpacker& unpacker )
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
    void SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::ElectricalSystemInterfaceSection::IsValid()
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


    uint32_t SDUDisplayNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Remote Controller
        bitCount += RemoteControllerCountWidth;
        for (uint32_t i=0; i < RemoteControllerCount; i++)
        {
            bitCount += RemoteControllerDataBitCount();
        }
        // Advanced Controller
        bitCount += AdvancedControllerCountWidth;
        for (uint32_t i=0; i < AdvancedControllerCount; i++)
        {
            bitCount += AdvancedControllerDataBitCount();
        }
        // Propulsion Line
        bitCount += PropulsionLineCountWidth;
        for (uint32_t i=0; i < PropulsionLineCount; i++)
        {
            bitCount += PropulsionLine[i].SectionBitCount();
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
        // Engineering Station
        bitCount += EngineeringStationCountWidth;
        for (uint32_t i=0; i < EngineeringStationCount; i++)
        {
            bitCount += EngineeringStation[i].SectionBitCount();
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
        // Operator Support Interface
        bitCount += OperatorSupportInterfaceCountWidth;
        for (uint32_t i=0; i < OperatorSupportInterfaceCount; i++)
        {
            bitCount += OperatorSupportInterface[i].SectionBitCount();
        }
        // External Control Station
        bitCount += ExternalControlStationCountWidth;
        for (uint32_t i=0; i < ExternalControlStationCount; i++)
        {
            bitCount += ExternalControlStation[i].SectionBitCount();
        }
        // Associated Alarm Ack Or Silence HMI
        bitCount += _OptionMetadataBitCount;
        if ( AssociatedAlarmAckOrSilenceHMIIsFitted )
        {
            bitCount += AssociatedAlarmAckOrSilenceHMI.SectionBitCount();
        }
        // Electrical System Interface
        bitCount += ElectricalSystemInterfaceCountWidth;
        for (uint32_t i=0; i < ElectricalSystemInterfaceCount; i++)
        {
            bitCount += ElectricalSystemInterface[i].SectionBitCount();
        }
        return bitCount;
    }
    bool SDUDisplayNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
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
        // Operator Support Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= OperatorSupportInterfaceCountWidth);
            OperatorSupportInterfaceCount = result ? HamJet::Types::UnpackFrom<uint8_t, OperatorSupportInterfaceCountWidth>( unpacker ) : 0;
            if ( OperatorSupportInterfaceCount > MaximumOperatorSupportInterfaceCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < OperatorSupportInterfaceCount && result; i++)
                {
                    result = OperatorSupportInterface[i].UnpackSection( unpacker );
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
        // Associated Alarm Ack Or Silence HMI
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            AssociatedAlarmAckOrSilenceHMIIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( AssociatedAlarmAckOrSilenceHMIIsFitted )
            {
                result = AssociatedAlarmAckOrSilenceHMI.UnpackSection( unpacker );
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
    void SDUDisplayNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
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
        // Operator Support Interface
        if ( ( OperatorSupportInterfaceCount > MaximumOperatorSupportInterfaceCount ) && isValid )
        {
            // Data specifies more than the maximum count of Operator Support Interface
            isValid = false;
            pInvalidContentDescription = "Invalid: OperatorSupportInterfaceCount";
        }
        else
        {
            for (uint32_t i=0; ( i < OperatorSupportInterfaceCount ) && isValid; i++)
            {
                isValid = OperatorSupportInterface[i].IsValid();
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
        // Associated Alarm Ack Or Silence HMI
        if ( AssociatedAlarmAckOrSilenceHMIIsFitted && isValid )
        {
            isValid = AssociatedAlarmAckOrSilenceHMI.IsValid();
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


    /// Parameters Section


    uint32_t SDUDisplayNodeRecord::ParametersSection::HMIDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Language
        HamJet::Types::Width<HamJet::Types::HJTypes::LanguageCode>() +
        // AdjustmentsMenuIsEnabled
        1 +
        // RPMDisplayIsEnabled
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ParametersSection::UnpackData( HMIData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HMIDataBitCount() )
        {
            return false;
        }
        data.Language = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LanguageCode>( unpacker );
        data.AdjustmentsMenuIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.RPMDisplayIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ParametersSection::PackData( const HMIData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ParametersSection::HMIData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Language );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HMI.Language";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AdjustmentsMenuIsEnabled );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HMI.AdjustmentsMenuIsEnabled";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RPMDisplayIsEnabled );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:HMI.RPMDisplayIsEnabled";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ParametersSection::OperatingPositionDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ReverseAndThrottleAreSwapped
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ParametersSection::UnpackData( OperatingPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < OperatingPositionDataBitCount() )
        {
            return false;
        }
        data.ReverseAndThrottleAreSwapped = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ParametersSection::PackData( const OperatingPositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ParametersSection::OperatingPositionData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseAndThrottleAreSwapped );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:OperatingPosition.ReverseAndThrottleAreSwapped";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ParametersSection::SecurityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SupportPIN
        HamJet::Types::Width<HamJet::Types::HJTypes::FourDigitPIN>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ParametersSection::UnpackData( SecurityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SecurityDataBitCount() )
        {
            return false;
        }
        data.SupportPIN = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FourDigitPIN>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ParametersSection::PackData( const SecurityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ParametersSection::SecurityData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SupportPIN );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Security.SupportPIN";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ParametersSection::GearboxRatiosDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DriveRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>() +
        // BackflushRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>() +
        // DriveHighRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ParametersSection::UnpackData( GearboxRatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxRatiosDataBitCount() )
        {
            return false;
        }
        data.DriveRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.BackflushRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.DriveHighRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ParametersSection::PackData( const GearboxRatiosData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ParametersSection::GearboxRatiosData::IsValid()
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveHighRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GearboxRatios.DriveHighRatio";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // HMI
        bitCount += HMIDataBitCount();
        // Operating Position
        bitCount += _OptionMetadataBitCount;
        if ( OperatingPositionIsFitted )
        {
            bitCount += OperatingPositionDataBitCount();
        }
        // Security
        bitCount += SecurityDataBitCount();
        // Gearbox Ratios
        bitCount += GearboxRatiosCountWidth;
        for (uint32_t i=0; i < GearboxRatiosCount; i++)
        {
            bitCount += GearboxRatiosDataBitCount();
        }
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // HMI
        if ( result )
        {
            result = UnpackData( HMI, unpacker );
        }
        // Operating Position
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            OperatingPositionIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( OperatingPositionIsFitted )
            {
                result = UnpackData( OperatingPosition, unpacker );
            }
        }
        // Security
        if ( result )
        {
            result = UnpackData( Security, unpacker );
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
        return result;
    }
    void SDUDisplayNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // HMI
        if ( isValid )
        {
            isValid = HMI.IsValid();
        }
        // Operating Position
        if ( OperatingPositionIsFitted && isValid )
        {
            isValid = OperatingPosition.IsValid();
        }
        // Security
        if ( isValid )
        {
            isValid = Security.IsValid();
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
        return isValid;
    }
    /// End of Parameters Section


    /// Configuration Section


    uint32_t SDUDisplayNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselDisplayOrientationIsInverted
        1 +
        // ReverseIsInverted
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.VesselDisplayOrientationIsInverted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ReverseIsInverted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VesselDisplayOrientationIsInverted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.VesselDisplayOrientationIsInverted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseIsInverted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ReverseIsInverted";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ConfigurationSection::VesselDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IsLockable
        1 +
        // SDUBackupIsFitted
        1 +
        // PropulsionType
        HamJet::Types::Width<HamJet::Types::HJTypes::VesselPropulsionType>() +
        // HybridBoostModeIsFitted
        1 +
        // HybridGenerationModeIsFitted
        1 +
        // HybridAutomaticModeIsFitted
        1;
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselDataBitCount() )
        {
            return false;
        }
        data.IsLockable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.SDUBackupIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        data.HybridBoostModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridGenerationModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridAutomaticModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ConfigurationSection::PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::VesselData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsLockable );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.IsLockable";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SDUBackupIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Vessel.SDUBackupIsFitted";
            }
        }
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
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ConfigurationSection::ElectricalSystemDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // FaultClearingIsFitted
        1 +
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
    bool SDUDisplayNodeRecord::ConfigurationSection::UnpackData( ElectricalSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricalSystemDataBitCount() )
        {
            return false;
        }
        data.FaultClearingIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.SwitchboardStartIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GensetStartIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.StopIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GensetWarmUpIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ConfigurationSection::PackData( const ElectricalSystemData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::ElectricalSystemData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FaultClearingIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ElectricalSystem.FaultClearingIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SwitchboardStartIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ElectricalSystem.SwitchboardStartIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetStartIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ElectricalSystem.GensetStartIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StopIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ElectricalSystem.StopIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GensetWarmUpIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:ElectricalSystem.GensetWarmUpIsFitted";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        // Vessel
        bitCount += VesselDataBitCount();
        // Electrical System
        bitCount += ElectricalSystemDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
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
        // Electrical System
        if ( result )
        {
            result = UnpackData( ElectricalSystem, unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ConfigurationSection::IsValid()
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
        // Electrical System
        if ( isValid )
        {
            isValid = ElectricalSystem.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Context Section


    uint32_t SDUDisplayNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ContextSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AreaIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.AreaIndex";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ContextSection::LocalOperatingPositionDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>() +
        // OperatingPositionIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::OperatingPositionIndex>() +
        // Role
        HamJet::Types::Width<HamJet::Types::AVX3Types::OperatorHMIRole>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ContextSection::UnpackData( LocalOperatingPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalOperatingPositionDataBitCount() )
        {
            return false;
        }
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        data.OperatingPositionIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OperatingPositionIndex>( unpacker );
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::OperatorHMIRole>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ContextSection::PackData( const LocalOperatingPositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ContextSection::LocalOperatingPositionData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:LocalOperatingPosition.ControlStationIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OperatingPositionIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:LocalOperatingPosition.OperatingPositionIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Role );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:LocalOperatingPosition.Role";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ContextSection::LocalEngineeringStationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Role
        HamJet::Types::Width<HamJet::Types::HJTypes::EngineeringStationRole>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ContextSection::UnpackData( LocalEngineeringStationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalEngineeringStationDataBitCount() )
        {
            return false;
        }
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::EngineeringStationRole>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ContextSection::PackData( const LocalEngineeringStationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ContextSection::LocalEngineeringStationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Role );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:LocalEngineeringStation.Role";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ContextSection::TimeServerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SourceOrder
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeSourceOrder>();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ContextSection::UnpackData( TimeServerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < TimeServerDataBitCount() )
        {
            return false;
        }
        data.SourceOrder = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeSourceOrder>( unpacker );
        return true;
    }
    void SDUDisplayNodeRecord::ContextSection::PackData( const TimeServerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ContextSection::TimeServerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SourceOrder );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:TimeServer.SourceOrder";
            }
        }
        return isValid;
    }
    uint32_t SDUDisplayNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        // Local Operating Position
        bitCount += _OptionMetadataBitCount;
        if ( LocalOperatingPositionIsFitted )
        {
            bitCount += LocalOperatingPositionDataBitCount();
        }
        // Local Engineering Station
        bitCount += _OptionMetadataBitCount;
        if ( LocalEngineeringStationIsFitted )
        {
            bitCount += LocalEngineeringStationDataBitCount();
        }
        // Time Server
        bitCount += TimeServerDataBitCount();
        return bitCount;
    }
    bool SDUDisplayNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        // Local Operating Position
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            LocalOperatingPositionIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( LocalOperatingPositionIsFitted )
            {
                result = UnpackData( LocalOperatingPosition, unpacker );
            }
        }
        // Local Engineering Station
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            LocalEngineeringStationIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( LocalEngineeringStationIsFitted )
            {
                result = UnpackData( LocalEngineeringStation, unpacker );
            }
        }
        // Time Server
        if ( result )
        {
            result = UnpackData( TimeServer, unpacker );
        }
        return result;
    }
    void SDUDisplayNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUDisplayNodeRecord::ContextSection::IsValid()
    {
        bool isValid = true;
        // Local
        if ( isValid )
        {
            isValid = Local.IsValid();
        }
        // Local Operating Position
        if ( LocalOperatingPositionIsFitted && isValid )
        {
            isValid = LocalOperatingPosition.IsValid();
        }
        // Local Engineering Station
        if ( LocalEngineeringStationIsFitted && isValid )
        {
            isValid = LocalEngineeringStation.IsValid();
        }
        // Time Server
        if ( isValid )
        {
            isValid = TimeServer.IsValid();
        }
        return isValid;
    }
    /// End of Context Section


}
// namespace AVX3


