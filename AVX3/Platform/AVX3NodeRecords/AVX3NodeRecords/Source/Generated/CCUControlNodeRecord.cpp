/// Node Record for a CCUControl Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/CCUControlNodeRecord.cpp Definitions/CCUControlNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/CCUControlNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* CCUControlNodeRecord::pInvalidContentDescription;
    uint32_t CCUControlNodeRecord::EncodedSize() const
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
        // Expected Units
        bitCount += ExpectedUnits.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool CCUControlNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        // Expected Units
        if ( result )
        {
            result = ExpectedUnits.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t CCUControlNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool CCUControlNodeRecord::IsValid()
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
        // Expected Units
        if ( isValid )
        {
            isValid = ExpectedUnits.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t CCUControlNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool CCUControlNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t CCUControlNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::VesselSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::AdvancedControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::AdvancedControllerData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::AutopilotInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackData( AutopilotInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PackData( const AutopilotInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::AutopilotInterfaceData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::VesselIOExpanderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackData( VesselIOExpanderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselIOExpanderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PackData( const VesselIOExpanderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::VesselIOExpanderData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::VoyageDataRecorderInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackData( VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoyageDataRecorderInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PackData( const VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::VoyageDataRecorderInterfaceData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::PeerRemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackData( PeerRemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PeerRemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PackData( const PeerRemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::PeerRemoteControllerData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::PeerMeasurementsBackupStoreDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackData( PeerMeasurementsBackupStoreData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PeerMeasurementsBackupStoreDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PackData( const PeerMeasurementsBackupStoreData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::PeerMeasurementsBackupStoreData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PeerMeasurementsBackupStore.UnitDesignReference";
            }
        }
        return isValid;
    }
    /// Area Section


    uint32_t CCUControlNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void CCUControlNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Control Station Section


    uint32_t CCUControlNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IgnoreLock
        1 +
        // AutopilotIsAllowed
        1 +
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IgnoreLock = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AutopilotIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ControlStationSection::ConfigurationData::IsValid()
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
            isValid = HamJet::Types::IsValid( Name );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.Name";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ControlStationSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::ContextData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IsAftFacing
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IsAftFacing = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::ConfigurationData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::AssociatedOperatorHMIDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( AssociatedOperatorHMIData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AssociatedOperatorHMIDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const AssociatedOperatorHMIData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::AssociatedOperatorHMIData::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Role
        HamJet::Types::Width<HamJet::Types::AVX3Types::OperatorHMIRole>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::OperatorHMIRole>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::ProviderData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::GearboxInputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackData( GearboxInputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxInputDataBitCount() )
        {
            return false;
        }
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackData( const GearboxInputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::GearboxInputData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::OperatingPositionSection::SectionBitCount() const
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
        bitCount += OperatorHMI.SectionBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackSection( Unpacker& unpacker )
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
            result = OperatorHMI.UnpackSection( unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::BindingSection::OperatingPositionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::OperatingPositionSection::IsValid()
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
        if ( isValid )
        {
            isValid = OperatorHMI.IsValid();
        }
        return isValid;
    }
    /// End of Operating Position Section


    /// Standard Control Set Section


    uint32_t CCUControlNodeRecord::BindingSection::StandardControlSetSection::ContextDataBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::StandardControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::ContextData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::StandardControlSetSection::HelmDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HelmDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::StandardControlSetSection::PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::HelmData::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surface
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlSurface>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::InputTarget>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InputDataBitCount() )
        {
            return false;
        }
        data.Surface = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlSurface>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputTarget>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::StandardControlSetSection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::StandardControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::StandardControlSetSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextDataBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::IsValid()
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


    /// External Control Station Section


    uint32_t CCUControlNodeRecord::BindingSection::ExternalControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::ContextData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ExternalControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IgnoreLock
        1 +
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.IgnoreLock = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::ConfigurationData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ExternalControlStationSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::ProviderData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ExternalControlStationSection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::ExternalControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ExternalControlStationSection::IsValid()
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


    /// Propulsion Line Section


    uint32_t CCUControlNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerDataBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::PropulsionLineSection::UnpackData( PropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::PropulsionLineSection::PackData( const PropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::PropulsionLineSection::ElectricMachineInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // InverterCount
        HamJet::Types::Width<HamJet::Types::HJTypes::CountShorter>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::PropulsionLineSection::UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricMachineInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.InverterCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CountShorter>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::PropulsionLineSection::PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::PropulsionLineSection::ElectricMachineInterfaceData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::PropulsionLineSection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::PropulsionLineSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::PropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::PropulsionLineSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ProviderData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Identifier
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Identifier = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ContextData::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Scope
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.Scope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ContextData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ElectricalControlSystemCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.ElectricalControlSystemCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::ConfigurationData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::EnergyStorageSystemDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // StringGroupCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // StringCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackData( EnergyStorageSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EnergyStorageSystemDataBitCount() )
        {
            return false;
        }
        data.StringGroupCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.StringCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackData( const EnergyStorageSystemData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::EnergyStorageSystemData::IsValid()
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
    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::ElectricalSystemSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::SectionBitCount() const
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
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::UnpackSection( Unpacker& unpacker )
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
    void CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::ElectricalSystemInterfaceSection::IsValid()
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


    uint32_t CCUControlNodeRecord::BindingSection::SectionBitCount() const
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
        // Voyage Data Recorder Interface
        bitCount += _OptionMetadataBitCount;
        if ( VoyageDataRecorderInterfaceIsFitted )
        {
            bitCount += VoyageDataRecorderInterfaceDataBitCount();
        }
        // Peer Remote Controller
        bitCount += _OptionMetadataBitCount;
        if ( PeerRemoteControllerIsFitted )
        {
            bitCount += PeerRemoteControllerDataBitCount();
        }
        // Peer Measurements Backup Store
        bitCount += _OptionMetadataBitCount;
        if ( PeerMeasurementsBackupStoreIsFitted )
        {
            bitCount += PeerMeasurementsBackupStoreDataBitCount();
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
        // External Control Station
        bitCount += ExternalControlStationCountWidth;
        for (uint32_t i=0; i < ExternalControlStationCount; i++)
        {
            bitCount += ExternalControlStation[i].SectionBitCount();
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
        return bitCount;
    }
    bool CCUControlNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            PeerRemoteControllerIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( PeerRemoteControllerIsFitted )
            {
                result = UnpackData( PeerRemoteController, unpacker );
            }
        }
        // Peer Measurements Backup Store
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            PeerMeasurementsBackupStoreIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( PeerMeasurementsBackupStoreIsFitted )
            {
                result = UnpackData( PeerMeasurementsBackupStore, unpacker );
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
        return result;
    }
    void CCUControlNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::BindingSection::IsValid()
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
        // Voyage Data Recorder Interface
        if ( VoyageDataRecorderInterfaceIsFitted && isValid )
        {
            isValid = VoyageDataRecorderInterface.IsValid();
        }
        // Peer Remote Controller
        if ( PeerRemoteControllerIsFitted && isValid )
        {
            isValid = PeerRemoteController.IsValid();
        }
        // Peer Measurements Backup Store
        if ( PeerMeasurementsBackupStoreIsFitted && isValid )
        {
            isValid = PeerMeasurementsBackupStore.IsValid();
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
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t CCUControlNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ThrustVectorControlMethodIsEnabled
        1 +
        // IsLockable
        1 +
        // IsExemptFromRegistration
        1 +
        // EngineDisengageInputIsFitted
        1 +
        // HydraulicPowerDetectionMethod
        HamJet::Types::Width<HamJet::Types::HJTypes::HydraulicPowerDetectionMethod>() +
        // SDUBackupIsFitted
        1 +
        // AllowHybridModeTransitionsAtSpeed
        1 +
        // AllowShaftEngagementControlInGeneration
        1 +
        // AllowTransitionsBetweenGenerationAndElectric
        1 +
        // GenerationPowerControlIsFitted
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.ThrustVectorControlMethodIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.IsLockable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.IsExemptFromRegistration = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EngineDisengageInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HydraulicPowerDetectionMethod = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HydraulicPowerDetectionMethod>( unpacker );
        data.SDUBackupIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowHybridModeTransitionsAtSpeed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowShaftEngagementControlInGeneration = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowTransitionsBetweenGenerationAndElectric = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GenerationPowerControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ConfigurationSection::LocalData::IsValid()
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
            isValid = HamJet::Types::IsValid( EngineDisengageInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.EngineDisengageInputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HydraulicPowerDetectionMethod );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.HydraulicPowerDetectionMethod";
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AllowHybridModeTransitionsAtSpeed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.AllowHybridModeTransitionsAtSpeed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AllowShaftEngagementControlInGeneration );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.AllowShaftEngagementControlInGeneration";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AllowTransitionsBetweenGenerationAndElectric );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.AllowTransitionsBetweenGenerationAndElectric";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GenerationPowerControlIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.GenerationPowerControlIsFitted";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ConfigurationSection::VesselDataBitCount() const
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
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ConfigurationSection::UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
        return true;
    }
    void CCUControlNodeRecord::ConfigurationSection::PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ConfigurationSection::VesselData::IsValid()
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
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ConfigurationSection::GearboxInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SimulatedFeedbackEngageTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // SimulatedFeedbackDisengageTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // DriveSolenoidOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // DriveSolenoidActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // DriveSolenoidPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // NeutralSolenoidOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // NeutralSolenoidActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // NeutralSolenoidPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // BackflushSolenoidOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // BackflushSolenoidActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // BackflushSolenoidPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // Feedback1InputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // Feedback1ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // Feedback2InputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // Feedback2ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // ShiftInhibit1InputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // ShiftInhibit1ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ConfigurationSection::UnpackData( GearboxInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxInterfaceDataBitCount() )
        {
            return false;
        }
        data.SimulatedFeedbackEngageTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.SimulatedFeedbackDisengageTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.DriveSolenoidOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.DriveSolenoidActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.DriveSolenoidPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.NeutralSolenoidOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.NeutralSolenoidActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.NeutralSolenoidPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.BackflushSolenoidOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.BackflushSolenoidActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.BackflushSolenoidPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.Feedback1InputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.Feedback1ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.Feedback2InputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.Feedback2ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.ShiftInhibit1InputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.ShiftInhibit1ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ConfigurationSection::PackData( const GearboxInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ConfigurationSection::GearboxInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SimulatedFeedbackEngageTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.SimulatedFeedbackEngageTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SimulatedFeedbackDisengageTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.SimulatedFeedbackDisengageTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveSolenoidOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.DriveSolenoidOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveSolenoidActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.DriveSolenoidActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveSolenoidPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.DriveSolenoidPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralSolenoidOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.NeutralSolenoidOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralSolenoidActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.NeutralSolenoidActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralSolenoidPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.NeutralSolenoidPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushSolenoidOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.BackflushSolenoidOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushSolenoidActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.BackflushSolenoidActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushSolenoidPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.BackflushSolenoidPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Feedback1InputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.Feedback1InputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Feedback1ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.Feedback1ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Feedback2InputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.Feedback2InputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Feedback2ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.Feedback2ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShiftInhibit1InputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.ShiftInhibit1InputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShiftInhibit1ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.ShiftInhibit1ActiveState";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ConfigurationSection::EngineInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UseInternalThrottleSwitching
        1 +
        // PrimaryThrottleOutputType
        HamJet::Types::Width<HamJet::Types::HJTypes::ThrottleType>() +
        // SecondaryThrottleOutputIsFitted
        1 +
        // SecondaryThrottleOutputType
        HamJet::Types::Width<HamJet::Types::HJTypes::ThrottleType>() +
        // PrimaryAndSecondaryThrottlesAreSimultaneous
        1 +
        // ThrottleSelectIsWiredToIncrementDecrement
        1 +
        // EngineStartInhibitOutputIsFitted
        1 +
        // EngineStateInputIsFitted
        1 +
        // EngineSpeedInputIsFitted
        1 +
        // ThrottleSelectSwitchOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // ThrottleSelectSwitchActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // ThrottleSelectSwitchPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // ThrottleIncrementOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // ThrottleIncrementActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // ThrottleIncrementPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // ThrottleDecrementOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // ThrottleDecrementActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // ThrottleDecrementPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // EngineStartInterlockOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // EngineStartInterlockActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // EngineStartInterlockPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ConfigurationSection::UnpackData( EngineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EngineInterfaceDataBitCount() )
        {
            return false;
        }
        data.UseInternalThrottleSwitching = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.PrimaryThrottleOutputType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrottleType>( unpacker );
        data.SecondaryThrottleOutputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.SecondaryThrottleOutputType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrottleType>( unpacker );
        data.PrimaryAndSecondaryThrottlesAreSimultaneous = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ThrottleSelectIsWiredToIncrementDecrement = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EngineStartInhibitOutputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EngineStateInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EngineSpeedInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ThrottleSelectSwitchOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.ThrottleSelectSwitchActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.ThrottleSelectSwitchPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.ThrottleIncrementOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.ThrottleIncrementActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.ThrottleIncrementPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.ThrottleDecrementOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.ThrottleDecrementActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.ThrottleDecrementPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.EngineStartInterlockOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.EngineStartInterlockActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.EngineStartInterlockPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ConfigurationSection::PackData( const EngineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ConfigurationSection::EngineInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UseInternalThrottleSwitching );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.UseInternalThrottleSwitching";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PrimaryThrottleOutputType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.PrimaryThrottleOutputType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SecondaryThrottleOutputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.SecondaryThrottleOutputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SecondaryThrottleOutputType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.SecondaryThrottleOutputType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PrimaryAndSecondaryThrottlesAreSimultaneous );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.PrimaryAndSecondaryThrottlesAreSimultaneous";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleSelectIsWiredToIncrementDecrement );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleSelectIsWiredToIncrementDecrement";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineStartInhibitOutputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.EngineStartInhibitOutputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineStateInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.EngineStateInputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineSpeedInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.EngineSpeedInputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleSelectSwitchOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleSelectSwitchOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleSelectSwitchActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleSelectSwitchActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleSelectSwitchPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleSelectSwitchPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleIncrementOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleIncrementOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleIncrementActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleIncrementActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleIncrementPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleIncrementPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleDecrementOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleDecrementOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleDecrementActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleDecrementActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleDecrementPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.ThrottleDecrementPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineStartInterlockOutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.EngineStartInterlockOutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineStartInterlockActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.EngineStartInterlockActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineStartInterlockPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:EngineInterface.EngineStartInterlockPulseTime";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        // Vessel
        bitCount += VesselDataBitCount();
        // Gearbox Interface
        bitCount += GearboxInterfaceDataBitCount();
        // Engine Interface
        bitCount += EngineInterfaceDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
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
        // Gearbox Interface
        if ( result )
        {
            result = UnpackData( GearboxInterface, unpacker );
        }
        // Engine Interface
        if ( result )
        {
            result = UnpackData( EngineInterface, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ConfigurationSection::IsValid()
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
        // Gearbox Interface
        if ( isValid )
        {
            isValid = GearboxInterface.IsValid();
        }
        // Engine Interface
        if ( isValid )
        {
            isValid = EngineInterface.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Parameters Section


    uint32_t CCUControlNodeRecord::ParametersSection::AutopilotDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EngageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackData( AutopilotData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotDataBitCount() )
        {
            return false;
        }
        data.EngageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PackData( const AutopilotData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::AutopilotData::IsValid()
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
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::StandardControlDataBitCount() const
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
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // ForceEngineIdleOnEntryToRemoteBackup
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackData( StandardControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
        data.ForceEngineIdleOnEntryToRemoteBackup = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PackData( const StandardControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::StandardControlData::IsValid()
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ForceEngineIdleOnEntryToRemoteBackup );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardControl.ForceEngineIdleOnEntryToRemoteBackup";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::ThrottleLeverCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Input
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // Demand
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackData( ThrottleLeverCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ThrottleLeverCurveDataBitCount() )
        {
            return false;
        }
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.Demand = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PackData( const ThrottleLeverCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::ThrottleLeverCurveData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::ThreeAxisControlDataBitCount() const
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
    bool CCUControlNodeRecord::ParametersSection::UnpackData( ThreeAxisControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::ParametersSection::PackData( const ThreeAxisControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::ThreeAxisControlData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::GearboxControlDataBitCount() const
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
    bool CCUControlNodeRecord::ParametersSection::UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::ParametersSection::PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::GearboxControlData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::EngineControlDataBitCount() const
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
    bool CCUControlNodeRecord::ParametersSection::UnpackData( EngineControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::ParametersSection::PackData( const EngineControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::EngineControlData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::HMIDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IlluminationOffIsAllowed
        1 +
        // NightVisionModeIsAllowed
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackData( HMIData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HMIDataBitCount() )
        {
            return false;
        }
        data.IlluminationOffIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.NightVisionModeIsAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PackData( const HMIData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::HMIData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::AdvancedControlsDataBitCount() const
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
    bool CCUControlNodeRecord::ParametersSection::UnpackData( AdvancedControlsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void CCUControlNodeRecord::ParametersSection::PackData( const AdvancedControlsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::AdvancedControlsData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::JetOffsetsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // InX
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthHigh>() +
        // InY
        HamJet::Types::Width<HamJet::Types::HJTypes::Length>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackData( JetOffsetsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetOffsetsDataBitCount() )
        {
            return false;
        }
        data.InX = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthHigh>( unpacker );
        data.InY = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Length>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PackData( const JetOffsetsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::JetOffsetsData::IsValid()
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
    uint32_t CCUControlNodeRecord::ParametersSection::ShoreChargingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ChargePermissionExpiryTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackData( ShoreChargingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ShoreChargingDataBitCount() )
        {
            return false;
        }
        data.ChargePermissionExpiryTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PackData( const ShoreChargingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::ShoreChargingData::IsValid()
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
    /// Propulsion Line Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PropulsionLineStateDetectionDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // JetShaftSpeedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // JetHydraulicOilPressureThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PressureShort>() +
        // CheckEngineStateDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // HydraulicPowerTimeThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // JetShaftFreewheelingDetectionShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // JetShaftFreewheelingDetectionTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( PropulsionLineStateDetectionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineStateDetectionDataBitCount() )
        {
            return false;
        }
        data.JetShaftSpeedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.JetHydraulicOilPressureThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.CheckEngineStateDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.HydraulicPowerTimeThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.JetShaftFreewheelingDetectionShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.JetShaftFreewheelingDetectionTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PackData( const PropulsionLineStateDetectionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PropulsionLineStateDetectionData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetShaftSpeedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionLineStateDetection.JetShaftSpeedThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetHydraulicOilPressureThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionLineStateDetection.JetHydraulicOilPressureThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CheckEngineStateDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionLineStateDetection.CheckEngineStateDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HydraulicPowerTimeThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionLineStateDetection.HydraulicPowerTimeThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetShaftFreewheelingDetectionShaftSpeed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionLineStateDetection.JetShaftFreewheelingDetectionShaftSpeed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetShaftFreewheelingDetectionTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PropulsionLineStateDetection.JetShaftFreewheelingDetectionTime";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PhysicalPropertiesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // WaterDensity
        HamJet::Types::Width<HamJet::Types::HJTypes::Density>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( PhysicalPropertiesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PhysicalPropertiesDataBitCount() )
        {
            return false;
        }
        data.WaterDensity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Density>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PackData( const PhysicalPropertiesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PhysicalPropertiesData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( WaterDensity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:PhysicalProperties.WaterDensity";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::VectoredControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ImpellerRatingAt1000
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerTremendouslyHighLong>() +
        // JetDeadrise
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // UpperJetShaftSpeedLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( VectoredControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VectoredControlDataBitCount() )
        {
            return false;
        }
        data.ImpellerRatingAt1000 = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerTremendouslyHighLong>( unpacker );
        data.JetDeadrise = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.UpperJetShaftSpeedLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PackData( const VectoredControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::VectoredControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ImpellerRatingAt1000 );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:VectoredControl.ImpellerRatingAt1000";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JetDeadrise );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:VectoredControl.JetDeadrise";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UpperJetShaftSpeedLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:VectoredControl.UpperJetShaftSpeedLimit";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::RelayDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IdleSwitch1OutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // IdleSwitch1ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // IdleSwitch1PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( RelayData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RelayDataBitCount() )
        {
            return false;
        }
        data.IdleSwitch1OutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.IdleSwitch1ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.IdleSwitch1PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PackData( const RelayData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::RelayData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitch1OutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.IdleSwitch1OutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitch1ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.IdleSwitch1ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitch1PulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.IdleSwitch1PulseTime";
            }
        }
        return isValid;
    }
    /// System Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::RampTimesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SteeringRampTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // ReverseRampTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // ThrottleRampTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( RampTimesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RampTimesDataBitCount() )
        {
            return false;
        }
        data.SteeringRampTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.ReverseRampTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.ThrottleRampTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const RampTimesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::RampTimesData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringRampTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:RampTimes.SteeringRampTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseRampTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:RampTimes.ReverseRampTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleRampTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:RampTimes.ThrottleRampTime";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::ControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ForceEngineIdleOnEntryToBackupOrLocal
        1 +
        // ForceEngineDisengageOnEntryToBackupOrLocal
        1 +
        // ForceEngineDisengageOnExitFromBackupOrLocal
        1 +
        // ThrottleShutdownOnLossOfJetControl
        1 +
        // AllowRemoteJetControlDuringThrottleShutdown
        1 +
        // ReverseDuctClearThrottleLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // ReverseDuctClearTimeout
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( ControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ControlDataBitCount() )
        {
            return false;
        }
        data.ForceEngineIdleOnEntryToBackupOrLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ForceEngineDisengageOnEntryToBackupOrLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ForceEngineDisengageOnExitFromBackupOrLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ThrottleShutdownOnLossOfJetControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowRemoteJetControlDuringThrottleShutdown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ReverseDuctClearThrottleLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.ReverseDuctClearTimeout = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const ControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::ControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ForceEngineIdleOnEntryToBackupOrLocal );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.ForceEngineIdleOnEntryToBackupOrLocal";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ForceEngineDisengageOnEntryToBackupOrLocal );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.ForceEngineDisengageOnEntryToBackupOrLocal";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ForceEngineDisengageOnExitFromBackupOrLocal );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.ForceEngineDisengageOnExitFromBackupOrLocal";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleShutdownOnLossOfJetControl );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.ThrottleShutdownOnLossOfJetControl";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AllowRemoteJetControlDuringThrottleShutdown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.AllowRemoteJetControlDuringThrottleShutdown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseDuctClearThrottleLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.ReverseDuctClearThrottleLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseDuctClearTimeout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Control.ReverseDuctClearTimeout";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InterlocksDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ReverseDuctProtectionThrottleLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // ReverseDuctThrottleInhibitIsEnabled
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( InterlocksData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InterlocksDataBitCount() )
        {
            return false;
        }
        data.ReverseDuctProtectionThrottleLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.ReverseDuctThrottleInhibitIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const InterlocksData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InterlocksData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseDuctProtectionThrottleLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Interlocks.ReverseDuctProtectionThrottleLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseDuctThrottleInhibitIsEnabled );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:Interlocks.ReverseDuctThrottleInhibitIsEnabled";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InternalCombustionPowertrainDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IdleRPMDeadband
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( InternalCombustionPowertrainData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InternalCombustionPowertrainDataBitCount() )
        {
            return false;
        }
        data.IdleRPMDeadband = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const InternalCombustionPowertrainData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InternalCombustionPowertrainData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleRPMDeadband );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:InternalCombustionPowertrain.IdleRPMDeadband";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Ramp Times
        bitCount += RampTimesDataBitCount();
        // Control
        bitCount += ControlDataBitCount();
        // Interlocks
        bitCount += InterlocksDataBitCount();
        // Internal Combustion Powertrain
        bitCount += InternalCombustionPowertrainDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Ramp Times
        if ( result )
        {
            result = UnpackData( RampTimes, unpacker );
        }
        // Control
        if ( result )
        {
            result = UnpackData( Control, unpacker );
        }
        // Interlocks
        if ( result )
        {
            result = UnpackData( Interlocks, unpacker );
        }
        // Internal Combustion Powertrain
        if ( result )
        {
            result = UnpackData( InternalCombustionPowertrain, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::IsValid()
    {
        bool isValid = true;
        // Ramp Times
        if ( isValid )
        {
            isValid = RampTimes.IsValid();
        }
        // Control
        if ( isValid )
        {
            isValid = Control.IsValid();
        }
        // Interlocks
        if ( isValid )
        {
            isValid = Interlocks.IsValid();
        }
        // Internal Combustion Powertrain
        if ( isValid )
        {
            isValid = InternalCombustionPowertrain.IsValid();
        }
        return isValid;
    }
    /// End of System Section


    /// Engine Interface Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::ThrottleOutputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // IdleSwitchThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // HighThrottleThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::UnpackData( ThrottleOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ThrottleOutputDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.IdleSwitchThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.HighThrottleThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PackData( const ThrottleOutputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::ThrottleOutputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineInterface:ThrottleOutput.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineInterface:ThrottleOutput.Maximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitchThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineInterface:ThrottleOutput.IdleSwitchThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighThrottleThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineInterface:ThrottleOutput.HighThrottleThreshold";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::RPMSensorDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftFeatureCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::UnpackData( RPMSensorData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RPMSensorDataBitCount() )
        {
            return false;
        }
        data.ShaftFeatureCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PackData( const RPMSensorData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::RPMSensorData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftFeatureCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EngineInterface:RPMSensor.ShaftFeatureCount";
            }
        }
        return isValid;
    }
    /// Primary Throttle Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::BiasDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Current
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // ThrottleInputImpedance
        HamJet::Types::Width<HamJet::Types::HJTypes::ResistanceHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( BiasData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BiasDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Current = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.ThrottleInputImpedance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ResistanceHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const BiasData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::BiasData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Voltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Bias.Voltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Current );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Bias.Current";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleInputImpedance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Bias.ThrottleInputImpedance";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::VoltageDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( VoltageData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoltageDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const VoltageData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::VoltageData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Voltage.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Voltage.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::CurrentDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( CurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < CurrentDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const CurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::CurrentData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Current.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Current.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::FrequencyDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( FrequencyData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FrequencyDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const FrequencyData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::FrequencyData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Voltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Frequency.Voltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Frequency.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Frequency.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PWMDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Frequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( PWMData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PWMDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Frequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const PWMData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PWMData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Voltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:PWM.Voltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Frequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:PWM.Frequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:PWM.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:PWM.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Bias
        bitCount += BiasDataBitCount();
        // Voltage
        bitCount += _OptionMetadataBitCount;
        if ( VoltageIsFitted )
        {
            bitCount += VoltageDataBitCount();
        }
        // Current
        bitCount += _OptionMetadataBitCount;
        if ( CurrentIsFitted )
        {
            bitCount += CurrentDataBitCount();
        }
        // Frequency
        bitCount += _OptionMetadataBitCount;
        if ( FrequencyIsFitted )
        {
            bitCount += FrequencyDataBitCount();
        }
        // PWM
        bitCount += _OptionMetadataBitCount;
        if ( PWMIsFitted )
        {
            bitCount += PWMDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Bias
        if ( result )
        {
            result = UnpackData( Bias, unpacker );
        }
        // Voltage
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            VoltageIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( VoltageIsFitted )
            {
                result = UnpackData( Voltage, unpacker );
            }
        }
        // Current
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            CurrentIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( CurrentIsFitted )
            {
                result = UnpackData( Current, unpacker );
            }
        }
        // Frequency
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            FrequencyIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( FrequencyIsFitted )
            {
                result = UnpackData( Frequency, unpacker );
            }
        }
        // PWM
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            PWMIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( PWMIsFitted )
            {
                result = UnpackData( PWM, unpacker );
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::IsValid()
    {
        bool isValid = true;
        // Bias
        if ( isValid )
        {
            isValid = Bias.IsValid();
        }
        // Voltage
        if ( VoltageIsFitted && isValid )
        {
            isValid = Voltage.IsValid();
        }
        // Current
        if ( CurrentIsFitted && isValid )
        {
            isValid = Current.IsValid();
        }
        // Frequency
        if ( FrequencyIsFitted && isValid )
        {
            isValid = Frequency.IsValid();
        }
        // PWM
        if ( PWMIsFitted && isValid )
        {
            isValid = PWM.IsValid();
        }
        return isValid;
    }
    /// End of Primary Throttle Section


    /// Secondary Throttle Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::BiasDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Current
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // ThrottleInputImpedance
        HamJet::Types::Width<HamJet::Types::HJTypes::ResistanceHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( BiasData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BiasDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Current = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.ThrottleInputImpedance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ResistanceHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const BiasData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::BiasData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Voltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Bias.Voltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Current );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Bias.Current";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleInputImpedance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Bias.ThrottleInputImpedance";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::VoltageDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( VoltageData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoltageDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const VoltageData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::VoltageData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Voltage.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Voltage.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::CurrentDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( CurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < CurrentDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const CurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::CurrentData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Current.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Current.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::FrequencyDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( FrequencyData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FrequencyDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const FrequencyData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::FrequencyData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Voltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Frequency.Voltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Frequency.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Frequency.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PWMDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Frequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( PWMData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PWMDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Frequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const PWMData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PWMData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Voltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:PWM.Voltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Frequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:PWM.Frequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Minimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:PWM.Minimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Maximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:PWM.Maximum";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Bias
        bitCount += BiasDataBitCount();
        // Voltage
        bitCount += _OptionMetadataBitCount;
        if ( VoltageIsFitted )
        {
            bitCount += VoltageDataBitCount();
        }
        // Current
        bitCount += _OptionMetadataBitCount;
        if ( CurrentIsFitted )
        {
            bitCount += CurrentDataBitCount();
        }
        // Frequency
        bitCount += _OptionMetadataBitCount;
        if ( FrequencyIsFitted )
        {
            bitCount += FrequencyDataBitCount();
        }
        // PWM
        bitCount += _OptionMetadataBitCount;
        if ( PWMIsFitted )
        {
            bitCount += PWMDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Bias
        if ( result )
        {
            result = UnpackData( Bias, unpacker );
        }
        // Voltage
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            VoltageIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( VoltageIsFitted )
            {
                result = UnpackData( Voltage, unpacker );
            }
        }
        // Current
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            CurrentIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( CurrentIsFitted )
            {
                result = UnpackData( Current, unpacker );
            }
        }
        // Frequency
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            FrequencyIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( FrequencyIsFitted )
            {
                result = UnpackData( Frequency, unpacker );
            }
        }
        // PWM
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            PWMIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( PWMIsFitted )
            {
                result = UnpackData( PWM, unpacker );
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::IsValid()
    {
        bool isValid = true;
        // Bias
        if ( isValid )
        {
            isValid = Bias.IsValid();
        }
        // Voltage
        if ( VoltageIsFitted && isValid )
        {
            isValid = Voltage.IsValid();
        }
        // Current
        if ( CurrentIsFitted && isValid )
        {
            isValid = Current.IsValid();
        }
        // Frequency
        if ( FrequencyIsFitted && isValid )
        {
            isValid = Frequency.IsValid();
        }
        // PWM
        if ( PWMIsFitted && isValid )
        {
            isValid = PWM.IsValid();
        }
        return isValid;
    }
    /// End of Secondary Throttle Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Throttle Output
        bitCount += ThrottleOutputDataBitCount();
        // RPM Sensor
        bitCount += RPMSensorDataBitCount();
        // Primary Throttle
        bitCount += PrimaryThrottle.SectionBitCount();
        // Secondary Throttle
        bitCount += SecondaryThrottle.SectionBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Throttle Output
        if ( result )
        {
            result = UnpackData( ThrottleOutput, unpacker );
        }
        // RPM Sensor
        if ( result )
        {
            result = UnpackData( RPMSensor, unpacker );
        }
        // Primary Throttle
        if ( result )
        {
            result = PrimaryThrottle.UnpackSection( unpacker );
        }
        // Secondary Throttle
        if ( result )
        {
            result = SecondaryThrottle.UnpackSection( unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Throttle Output
        if ( isValid )
        {
            isValid = ThrottleOutput.IsValid();
        }
        // RPM Sensor
        if ( isValid )
        {
            isValid = RPMSensor.IsValid();
        }
        // Primary Throttle
        if ( isValid )
        {
            isValid = PrimaryThrottle.IsValid();
        }
        // Secondary Throttle
        if ( isValid )
        {
            isValid = SecondaryThrottle.IsValid();
        }
        return isValid;
    }
    /// End of Engine Interface Section


    /// Gearbox Interface Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::LimitsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ThrottleOutputEngageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // ThrottleOutputDisengageLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // RemoteDriveIdleThrottleJack
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( LimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LimitsDataBitCount() )
        {
            return false;
        }
        data.ThrottleOutputEngageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.ThrottleOutputDisengageLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.RemoteDriveIdleThrottleJack = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const LimitsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::LimitsData::IsValid()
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RemoteDriveIdleThrottleJack );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Limits.RemoteDriveIdleThrottleJack";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::OutputMonitorDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DriveEngagedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // NeutralEngagedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // BackflushEngagedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( OutputMonitorData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < OutputMonitorDataBitCount() )
        {
            return false;
        }
        data.DriveEngagedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.NeutralEngagedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.BackflushEngagedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const OutputMonitorData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::OutputMonitorData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveEngagedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:OutputMonitor.DriveEngagedThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralEngagedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:OutputMonitor.NeutralEngagedThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushEngagedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:OutputMonitor.BackflushEngagedThreshold";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::ControlAvailabilityWhileEngineInLocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // RemoteControlAvailable
        1 +
        // BackupControlAvailable
        1 +
        // LocalControlAvailable
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( ControlAvailabilityWhileEngineInLocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ControlAvailabilityWhileEngineInLocalDataBitCount() )
        {
            return false;
        }
        data.RemoteControlAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.BackupControlAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.LocalControlAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const ControlAvailabilityWhileEngineInLocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::ControlAvailabilityWhileEngineInLocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RemoteControlAvailable );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:ControlAvailabilityWhileEngineInLocal.RemoteControlAvailable";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackupControlAvailable );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:ControlAvailabilityWhileEngineInLocal.BackupControlAvailable";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LocalControlAvailable );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:ControlAvailabilityWhileEngineInLocal.LocalControlAvailable";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::RatiosDataBitCount() const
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
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( RatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RatiosDataBitCount() )
        {
            return false;
        }
        data.DriveRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.BackflushRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.DriveHighRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const RatiosData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::RatiosData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Ratios.DriveRatio";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Ratios.BackflushRatio";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveHighRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Ratios.DriveHighRatio";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Limits
        bitCount += LimitsDataBitCount();
        // Output Monitor
        bitCount += OutputMonitorDataBitCount();
        // Control Availability While Engine In Local
        bitCount += ControlAvailabilityWhileEngineInLocalDataBitCount();
        // Ratios
        bitCount += RatiosDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Limits
        if ( result )
        {
            result = UnpackData( Limits, unpacker );
        }
        // Output Monitor
        if ( result )
        {
            result = UnpackData( OutputMonitor, unpacker );
        }
        // Control Availability While Engine In Local
        if ( result )
        {
            result = UnpackData( ControlAvailabilityWhileEngineInLocal, unpacker );
        }
        // Ratios
        if ( result )
        {
            result = UnpackData( Ratios, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Limits
        if ( isValid )
        {
            isValid = Limits.IsValid();
        }
        // Output Monitor
        if ( isValid )
        {
            isValid = OutputMonitor.IsValid();
        }
        // Control Availability While Engine In Local
        if ( isValid )
        {
            isValid = ControlAvailabilityWhileEngineInLocal.IsValid();
        }
        // Ratios
        if ( isValid )
        {
            isValid = Ratios.IsValid();
        }
        return isValid;
    }
    /// End of Gearbox Interface Section


    /// Emergency Disengage Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::SignalTypesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EngineDisengageInputSignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::TriggeringType>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::UnpackData( SignalTypesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SignalTypesDataBitCount() )
        {
            return false;
        }
        data.EngineDisengageInputSignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TriggeringType>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::PackData( const SignalTypesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::SignalTypesData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineDisengageInputSignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EmergencyDisengage:SignalTypes.EngineDisengageInputSignalType";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::DelaysDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // NeutralDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::UnpackData( DelaysData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DelaysDataBitCount() )
        {
            return false;
        }
        data.NeutralDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::PackData( const DelaysData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::DelaysData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EmergencyDisengage:Delays.NeutralDelay";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Signal Types
        bitCount += SignalTypesDataBitCount();
        // Delays
        bitCount += DelaysDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Signal Types
        if ( result )
        {
            result = UnpackData( SignalTypes, unpacker );
        }
        // Delays
        if ( result )
        {
            result = UnpackData( Delays, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::IsValid()
    {
        bool isValid = true;
        // Signal Types
        if ( isValid )
        {
            isValid = SignalTypes.IsValid();
        }
        // Delays
        if ( isValid )
        {
            isValid = Delays.IsValid();
        }
        return isValid;
    }
    /// End of Emergency Disengage Section


    /// Jet Characteristics Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PerformanceCharacteristicsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PumpEfficiency
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // InletEfficiency
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // WakeFactor
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // MaximumStreamToVesselVelocityRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHighShort>() +
        // StaticReductionFactor
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // DuctEfficiency
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( PerformanceCharacteristicsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PerformanceCharacteristicsDataBitCount() )
        {
            return false;
        }
        data.PumpEfficiency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.InletEfficiency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.WakeFactor = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.MaximumStreamToVesselVelocityRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHighShort>( unpacker );
        data.StaticReductionFactor = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.DuctEfficiency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const PerformanceCharacteristicsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PerformanceCharacteristicsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PumpEfficiency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:PerformanceCharacteristics.PumpEfficiency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InletEfficiency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:PerformanceCharacteristics.InletEfficiency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( WakeFactor );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:PerformanceCharacteristics.WakeFactor";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumStreamToVesselVelocityRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:PerformanceCharacteristics.MaximumStreamToVesselVelocityRatio";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StaticReductionFactor );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:PerformanceCharacteristics.StaticReductionFactor";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DuctEfficiency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:PerformanceCharacteristics.DuctEfficiency";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::GeometryDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // NozzleRadius
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // HorizontalSplitterToBucketPivot
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // BucketCylinderEndToBucketPivot
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // BucketCylinderPivotToBucketPivot
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // BucketPivotOffset
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // HorizontalSplitterToBucketCylinderEndAngle
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // BucketCylinderPivotAngle
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // BucketPivotToNozzlePivotOffset
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // MinimumBucketCylinderPivotToBucketCylinderEnd
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // DuctOutletAngleInVertical
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // DuctOutletAngleInHorizontal
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // SteeringNozzleLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // MinimumBucketCylinderExtension
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // CutBucketCylinderExtension
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // DefaultZeroSpeedBucketCylinderExtension
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // MaximumBucketCylinderExtension
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
        // FullAheadStroke
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // FullReverseStroke
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // FullPortSteeringNozzleAngle
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // FullStarboardSteeringNozzleAngle
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
        // FullPortSteeringStroke
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // FullStarboardSteeringStroke
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( GeometryData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GeometryDataBitCount() )
        {
            return false;
        }
        data.NozzleRadius = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.HorizontalSplitterToBucketPivot = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.BucketCylinderEndToBucketPivot = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.BucketCylinderPivotToBucketPivot = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.BucketPivotOffset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.HorizontalSplitterToBucketCylinderEndAngle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.BucketCylinderPivotAngle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.BucketPivotToNozzlePivotOffset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.MinimumBucketCylinderPivotToBucketCylinderEnd = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.DuctOutletAngleInVertical = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.DuctOutletAngleInHorizontal = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.SteeringNozzleLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.MinimumBucketCylinderExtension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.CutBucketCylinderExtension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.DefaultZeroSpeedBucketCylinderExtension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.MaximumBucketCylinderExtension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker );
        data.FullAheadStroke = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.FullReverseStroke = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.FullPortSteeringNozzleAngle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.FullStarboardSteeringNozzleAngle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker );
        data.FullPortSteeringStroke = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.FullStarboardSteeringStroke = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const GeometryData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::GeometryData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NozzleRadius );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.NozzleRadius";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HorizontalSplitterToBucketPivot );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.HorizontalSplitterToBucketPivot";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketCylinderEndToBucketPivot );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.BucketCylinderEndToBucketPivot";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketCylinderPivotToBucketPivot );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.BucketCylinderPivotToBucketPivot";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketPivotOffset );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.BucketPivotOffset";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HorizontalSplitterToBucketCylinderEndAngle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.HorizontalSplitterToBucketCylinderEndAngle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketCylinderPivotAngle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.BucketCylinderPivotAngle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketPivotToNozzlePivotOffset );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.BucketPivotToNozzlePivotOffset";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumBucketCylinderPivotToBucketCylinderEnd );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.MinimumBucketCylinderPivotToBucketCylinderEnd";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DuctOutletAngleInVertical );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.DuctOutletAngleInVertical";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DuctOutletAngleInHorizontal );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.DuctOutletAngleInHorizontal";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringNozzleLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.SteeringNozzleLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumBucketCylinderExtension );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.MinimumBucketCylinderExtension";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CutBucketCylinderExtension );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.CutBucketCylinderExtension";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DefaultZeroSpeedBucketCylinderExtension );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.DefaultZeroSpeedBucketCylinderExtension";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumBucketCylinderExtension );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.MaximumBucketCylinderExtension";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullAheadStroke );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.FullAheadStroke";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullReverseStroke );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.FullReverseStroke";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullPortSteeringNozzleAngle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.FullPortSteeringNozzleAngle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullStarboardSteeringNozzleAngle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.FullStarboardSteeringNozzleAngle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullPortSteeringStroke );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.FullPortSteeringStroke";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullStarboardSteeringStroke );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Geometry.FullStarboardSteeringStroke";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IterationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SteeringSlope
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioVeryHighBipolarShortish>() +
        // BucketCylinderSlope
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioUltraHighBipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( IterationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IterationDataBitCount() )
        {
            return false;
        }
        data.SteeringSlope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioVeryHighBipolarShortish>( unpacker );
        data.BucketCylinderSlope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioUltraHighBipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const IterationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IterationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SteeringSlope );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Iteration.SteeringSlope";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BucketCylinderSlope );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:Iteration.BucketCylinderSlope";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::JetSetupDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DefaultReverseCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // DefaultSteeringCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( JetSetupData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetSetupDataBitCount() )
        {
            return false;
        }
        data.DefaultReverseCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.DefaultSteeringCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const JetSetupData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::JetSetupData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DefaultReverseCurrent );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:JetSetup.DefaultReverseCurrent";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DefaultSteeringCurrent );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:JetSetup.DefaultSteeringCurrent";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SteeringAxisResponseDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SensorRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // Extension
        HamJet::Types::Width<HamJet::Types::HJTypes::Position>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( SteeringAxisResponseData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SteeringAxisResponseDataBitCount() )
        {
            return false;
        }
        data.SensorRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.Extension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Position>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const SteeringAxisResponseData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SteeringAxisResponseData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:SteeringAxisResponse.SensorRatio";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Extension );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:SteeringAxisResponse.Extension";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::ReverseAxisResponseDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SensorRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // Extension
        HamJet::Types::Width<HamJet::Types::HJTypes::Position>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( ReverseAxisResponseData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ReverseAxisResponseDataBitCount() )
        {
            return false;
        }
        data.SensorRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.Extension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Position>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const ReverseAxisResponseData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::ReverseAxisResponseData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:ReverseAxisResponse.SensorRatio";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Extension );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetCharacteristics:ReverseAxisResponse.Extension";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Performance Characteristics
        bitCount += PerformanceCharacteristicsDataBitCount();
        // Geometry
        bitCount += GeometryDataBitCount();
        // Iteration
        bitCount += IterationDataBitCount();
        // Jet Setup
        bitCount += JetSetupDataBitCount();
        // Steering Axis Response
        bitCount += SteeringAxisResponseCountWidth;
        for (uint32_t i=0; i < SteeringAxisResponseCount; i++)
        {
            bitCount += SteeringAxisResponseDataBitCount();
        }
        // Reverse Axis Response
        bitCount += ReverseAxisResponseCountWidth;
        for (uint32_t i=0; i < ReverseAxisResponseCount; i++)
        {
            bitCount += ReverseAxisResponseDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Performance Characteristics
        if ( result )
        {
            result = UnpackData( PerformanceCharacteristics, unpacker );
        }
        // Geometry
        if ( result )
        {
            result = UnpackData( Geometry, unpacker );
        }
        // Iteration
        if ( result )
        {
            result = UnpackData( Iteration, unpacker );
        }
        // Jet Setup
        if ( result )
        {
            result = UnpackData( JetSetup, unpacker );
        }
        // Steering Axis Response
        if ( result )
        {
            result = (unpacker.RemainingBits() >= SteeringAxisResponseCountWidth);
            SteeringAxisResponseCount = result ? HamJet::Types::UnpackFrom<uint8_t, SteeringAxisResponseCountWidth>( unpacker ) : 0;
            if ( SteeringAxisResponseCount > MaximumSteeringAxisResponseCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < SteeringAxisResponseCount && result; i++)
                {
                    result = UnpackData( SteeringAxisResponse[i], unpacker );
                }
            }
        }
        // Reverse Axis Response
        if ( result )
        {
            result = (unpacker.RemainingBits() >= ReverseAxisResponseCountWidth);
            ReverseAxisResponseCount = result ? HamJet::Types::UnpackFrom<uint8_t, ReverseAxisResponseCountWidth>( unpacker ) : 0;
            if ( ReverseAxisResponseCount > MaximumReverseAxisResponseCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < ReverseAxisResponseCount && result; i++)
                {
                    result = UnpackData( ReverseAxisResponse[i], unpacker );
                }
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IsValid()
    {
        bool isValid = true;
        // Performance Characteristics
        if ( isValid )
        {
            isValid = PerformanceCharacteristics.IsValid();
        }
        // Geometry
        if ( isValid )
        {
            isValid = Geometry.IsValid();
        }
        // Iteration
        if ( isValid )
        {
            isValid = Iteration.IsValid();
        }
        // Jet Setup
        if ( isValid )
        {
            isValid = JetSetup.IsValid();
        }
        // Steering Axis Response
        if ( ( SteeringAxisResponseCount > MaximumSteeringAxisResponseCount ) && isValid)
        {
            // Data specifies more than the maximum count of Steering Axis Response
            isValid = false;
            pInvalidContentDescription = "Invalid: JetCharacteristics:SteeringAxisResponseCount";
        }
        else
        {
            for( uint32_t i=0; ( i < SteeringAxisResponseCount ) && isValid; i++ )
            {
                isValid = SteeringAxisResponse[i].IsValid();
            }
        }
        // Reverse Axis Response
        if ( ( ReverseAxisResponseCount > MaximumReverseAxisResponseCount ) && isValid)
        {
            // Data specifies more than the maximum count of Reverse Axis Response
            isValid = false;
            pInvalidContentDescription = "Invalid: JetCharacteristics:ReverseAxisResponseCount";
        }
        else
        {
            for( uint32_t i=0; ( i < ReverseAxisResponseCount ) && isValid; i++ )
            {
                isValid = ReverseAxisResponse[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Jet Characteristics Section


    /// Jet Axis Controller Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PositionSensingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // PowerIs12V
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( PositionSensingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PositionSensingDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const PositionSensingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PositionSensingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:PositionSensing.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:PositionSensing.PowerIs12V";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringPositionDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Kp
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // Kd
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // N
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // IMax
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // IThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // ISlewLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // ErrorThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageLowShort>() +
        // OpenLoopCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // OpenLoopPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // GiveUpOnUnachievedPositionTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalShort>() +
        // SolenoidPolarityInversion
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>() +
        // PositionSensorPolarityInversion
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>() +
        // StuckTimeout
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalLowShort>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( SteeringPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SteeringPositionDataBitCount() )
        {
            return false;
        }
        data.Kp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.Kd = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.N = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.IMax = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.IThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.ISlewLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.ErrorThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageLowShort>( unpacker );
        data.OpenLoopCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.OpenLoopPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.GiveUpOnUnachievedPositionTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalShort>( unpacker );
        data.SolenoidPolarityInversion = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        data.PositionSensorPolarityInversion = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        data.StuckTimeout = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalLowShort>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const SteeringPositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringPositionData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Kp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.Kp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Kd );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.Kd";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( N );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.N";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IMax );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.IMax";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.IThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ISlewLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.ISlewLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ErrorThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.ErrorThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OpenLoopCurrent );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.OpenLoopCurrent";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OpenLoopPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.OpenLoopPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GiveUpOnUnachievedPositionTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.GiveUpOnUnachievedPositionTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SolenoidPolarityInversion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.SolenoidPolarityInversion";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionSensorPolarityInversion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.PositionSensorPolarityInversion";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StuckTimeout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringPosition.StuckTimeout";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReversePositionDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Kp
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // Kd
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // N
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // IMax
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // IThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // ISlewLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // ErrorThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageLowShort>() +
        // OpenLoopCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShort>() +
        // OpenLoopPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // GiveUpOnUnachievedPositionTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalShort>() +
        // SolenoidPolarityInversion
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>() +
        // PositionSensorPolarityInversion
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>() +
        // StuckTimeout
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalLowShort>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( ReversePositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ReversePositionDataBitCount() )
        {
            return false;
        }
        data.Kp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.Kd = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.N = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.IMax = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.IThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.ISlewLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.ErrorThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageLowShort>( unpacker );
        data.OpenLoopCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShort>( unpacker );
        data.OpenLoopPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.GiveUpOnUnachievedPositionTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalShort>( unpacker );
        data.SolenoidPolarityInversion = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        data.PositionSensorPolarityInversion = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        data.StuckTimeout = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalLowShort>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const ReversePositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReversePositionData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Kp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.Kp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Kd );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.Kd";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( N );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.N";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IMax );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.IMax";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.IThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ISlewLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.ISlewLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ErrorThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.ErrorThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OpenLoopCurrent );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.OpenLoopCurrent";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OpenLoopPulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.OpenLoopPulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GiveUpOnUnachievedPositionTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.GiveUpOnUnachievedPositionTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SolenoidPolarityInversion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.SolenoidPolarityInversion";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionSensorPolarityInversion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.PositionSensorPolarityInversion";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StuckTimeout );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReversePosition.StuckTimeout";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringCurrentDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Kp
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt16>() +
        // Ki
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt16>() +
        // PWMFrequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // DitherFrequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // DitherAmplitude
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( SteeringCurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SteeringCurrentDataBitCount() )
        {
            return false;
        }
        data.Kp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
        data.Ki = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
        data.PWMFrequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.DitherFrequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.DitherAmplitude = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const SteeringCurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringCurrentData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Kp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringCurrent.Kp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Ki );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringCurrent.Ki";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PWMFrequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringCurrent.PWMFrequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DitherFrequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringCurrent.DitherFrequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DitherAmplitude );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:SteeringCurrent.DitherAmplitude";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReverseCurrentDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Kp
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt16>() +
        // Ki
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt16>() +
        // PWMFrequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // DitherFrequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // DitherAmplitude
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( ReverseCurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ReverseCurrentDataBitCount() )
        {
            return false;
        }
        data.Kp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
        data.Ki = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
        data.PWMFrequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.DitherFrequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.DitherAmplitude = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const ReverseCurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReverseCurrentData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Kp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReverseCurrent.Kp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Ki );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReverseCurrent.Ki";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PWMFrequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReverseCurrent.PWMFrequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DitherFrequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReverseCurrent.DitherFrequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DitherAmplitude );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetAxisController:ReverseCurrent.DitherAmplitude";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Position Sensing
        bitCount += PositionSensingDataBitCount();
        // Steering Position
        bitCount += SteeringPositionDataBitCount();
        // Reverse Position
        bitCount += ReversePositionDataBitCount();
        // Steering Current
        bitCount += SteeringCurrentDataBitCount();
        // Reverse Current
        bitCount += ReverseCurrentDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Position Sensing
        if ( result )
        {
            result = UnpackData( PositionSensing, unpacker );
        }
        // Steering Position
        if ( result )
        {
            result = UnpackData( SteeringPosition, unpacker );
        }
        // Reverse Position
        if ( result )
        {
            result = UnpackData( ReversePosition, unpacker );
        }
        // Steering Current
        if ( result )
        {
            result = UnpackData( SteeringCurrent, unpacker );
        }
        // Reverse Current
        if ( result )
        {
            result = UnpackData( ReverseCurrent, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::IsValid()
    {
        bool isValid = true;
        // Position Sensing
        if ( isValid )
        {
            isValid = PositionSensing.IsValid();
        }
        // Steering Position
        if ( isValid )
        {
            isValid = SteeringPosition.IsValid();
        }
        // Reverse Position
        if ( isValid )
        {
            isValid = ReversePosition.IsValid();
        }
        // Steering Current
        if ( isValid )
        {
            isValid = SteeringCurrent.IsValid();
        }
        // Reverse Current
        if ( isValid )
        {
            isValid = ReverseCurrent.IsValid();
        }
        return isValid;
    }
    /// End of Jet Axis Controller Section


    /// Hybrid Propulsion Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::RPMLimitsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IdleRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumElectricOnlyRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumDieselOnlyRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // IdleElectricRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // ThrottleForIdenticalDieselAndElectricRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // MinimumAutomaticDieselRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MinimumGenerationEngageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumGenerationEngageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // GenerationEngageRPMTolerance
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MinimumGenerationDisengageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumGenerationDisengageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // GenerationDisengageRPMTolerance
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( RPMLimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RPMLimitsDataBitCount() )
        {
            return false;
        }
        data.IdleRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumElectricOnlyRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumDieselOnlyRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.IdleElectricRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.ThrottleForIdenticalDieselAndElectricRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.MinimumAutomaticDieselRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MinimumGenerationEngageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumGenerationEngageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.GenerationEngageRPMTolerance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MinimumGenerationDisengageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumGenerationDisengageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.GenerationDisengageRPMTolerance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const RPMLimitsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::RPMLimitsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.IdleRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MaximumRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumElectricOnlyRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MaximumElectricOnlyRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumDieselOnlyRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MaximumDieselOnlyRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleElectricRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.IdleElectricRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleForIdenticalDieselAndElectricRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.ThrottleForIdenticalDieselAndElectricRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumAutomaticDieselRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MinimumAutomaticDieselRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumGenerationEngageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MinimumGenerationEngageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumGenerationEngageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MaximumGenerationEngageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GenerationEngageRPMTolerance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.GenerationEngageRPMTolerance";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumGenerationDisengageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MinimumGenerationDisengageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumGenerationDisengageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.MaximumGenerationDisengageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GenerationDisengageRPMTolerance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:RPMLimits.GenerationDisengageRPMTolerance";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::EngineStartStopDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AutomaticEngineStartGiveUpTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AutomaticEngineStopDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>() +
        // AutomaticEngineStartStaggerDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AutomaticEngineStartRampDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AutomaticEngineStartRampTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // RequireFirstEngineStartByOperator
        1 +
        // ZeroThrustElectricStopDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AutomaticDieselToElectricDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( EngineStartStopData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < EngineStartStopDataBitCount() )
        {
            return false;
        }
        data.AutomaticEngineStartGiveUpTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AutomaticEngineStopDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        data.AutomaticEngineStartStaggerDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AutomaticEngineStartRampDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AutomaticEngineStartRampTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.RequireFirstEngineStartByOperator = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ZeroThrustElectricStopDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AutomaticDieselToElectricDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const EngineStartStopData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::EngineStartStopData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticEngineStartGiveUpTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.AutomaticEngineStartGiveUpTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticEngineStopDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.AutomaticEngineStopDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticEngineStartStaggerDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.AutomaticEngineStartStaggerDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticEngineStartRampDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.AutomaticEngineStartRampDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticEngineStartRampTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.AutomaticEngineStartRampTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RequireFirstEngineStartByOperator );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.RequireFirstEngineStartByOperator";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ZeroThrustElectricStopDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.ZeroThrustElectricStopDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticDieselToElectricDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:EngineStartStop.AutomaticDieselToElectricDelay";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::ModeTransitionsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GearChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AuxiliaryClutchChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // UpdateOutputsGiveUpTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // AtSpeedThrottleThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // MatchedTorqueTolerance
        HamJet::Types::Width<HamJet::Types::HJTypes::TorqueBipolar>() +
        // ElectricMachineIsStoppedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // BoostIsDisengagedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::TorqueBipolar>() +
        // GenerationIsDisengagedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHighBipolar>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( ModeTransitionsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ModeTransitionsDataBitCount() )
        {
            return false;
        }
        data.GearChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AuxiliaryClutchChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.UpdateOutputsGiveUpTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.AtSpeedThrottleThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.MatchedTorqueTolerance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TorqueBipolar>( unpacker );
        data.ElectricMachineIsStoppedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.BoostIsDisengagedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TorqueBipolar>( unpacker );
        data.GenerationIsDisengagedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHighBipolar>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const ModeTransitionsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::ModeTransitionsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearChangeWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.GearChangeWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryClutchChangeWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.AuxiliaryClutchChangeWaitTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UpdateOutputsGiveUpTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.UpdateOutputsGiveUpTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AtSpeedThrottleThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.AtSpeedThrottleThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MatchedTorqueTolerance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.MatchedTorqueTolerance";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricMachineIsStoppedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.ElectricMachineIsStoppedThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BoostIsDisengagedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.BoostIsDisengagedThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GenerationIsDisengagedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:ModeTransitions.GenerationIsDisengagedThreshold";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::GenerationPowerCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // Power
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( GenerationPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GenerationPowerCurveDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.Power = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const GenerationPowerCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::GenerationPowerCurveData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftSpeed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:GenerationPowerCurve.ShaftSpeed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Power );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:GenerationPowerCurve.Power";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::HighSpeedBoostPowerCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // Power
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( HighSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HighSpeedBoostPowerCurveDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.Power = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const HighSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::HighSpeedBoostPowerCurveData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftSpeed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:HighSpeedBoostPowerCurve.ShaftSpeed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Power );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:HighSpeedBoostPowerCurve.Power";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::AllSpeedBoostPowerCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // Power
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( AllSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AllSpeedBoostPowerCurveDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.Power = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const AllSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::AllSpeedBoostPowerCurveData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftSpeed );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:AllSpeedBoostPowerCurve.ShaftSpeed";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Power );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: HybridPropulsion:AllSpeedBoostPowerCurve.Power";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // RPM Limits
        bitCount += RPMLimitsDataBitCount();
        // Engine Start/Stop
        bitCount += EngineStartStopDataBitCount();
        // Mode Transitions
        bitCount += ModeTransitionsDataBitCount();
        // Generation Power Curve
        bitCount += GenerationPowerCurveCountWidth;
        for (uint32_t i=0; i < GenerationPowerCurveCount; i++)
        {
            bitCount += GenerationPowerCurveDataBitCount();
        }
        // High-Speed Boost Power Curve
        bitCount += HighSpeedBoostPowerCurveCountWidth;
        for (uint32_t i=0; i < HighSpeedBoostPowerCurveCount; i++)
        {
            bitCount += HighSpeedBoostPowerCurveDataBitCount();
        }
        // All-Speed Boost Power Curve
        bitCount += AllSpeedBoostPowerCurveCountWidth;
        for (uint32_t i=0; i < AllSpeedBoostPowerCurveCount; i++)
        {
            bitCount += AllSpeedBoostPowerCurveDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // RPM Limits
        if ( result )
        {
            result = UnpackData( RPMLimits, unpacker );
        }
        // Engine Start/Stop
        if ( result )
        {
            result = UnpackData( EngineStartStop, unpacker );
        }
        // Mode Transitions
        if ( result )
        {
            result = UnpackData( ModeTransitions, unpacker );
        }
        // Generation Power Curve
        if ( result )
        {
            result = (unpacker.RemainingBits() >= GenerationPowerCurveCountWidth);
            GenerationPowerCurveCount = result ? HamJet::Types::UnpackFrom<uint8_t, GenerationPowerCurveCountWidth>( unpacker ) : 0;
            if ( GenerationPowerCurveCount > MaximumGenerationPowerCurveCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < GenerationPowerCurveCount && result; i++)
                {
                    result = UnpackData( GenerationPowerCurve[i], unpacker );
                }
            }
        }
        // High-Speed Boost Power Curve
        if ( result )
        {
            result = (unpacker.RemainingBits() >= HighSpeedBoostPowerCurveCountWidth);
            HighSpeedBoostPowerCurveCount = result ? HamJet::Types::UnpackFrom<uint8_t, HighSpeedBoostPowerCurveCountWidth>( unpacker ) : 0;
            if ( HighSpeedBoostPowerCurveCount > MaximumHighSpeedBoostPowerCurveCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < HighSpeedBoostPowerCurveCount && result; i++)
                {
                    result = UnpackData( HighSpeedBoostPowerCurve[i], unpacker );
                }
            }
        }
        // All-Speed Boost Power Curve
        if ( result )
        {
            result = (unpacker.RemainingBits() >= AllSpeedBoostPowerCurveCountWidth);
            AllSpeedBoostPowerCurveCount = result ? HamJet::Types::UnpackFrom<uint8_t, AllSpeedBoostPowerCurveCountWidth>( unpacker ) : 0;
            if ( AllSpeedBoostPowerCurveCount > MaximumAllSpeedBoostPowerCurveCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < AllSpeedBoostPowerCurveCount && result; i++)
                {
                    result = UnpackData( AllSpeedBoostPowerCurve[i], unpacker );
                }
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::IsValid()
    {
        bool isValid = true;
        // RPM Limits
        if ( isValid )
        {
            isValid = RPMLimits.IsValid();
        }
        // Engine Start/Stop
        if ( isValid )
        {
            isValid = EngineStartStop.IsValid();
        }
        // Mode Transitions
        if ( isValid )
        {
            isValid = ModeTransitions.IsValid();
        }
        // Generation Power Curve
        if ( ( GenerationPowerCurveCount > MaximumGenerationPowerCurveCount ) && isValid)
        {
            // Data specifies more than the maximum count of Generation Power Curve
            isValid = false;
            pInvalidContentDescription = "Invalid: HybridPropulsion:GenerationPowerCurveCount";
        }
        else
        {
            for( uint32_t i=0; ( i < GenerationPowerCurveCount ) && isValid; i++ )
            {
                isValid = GenerationPowerCurve[i].IsValid();
            }
        }
        // High-Speed Boost Power Curve
        if ( ( HighSpeedBoostPowerCurveCount > MaximumHighSpeedBoostPowerCurveCount ) && isValid)
        {
            // Data specifies more than the maximum count of High-Speed Boost Power Curve
            isValid = false;
            pInvalidContentDescription = "Invalid: HybridPropulsion:HighSpeedBoostPowerCurveCount";
        }
        else
        {
            for( uint32_t i=0; ( i < HighSpeedBoostPowerCurveCount ) && isValid; i++ )
            {
                isValid = HighSpeedBoostPowerCurve[i].IsValid();
            }
        }
        // All-Speed Boost Power Curve
        if ( ( AllSpeedBoostPowerCurveCount > MaximumAllSpeedBoostPowerCurveCount ) && isValid)
        {
            // Data specifies more than the maximum count of All-Speed Boost Power Curve
            isValid = false;
            pInvalidContentDescription = "Invalid: HybridPropulsion:AllSpeedBoostPowerCurveCount";
        }
        else
        {
            for( uint32_t i=0; ( i < AllSpeedBoostPowerCurveCount ) && isValid; i++ )
            {
                isValid = AllSpeedBoostPowerCurve[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Hybrid Propulsion Section


    /// Jet Oil Status Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilLevelDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
        // PowerIs12V
        1 +
        // EnablePullUp
        1 +
        // EnablePullDown
        1 +
        // InputGain
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( HydraulicOilLevelData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HydraulicOilLevelDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullUp = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullDown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InputGain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const HydraulicOilLevelData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilLevelData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilLevel.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilLevel.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilLevel.PowerIs12V";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullUp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilLevel.EnablePullUp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullDown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilLevel.EnablePullDown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputGain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilLevel.InputGain";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilTemperatureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
        // PowerIs12V
        1 +
        // EnablePullUp
        1 +
        // EnablePullDown
        1 +
        // InputGain
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // Gain
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
        // Offset
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolar>() +
        // SensorMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // SensorMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // HighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( HydraulicOilTemperatureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HydraulicOilTemperatureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullUp = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullDown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InputGain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.Gain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.Offset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolar>( unpacker );
        data.SensorMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.SensorMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.HighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const HydraulicOilTemperatureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilTemperatureData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.PowerIs12V";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullUp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.EnablePullUp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullDown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.EnablePullDown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputGain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.InputGain";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Gain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.Gain";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Offset );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.Offset";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.SensorMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.SensorMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilTemperature.HighLimit";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilPressureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
        // PowerIs12V
        1 +
        // EnablePullUp
        1 +
        // EnablePullDown
        1 +
        // InputGain
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // Gain
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
        // Offset
        HamJet::Types::Width<HamJet::Types::HJTypes::PressureBipolar>() +
        // SensorMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PressureShort>() +
        // SensorMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::PressureShort>() +
        // LowLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PressureShort>() +
        // HighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PressureShort>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( HydraulicOilPressureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HydraulicOilPressureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullUp = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullDown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InputGain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.Gain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.Offset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureBipolar>( unpacker );
        data.SensorMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.SensorMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.LowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.HighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const HydraulicOilPressureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilPressureData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.PowerIs12V";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullUp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.EnablePullUp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullDown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.EnablePullDown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputGain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.InputGain";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Gain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.Gain";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Offset );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.Offset";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.SensorMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.SensorMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LowLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.LowLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:HydraulicOilPressure.HighLimit";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilLevelDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
        // PowerIs12V
        1 +
        // EnablePullUp
        1 +
        // EnablePullDown
        1 +
        // InputGain
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( BearingOilLevelData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BearingOilLevelDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullUp = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullDown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InputGain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const BearingOilLevelData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilLevelData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilLevel.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilLevel.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilLevel.PowerIs12V";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullUp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilLevel.EnablePullUp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullDown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilLevel.EnablePullDown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputGain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilLevel.InputGain";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilTemperatureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
        // PowerIs12V
        1 +
        // EnablePullUp
        1 +
        // EnablePullDown
        1 +
        // InputGain
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>() +
        // Gain
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
        // Offset
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolar>() +
        // SensorMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // SensorMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>() +
        // HighLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::TemperatureBipolarShortish>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( BearingOilTemperatureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BearingOilTemperatureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullUp = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullDown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InputGain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        data.Gain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.Offset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolar>( unpacker );
        data.SensorMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.SensorMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.HighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const BearingOilTemperatureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilTemperatureData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.PowerIs12V";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullUp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.EnablePullUp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullDown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.EnablePullDown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputGain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.InputGain";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Gain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.Gain";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Offset );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.Offset";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.SensorMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SensorMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.SensorMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilTemperature.HighLimit";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilPressureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
        // PowerIs12V
        1 +
        // EnablePullUp
        1 +
        // EnablePullDown
        1 +
        // InputGain
        HamJet::Types::Width<HamJet::Types::HJTypes::Gain>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( BearingOilPressureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BearingOilPressureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullUp = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EnablePullDown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.InputGain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Gain>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const BearingOilPressureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilPressureData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilPressure.SignalType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Input );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilPressure.Input";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilPressure.PowerIs12V";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullUp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilPressure.EnablePullUp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EnablePullDown );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilPressure.EnablePullDown";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputGain );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetOilStatus:BearingOilPressure.InputGain";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Hydraulic Oil Level
        bitCount += _OptionMetadataBitCount;
        if ( HydraulicOilLevelIsFitted )
        {
            bitCount += HydraulicOilLevelDataBitCount();
        }
        // Hydraulic Oil Temperature
        bitCount += _OptionMetadataBitCount;
        if ( HydraulicOilTemperatureIsFitted )
        {
            bitCount += HydraulicOilTemperatureDataBitCount();
        }
        // Hydraulic Oil Pressure
        bitCount += _OptionMetadataBitCount;
        if ( HydraulicOilPressureIsFitted )
        {
            bitCount += HydraulicOilPressureDataBitCount();
        }
        // Bearing Oil Level
        bitCount += _OptionMetadataBitCount;
        if ( BearingOilLevelIsFitted )
        {
            bitCount += BearingOilLevelDataBitCount();
        }
        // Bearing Oil Temperature
        bitCount += _OptionMetadataBitCount;
        if ( BearingOilTemperatureIsFitted )
        {
            bitCount += BearingOilTemperatureDataBitCount();
        }
        // Bearing Oil Pressure
        bitCount += _OptionMetadataBitCount;
        if ( BearingOilPressureIsFitted )
        {
            bitCount += BearingOilPressureDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Hydraulic Oil Level
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            HydraulicOilLevelIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( HydraulicOilLevelIsFitted )
            {
                result = UnpackData( HydraulicOilLevel, unpacker );
            }
        }
        // Hydraulic Oil Temperature
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            HydraulicOilTemperatureIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( HydraulicOilTemperatureIsFitted )
            {
                result = UnpackData( HydraulicOilTemperature, unpacker );
            }
        }
        // Hydraulic Oil Pressure
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            HydraulicOilPressureIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( HydraulicOilPressureIsFitted )
            {
                result = UnpackData( HydraulicOilPressure, unpacker );
            }
        }
        // Bearing Oil Level
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            BearingOilLevelIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( BearingOilLevelIsFitted )
            {
                result = UnpackData( BearingOilLevel, unpacker );
            }
        }
        // Bearing Oil Temperature
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            BearingOilTemperatureIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( BearingOilTemperatureIsFitted )
            {
                result = UnpackData( BearingOilTemperature, unpacker );
            }
        }
        // Bearing Oil Pressure
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            BearingOilPressureIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( BearingOilPressureIsFitted )
            {
                result = UnpackData( BearingOilPressure, unpacker );
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::IsValid()
    {
        bool isValid = true;
        // Hydraulic Oil Level
        if ( HydraulicOilLevelIsFitted && isValid )
        {
            isValid = HydraulicOilLevel.IsValid();
        }
        // Hydraulic Oil Temperature
        if ( HydraulicOilTemperatureIsFitted && isValid )
        {
            isValid = HydraulicOilTemperature.IsValid();
        }
        // Hydraulic Oil Pressure
        if ( HydraulicOilPressureIsFitted && isValid )
        {
            isValid = HydraulicOilPressure.IsValid();
        }
        // Bearing Oil Level
        if ( BearingOilLevelIsFitted && isValid )
        {
            isValid = BearingOilLevel.IsValid();
        }
        // Bearing Oil Temperature
        if ( BearingOilTemperatureIsFitted && isValid )
        {
            isValid = BearingOilTemperature.IsValid();
        }
        // Bearing Oil Pressure
        if ( BearingOilPressureIsFitted && isValid )
        {
            isValid = BearingOilPressure.IsValid();
        }
        return isValid;
    }
    /// End of Jet Oil Status Section


    /// Jet Shaft Speed Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::ShaftSpeedInputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // FeatureCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>() +
        // PowerIs12V
        1;
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::UnpackData( ShaftSpeedInputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ShaftSpeedInputDataBitCount() )
        {
            return false;
        }
        data.FeatureCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        data.PowerIs12V = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::PackData( const ShaftSpeedInputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::ShaftSpeedInputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FeatureCount );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetShaftSpeed:ShaftSpeedInput.FeatureCount";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PowerIs12V );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: JetShaftSpeed:ShaftSpeedInput.PowerIs12V";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Shaft Speed Input
        bitCount += _OptionMetadataBitCount;
        if ( ShaftSpeedInputIsFitted )
        {
            bitCount += ShaftSpeedInputDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Shaft Speed Input
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ShaftSpeedInputIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ShaftSpeedInputIsFitted )
            {
                result = UnpackData( ShaftSpeedInput, unpacker );
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::IsValid()
    {
        bool isValid = true;
        // Shaft Speed Input
        if ( ShaftSpeedInputIsFitted && isValid )
        {
            isValid = ShaftSpeedInput.IsValid();
        }
        return isValid;
    }
    /// End of Jet Shaft Speed Section


    uint32_t CCUControlNodeRecord::ParametersSection::PropulsionLineSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line State Detection
        bitCount += PropulsionLineStateDetectionDataBitCount();
        // Physical Properties
        bitCount += PhysicalPropertiesDataBitCount();
        // Vectored Control
        bitCount += VectoredControlDataBitCount();
        // Relay
        bitCount += RelayDataBitCount();
        // System
        bitCount += System.SectionBitCount();
        // Engine Interface
        bitCount += EngineInterface.SectionBitCount();
        // Gearbox Interface
        bitCount += GearboxInterface.SectionBitCount();
        // Emergency Disengage
        bitCount += EmergencyDisengage.SectionBitCount();
        // Jet Characteristics
        bitCount += JetCharacteristics.SectionBitCount();
        // Jet Axis Controller
        bitCount += JetAxisController.SectionBitCount();
        // Hybrid Propulsion
        bitCount += HybridPropulsion.SectionBitCount();
        // Jet Oil Status
        bitCount += JetOilStatus.SectionBitCount();
        // Jet Shaft Speed
        bitCount += JetShaftSpeed.SectionBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Line State Detection
        if ( result )
        {
            result = UnpackData( PropulsionLineStateDetection, unpacker );
        }
        // Physical Properties
        if ( result )
        {
            result = UnpackData( PhysicalProperties, unpacker );
        }
        // Vectored Control
        if ( result )
        {
            result = UnpackData( VectoredControl, unpacker );
        }
        // Relay
        if ( result )
        {
            result = UnpackData( Relay, unpacker );
        }
        // System
        if ( result )
        {
            result = System.UnpackSection( unpacker );
        }
        // Engine Interface
        if ( result )
        {
            result = EngineInterface.UnpackSection( unpacker );
        }
        // Gearbox Interface
        if ( result )
        {
            result = GearboxInterface.UnpackSection( unpacker );
        }
        // Emergency Disengage
        if ( result )
        {
            result = EmergencyDisengage.UnpackSection( unpacker );
        }
        // Jet Characteristics
        if ( result )
        {
            result = JetCharacteristics.UnpackSection( unpacker );
        }
        // Jet Axis Controller
        if ( result )
        {
            result = JetAxisController.UnpackSection( unpacker );
        }
        // Hybrid Propulsion
        if ( result )
        {
            result = HybridPropulsion.UnpackSection( unpacker );
        }
        // Jet Oil Status
        if ( result )
        {
            result = JetOilStatus.UnpackSection( unpacker );
        }
        // Jet Shaft Speed
        if ( result )
        {
            result = JetShaftSpeed.UnpackSection( unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::PropulsionLineSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line State Detection
        if ( isValid )
        {
            isValid = PropulsionLineStateDetection.IsValid();
        }
        // Physical Properties
        if ( isValid )
        {
            isValid = PhysicalProperties.IsValid();
        }
        // Vectored Control
        if ( isValid )
        {
            isValid = VectoredControl.IsValid();
        }
        // Relay
        if ( isValid )
        {
            isValid = Relay.IsValid();
        }
        // System
        if ( isValid )
        {
            isValid = System.IsValid();
        }
        // Engine Interface
        if ( isValid )
        {
            isValid = EngineInterface.IsValid();
        }
        // Gearbox Interface
        if ( isValid )
        {
            isValid = GearboxInterface.IsValid();
        }
        // Emergency Disengage
        if ( isValid )
        {
            isValid = EmergencyDisengage.IsValid();
        }
        // Jet Characteristics
        if ( isValid )
        {
            isValid = JetCharacteristics.IsValid();
        }
        // Jet Axis Controller
        if ( isValid )
        {
            isValid = JetAxisController.IsValid();
        }
        // Hybrid Propulsion
        if ( isValid )
        {
            isValid = HybridPropulsion.IsValid();
        }
        // Jet Oil Status
        if ( isValid )
        {
            isValid = JetOilStatus.IsValid();
        }
        // Jet Shaft Speed
        if ( isValid )
        {
            isValid = JetShaftSpeed.IsValid();
        }
        return isValid;
    }
    /// End of Propulsion Line Section


    uint32_t CCUControlNodeRecord::ParametersSection::SectionBitCount() const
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
        // Propulsion Line
        bitCount += PropulsionLine.SectionBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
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
        // Propulsion Line
        if ( result )
        {
            result = PropulsionLine.UnpackSection( unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ParametersSection::IsValid()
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
        // Propulsion Line
        if ( isValid )
        {
            isValid = PropulsionLine.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t CCUControlNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool CCUControlNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t CCUControlNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool CCUControlNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void CCUControlNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ContextSection::IsValid()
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


    /// Expected Units Section


    uint32_t CCUControlNodeRecord::ExpectedUnitsSection::UnitDataBitCount() const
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
    bool CCUControlNodeRecord::ExpectedUnitsSection::UnpackData( UnitData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < UnitDataBitCount() )
        {
            return false;
        }
        data.UnitType = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::UnitType>( unpacker );
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.SystemContext = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::SystemContext>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ExpectedUnitsSection::PackData( const UnitData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ExpectedUnitsSection::UnitData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExpectedUnits:Unit.UnitType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExpectedUnits:Unit.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SystemContext );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExpectedUnits:Unit.SystemContext";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ExpectedUnitsSection::UnitExtendedDataBitCount() const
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
    bool CCUControlNodeRecord::ExpectedUnitsSection::UnpackData( UnitExtendedData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < UnitExtendedDataBitCount() )
        {
            return false;
        }
        data.UnitType = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::UnitType>( unpacker );
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.SystemContext = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::SystemContext>( unpacker );
        return true;
    }
    void CCUControlNodeRecord::ExpectedUnitsSection::PackData( const UnitExtendedData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ExpectedUnitsSection::UnitExtendedData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExpectedUnits:UnitExtended.UnitType";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExpectedUnits:UnitExtended.UnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SystemContext );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ExpectedUnits:UnitExtended.SystemContext";
            }
        }
        return isValid;
    }
    uint32_t CCUControlNodeRecord::ExpectedUnitsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Unit
        bitCount += UnitCountWidth;
        for (uint32_t i=0; i < UnitCount; i++)
        {
            bitCount += UnitDataBitCount();
        }
        // Unit Extended
        bitCount += UnitExtendedCountWidth;
        for (uint32_t i=0; i < UnitExtendedCount; i++)
        {
            bitCount += UnitExtendedDataBitCount();
        }
        return bitCount;
    }
    bool CCUControlNodeRecord::ExpectedUnitsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Unit
        if ( result )
        {
            result = (unpacker.RemainingBits() >= UnitCountWidth);
            UnitCount = result ? HamJet::Types::UnpackFrom<uint8_t, UnitCountWidth>( unpacker ) : 0;
            if ( UnitCount > MaximumUnitCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < UnitCount && result; i++)
                {
                    result = UnpackData( Unit[i], unpacker );
                }
            }
        }
        // Unit Extended
        if ( result )
        {
            result = (unpacker.RemainingBits() >= UnitExtendedCountWidth);
            UnitExtendedCount = result ? HamJet::Types::UnpackFrom<uint8_t, UnitExtendedCountWidth>( unpacker ) : 0;
            if ( UnitExtendedCount > MaximumUnitExtendedCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < UnitExtendedCount && result; i++)
                {
                    result = UnpackData( UnitExtended[i], unpacker );
                }
            }
        }
        return result;
    }
    void CCUControlNodeRecord::ExpectedUnitsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool CCUControlNodeRecord::ExpectedUnitsSection::IsValid()
    {
        bool isValid = true;
        // Unit
        if ( ( UnitCount > MaximumUnitCount ) && isValid)
        {
            // Data specifies more than the maximum count of Unit
            isValid = false;
            pInvalidContentDescription = "Invalid: ExpectedUnits:UnitCount";
        }
        else
        {
            for( uint32_t i=0; ( i < UnitCount ) && isValid; i++ )
            {
                isValid = Unit[i].IsValid();
            }
        }
        // Unit Extended
        if ( ( UnitExtendedCount > MaximumUnitExtendedCount ) && isValid)
        {
            // Data specifies more than the maximum count of Unit Extended
            isValid = false;
            pInvalidContentDescription = "Invalid: ExpectedUnits:UnitExtendedCount";
        }
        else
        {
            for( uint32_t i=0; ( i < UnitExtendedCount ) && isValid; i++ )
            {
                isValid = UnitExtended[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of Expected Units Section


}
// namespace AVX3


