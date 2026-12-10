/// Node Record for a PCUPropulsionLine Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/PCUPropulsionLineNodeRecord.cpp Definitions/PCUPropulsionLineNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/PCUPropulsionLineNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* PCUPropulsionLineNodeRecord::pInvalidContentDescription;
    uint32_t PCUPropulsionLineNodeRecord::EncodedSize() const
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
    bool PCUPropulsionLineNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t PCUPropulsionLineNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool PCUPropulsionLineNodeRecord::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::VesselSection::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::BindingSection::JetControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SteeringBearingUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // ReverseHydraulicUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( JetControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetControllerDataBitCount() )
        {
            return false;
        }
        data.SteeringBearingUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.ReverseHydraulicUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const JetControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::JetControllerData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::LocalControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( LocalControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const LocalControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::LocalControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:LocalController.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::IOExpanderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( IOExpanderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IOExpanderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const IOExpanderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::IOExpanderData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:IOExpander.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::DirectPropulsionControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( DirectPropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DirectPropulsionControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const DirectPropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::DirectPropulsionControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:DirectPropulsionController.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::AdvancedControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::AdvancedControllerData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::ElectricMachineInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // IsOnLocalPropulsionLineBus
        1;
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ElectricMachineInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.IsOnLocalPropulsionLineBus = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::ElectricMachineInterfaceData::IsValid()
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsOnLocalPropulsionLineBus );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:ElectricMachineInterface.IsOnLocalPropulsionLineBus";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::ExternalHybridControlInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackData( ExternalHybridControlInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ExternalHybridControlInterfaceDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackData( const ExternalHybridControlInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::ExternalHybridControlInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:ExternalHybridControlInterface.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Jet Controller
        bitCount += _OptionMetadataBitCount;
        if ( JetControllerIsFitted )
        {
            bitCount += JetControllerDataBitCount();
        }
        // Remote Controller
        bitCount += RemoteControllerCountWidth;
        for (uint32_t i=0; i < RemoteControllerCount; i++)
        {
            bitCount += RemoteControllerDataBitCount();
        }
        // Local Controller
        bitCount += _OptionMetadataBitCount;
        if ( LocalControllerIsFitted )
        {
            bitCount += LocalControllerDataBitCount();
        }
        // IO Expander
        bitCount += _OptionMetadataBitCount;
        if ( IOExpanderIsFitted )
        {
            bitCount += IOExpanderDataBitCount();
        }
        // Direct Propulsion Controller
        bitCount += DirectPropulsionControllerCountWidth;
        for (uint32_t i=0; i < DirectPropulsionControllerCount; i++)
        {
            bitCount += DirectPropulsionControllerDataBitCount();
        }
        // Advanced Controller
        bitCount += AdvancedControllerCountWidth;
        for (uint32_t i=0; i < AdvancedControllerCount; i++)
        {
            bitCount += AdvancedControllerDataBitCount();
        }
        // Electric Machine Interface
        bitCount += _OptionMetadataBitCount;
        if ( ElectricMachineInterfaceIsFitted )
        {
            bitCount += ElectricMachineInterfaceDataBitCount();
        }
        // External Hybrid Control Interface
        bitCount += _OptionMetadataBitCount;
        if ( ExternalHybridControlInterfaceIsFitted )
        {
            bitCount += ExternalHybridControlInterfaceDataBitCount();
        }
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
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
        // Local Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            LocalControllerIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( LocalControllerIsFitted )
            {
                result = UnpackData( LocalController, unpacker );
            }
        }
        // IO Expander
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            IOExpanderIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( IOExpanderIsFitted )
            {
                result = UnpackData( IOExpander, unpacker );
            }
        }
        // Direct Propulsion Controller
        if ( result )
        {
            result = (unpacker.RemainingBits() >= DirectPropulsionControllerCountWidth);
            DirectPropulsionControllerCount = result ? HamJet::Types::UnpackFrom<uint8_t, DirectPropulsionControllerCountWidth>( unpacker ) : 0;
            if ( DirectPropulsionControllerCount > MaximumDirectPropulsionControllerCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < DirectPropulsionControllerCount && result; i++)
                {
                    result = UnpackData( DirectPropulsionController[i], unpacker );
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
        // External Hybrid Control Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ExternalHybridControlInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ExternalHybridControlInterfaceIsFitted )
            {
                result = UnpackData( ExternalHybridControlInterface, unpacker );
            }
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Jet Controller
        if ( JetControllerIsFitted && isValid )
        {
            isValid = JetController.IsValid();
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
        // Local Controller
        if ( LocalControllerIsFitted && isValid )
        {
            isValid = LocalController.IsValid();
        }
        // IO Expander
        if ( IOExpanderIsFitted && isValid )
        {
            isValid = IOExpander.IsValid();
        }
        // Direct Propulsion Controller
        if ( ( DirectPropulsionControllerCount > MaximumDirectPropulsionControllerCount ) && isValid)
        {
            // Data specifies more than the maximum count of Direct Propulsion Controller
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:DirectPropulsionControllerCount";
        }
        else
        {
            for( uint32_t i=0; ( i < DirectPropulsionControllerCount ) && isValid; i++ )
            {
                isValid = DirectPropulsionController[i].IsValid();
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
        // Electric Machine Interface
        if ( ElectricMachineInterfaceIsFitted && isValid )
        {
            isValid = ElectricMachineInterface.IsValid();
        }
        // External Hybrid Control Interface
        if ( ExternalHybridControlInterfaceIsFitted && isValid )
        {
            isValid = ExternalHybridControlInterface.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t PCUPropulsionLineNodeRecord::ConfigurationSection::OverrideInterfaceDataBitCount() const
    {
        // Empty
        return 0;
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::UnpackData( OverrideInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < OverrideInterfaceDataBitCount() )
        {
            return false;
        }
        return true;
    }
    void PCUPropulsionLineNodeRecord::ConfigurationSection::PackData( const OverrideInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::OverrideInterfaceData::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ConfigurationSection::GearboxInterfaceDataBitCount() const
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
        // DriveFeedbackInputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // DriveFeedbackActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // NeutralSolenoidOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // NeutralSolenoidActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // NeutralSolenoidPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // NeutralFeedbackInputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // NeutralFeedbackActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // BackflushSolenoidOutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // BackflushSolenoidActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // BackflushSolenoidPulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // BackflushFeedbackInputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // BackflushFeedbackActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // ShiftInhibit1InputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // ShiftInhibit1ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // ShiftInhibit2InputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // ShiftInhibit2ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::UnpackData( GearboxInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
        data.DriveFeedbackInputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.DriveFeedbackActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.NeutralSolenoidOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.NeutralSolenoidActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.NeutralSolenoidPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.NeutralFeedbackInputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.NeutralFeedbackActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.BackflushSolenoidOutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.BackflushSolenoidActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.BackflushSolenoidPulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.BackflushFeedbackInputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.BackflushFeedbackActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.ShiftInhibit1InputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.ShiftInhibit1ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.ShiftInhibit2InputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.ShiftInhibit2ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ConfigurationSection::PackData( const GearboxInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::GearboxInterfaceData::IsValid()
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
            isValid = HamJet::Types::IsValid( DriveFeedbackInputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.DriveFeedbackInputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DriveFeedbackActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.DriveFeedbackActiveState";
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
            isValid = HamJet::Types::IsValid( NeutralFeedbackInputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.NeutralFeedbackInputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralFeedbackActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.NeutralFeedbackActiveState";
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
            isValid = HamJet::Types::IsValid( BackflushFeedbackInputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.BackflushFeedbackInputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BackflushFeedbackActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.BackflushFeedbackActiveState";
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShiftInhibit2InputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.ShiftInhibit2InputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShiftInhibit2ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:GearboxInterface.ShiftInhibit2ActiveState";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ConfigurationSection::EngineInterfaceDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::UnpackData( EngineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ConfigurationSection::PackData( const EngineInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::EngineInterfaceData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // HydraulicPowerDetectionMethod
        HamJet::Types::Width<HamJet::Types::HJTypes::HydraulicPowerDetectionMethod>() +
        // RolloverStateInputIsFitted
        1 +
        // EngineDisengageInputIsFitted
        1 +
        // ThrustVectorControlMethodIsEnabled
        1 +
        // JetRole
        HamJet::Types::Width<HamJet::Types::HJTypes::JetRole>() +
        // PropulsionType
        HamJet::Types::Width<HamJet::Types::HJTypes::VesselPropulsionType>() +
        // AllowHybridModeTransitionsAtSpeed
        1 +
        // AllowShaftEngagementControlInGeneration
        1 +
        // AllowTransitionsBetweenGenerationAndElectric
        1 +
        // GenerationPowerControlIsFitted
        1 +
        // EngineIsFitted
        1 +
        // GearboxIsFitted
        1 +
        // ShaftEngagementControlIsFitted
        1 +
        // GearboxBackflushIsFitted
        1 +
        // ElectricMachineCoupling
        HamJet::Types::Width<HamJet::Types::HJTypes::ElectricMachineCoupling>() +
        // ShaftBrakeConfiguration
        HamJet::Types::Width<HamJet::Types::HJTypes::ShaftBrakeConfiguration>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.HydraulicPowerDetectionMethod = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HydraulicPowerDetectionMethod>( unpacker );
        data.RolloverStateInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EngineDisengageInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ThrustVectorControlMethodIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        data.AllowHybridModeTransitionsAtSpeed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowShaftEngagementControlInGeneration = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AllowTransitionsBetweenGenerationAndElectric = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GenerationPowerControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.EngineIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GearboxIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GearboxBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ElectricMachineCoupling = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricMachineCoupling>( unpacker );
        data.ShaftBrakeConfiguration = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ShaftBrakeConfiguration>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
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
            isValid = HamJet::Types::IsValid( RolloverStateInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.RolloverStateInputIsFitted";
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
            isValid = HamJet::Types::IsValid( ThrustVectorControlMethodIsEnabled );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ThrustVectorControlMethodIsEnabled";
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.EngineIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.GearboxIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftEngagementControlIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ShaftEngagementControlIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxBackflushIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.GearboxBackflushIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ElectricMachineCoupling );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ElectricMachineCoupling";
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
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Override Interface
        bitCount += _OptionMetadataBitCount;
        if ( OverrideInterfaceIsFitted )
        {
            bitCount += OverrideInterfaceDataBitCount();
        }
        // Gearbox Interface
        bitCount += GearboxInterfaceDataBitCount();
        // Engine Interface
        bitCount += EngineInterfaceDataBitCount();
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Override Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            OverrideInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( OverrideInterfaceIsFitted )
            {
                result = UnpackData( OverrideInterface, unpacker );
            }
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
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        // Override Interface
        if ( OverrideInterfaceIsFitted && isValid )
        {
            isValid = OverrideInterface.IsValid();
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
        // Local
        if ( isValid )
        {
            isValid = Local.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Parameters Section


    /// Propulsion Line Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PropulsionLineStateDetectionDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( PropulsionLineStateDetectionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const PropulsionLineStateDetectionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PropulsionLineStateDetectionData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PhysicalPropertiesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // WaterDensity
        HamJet::Types::Width<HamJet::Types::HJTypes::Density>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( PhysicalPropertiesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PhysicalPropertiesDataBitCount() )
        {
            return false;
        }
        data.WaterDensity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Density>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const PhysicalPropertiesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PhysicalPropertiesData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::VectoredControlDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( VectoredControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const VectoredControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::VectoredControlData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::RelayDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AuxiliaryRelay1OutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // AuxiliaryRelay1ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // AuxiliaryRelay1PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // AuxiliaryRelay2OutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // AuxiliaryRelay2ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // AuxiliaryRelay2PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // IdleSwitch1OutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // IdleSwitch1ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // IdleSwitch1PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // IdleSwitch2OutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // IdleSwitch2ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // IdleSwitch2PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( RelayData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RelayDataBitCount() )
        {
            return false;
        }
        data.AuxiliaryRelay1OutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.AuxiliaryRelay1ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.AuxiliaryRelay1PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.AuxiliaryRelay2OutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.AuxiliaryRelay2ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.AuxiliaryRelay2PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.IdleSwitch1OutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.IdleSwitch1ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.IdleSwitch1PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.IdleSwitch2OutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.IdleSwitch2ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.IdleSwitch2PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const RelayData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::RelayData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryRelay1OutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.AuxiliaryRelay1OutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryRelay1ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.AuxiliaryRelay1ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryRelay1PulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.AuxiliaryRelay1PulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryRelay2OutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.AuxiliaryRelay2OutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryRelay2ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.AuxiliaryRelay2ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryRelay2PulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.AuxiliaryRelay2PulseTime";
            }
        }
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitch2OutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.IdleSwitch2OutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitch2ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.IdleSwitch2ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IdleSwitch2PulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:Relay.IdleSwitch2PulseTime";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::ShaftBrakeDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeedThreshold
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // EngagementDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // MonitorDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // NeutralDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( ShaftBrakeData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ShaftBrakeDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeedThreshold = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.EngagementDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.MonitorDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.NeutralDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const ShaftBrakeData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::ShaftBrakeData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ShaftSpeedThreshold );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:ShaftBrake.ShaftSpeedThreshold";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngagementDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:ShaftBrake.EngagementDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MonitorDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:ShaftBrake.MonitorDelay";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NeutralDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:ShaftBrake.NeutralDelay";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::FFSInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // EngineIsShared
        1 +
        // FixedThrottle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // PumpStationThrottleMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>() +
        // ThrottleRampTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( FFSInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FFSInterfaceDataBitCount() )
        {
            return false;
        }
        data.EngineIsShared = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.FixedThrottle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.PumpStationThrottleMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        data.ThrottleRampTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const FFSInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::FFSInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( EngineIsShared );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:FFSInterface.EngineIsShared";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FixedThrottle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:FFSInterface.FixedThrottle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PumpStationThrottleMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:FFSInterface.PumpStationThrottleMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrottleRampTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:FFSInterface.ThrottleRampTime";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::FFSControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // FiFiControlSetThrottleMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageShortish>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( FFSControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < FFSControlDataBitCount() )
        {
            return false;
        }
        data.FiFiControlSetThrottleMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageShortish>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const FFSControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::FFSControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FiFiControlSetThrottleMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:FFSControl.FiFiControlSetThrottleMaximum";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::DirectPropulsionControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // MagnitudeLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::ThrustLong>() +
        // MagnitudeThresholdToFeedbackDemandedAzimuth
        HamJet::Types::Width<HamJet::Types::HJTypes::Signal>() +
        // DPIIdleThrottleJack
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackData( DirectPropulsionControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DirectPropulsionControlDataBitCount() )
        {
            return false;
        }
        data.MagnitudeLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustLong>( unpacker );
        data.MagnitudeThresholdToFeedbackDemandedAzimuth = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Signal>( unpacker );
        data.DPIIdleThrottleJack = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackData( const DirectPropulsionControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::DirectPropulsionControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MagnitudeLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:DirectPropulsionControl.MagnitudeLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MagnitudeThresholdToFeedbackDemandedAzimuth );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:DirectPropulsionControl.MagnitudeThresholdToFeedbackDemandedAzimuth";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DPIIdleThrottleJack );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PropulsionLine:DirectPropulsionControl.DPIIdleThrottleJack";
            }
        }
        return isValid;
    }
    /// System Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::RampTimesDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( RampTimesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const RampTimesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::RampTimesData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::ControlDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( ControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const ControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::ControlData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InterlocksDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ReverseDuctProtectionThrottleLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // ReverseDuctThrottleInhibitIsEnabled
        1;
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( InterlocksData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InterlocksDataBitCount() )
        {
            return false;
        }
        data.ReverseDuctProtectionThrottleLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.ReverseDuctThrottleInhibitIsEnabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const InterlocksData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InterlocksData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InternalCombustionPowertrainDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // IdleRPMDeadband
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( InternalCombustionPowertrainData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InternalCombustionPowertrainDataBitCount() )
        {
            return false;
        }
        data.IdleRPMDeadband = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const InternalCombustionPowertrainData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::InternalCombustionPowertrainData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::GearboxControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AutomaticShaftDisengagementDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxControlDataBitCount() )
        {
            return false;
        }
        data.AutomaticShaftDisengagementDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::GearboxControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutomaticShaftDisengagementDelay );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: System:GearboxControl.AutomaticShaftDisengagementDelay";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::SectionBitCount() const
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
        // Gearbox Control
        bitCount += GearboxControlDataBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::UnpackSection( Unpacker& unpacker )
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
        // Gearbox Control
        if ( result )
        {
            result = UnpackData( GearboxControl, unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SystemSection::IsValid()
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
        // Gearbox Control
        if ( isValid )
        {
            isValid = GearboxControl.IsValid();
        }
        return isValid;
    }
    /// End of System Section


    /// Engine Interface Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::ThrottleOutputDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::UnpackData( ThrottleOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PackData( const ThrottleOutputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::ThrottleOutputData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::RPMSensorDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftFeatureCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::UnpackData( RPMSensorData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RPMSensorDataBitCount() )
        {
            return false;
        }
        data.ShaftFeatureCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PackData( const RPMSensorData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::RPMSensorData::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::BiasDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // ThrottleInputImpedance
        HamJet::Types::Width<HamJet::Types::HJTypes::ResistanceHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( BiasData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BiasDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.ThrottleInputImpedance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ResistanceHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const BiasData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::BiasData::IsValid()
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
            isValid = HamJet::Types::IsValid( ThrottleInputImpedance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: PrimaryThrottle:Bias.ThrottleInputImpedance";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::VoltageDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( VoltageData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoltageDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const VoltageData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::VoltageData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::CurrentDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( CurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < CurrentDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const CurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::CurrentData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::FrequencyDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( FrequencyData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const FrequencyData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::FrequencyData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PWMDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackData( PWMData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackData( const PWMData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PWMData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::SectionBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::UnpackSection( Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PrimaryThrottleSection::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::BiasDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Voltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // ThrottleInputImpedance
        HamJet::Types::Width<HamJet::Types::HJTypes::ResistanceHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( BiasData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BiasDataBitCount() )
        {
            return false;
        }
        data.Voltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.ThrottleInputImpedance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ResistanceHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const BiasData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::BiasData::IsValid()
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
            isValid = HamJet::Types::IsValid( ThrottleInputImpedance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: SecondaryThrottle:Bias.ThrottleInputImpedance";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::VoltageDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( VoltageData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoltageDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const VoltageData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::VoltageData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::CurrentDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Minimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // Maximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( CurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < CurrentDataBitCount() )
        {
            return false;
        }
        data.Minimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.Maximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const CurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::CurrentData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::FrequencyDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( FrequencyData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const FrequencyData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::FrequencyData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PWMDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackData( PWMData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackData( const PWMData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PWMData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::SectionBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::UnpackSection( Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SecondaryThrottleSection::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::SectionBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::UnpackSection( Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EngineInterfaceSection::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::GearboxControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GearChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxControlDataBitCount() )
        {
            return false;
        }
        data.GearChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::GearboxControlData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearChangeWaitTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:GearboxControl.GearChangeWaitTime";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::LimitsDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( LimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const LimitsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::LimitsData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::OutputMonitorDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( OutputMonitorData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const OutputMonitorData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::OutputMonitorData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::ControlAvailabilityWhileEngineInLocalDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( ControlAvailabilityWhileEngineInLocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const ControlAvailabilityWhileEngineInLocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::ControlAvailabilityWhileEngineInLocalData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::RatiosDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DriveRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>() +
        // BackflushRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>() +
        // AuxiliaryClutchRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>() +
        // DriveHighRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( RatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RatiosDataBitCount() )
        {
            return false;
        }
        data.DriveRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.BackflushRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.AuxiliaryClutchRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        data.DriveHighRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const RatiosData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::RatiosData::IsValid()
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
            isValid = HamJet::Types::IsValid( AuxiliaryClutchRatio );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:Ratios.AuxiliaryClutchRatio";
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::AuxiliaryClutchDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // MinimumPTIEngageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumPTIEngageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // PTIEngageRPMTolerance
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MinimumPTIDisengageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // MaximumPTIDisengageRPM
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // PTIDisengageRPMTolerance
        HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
        // InhibitDurationAfterMainClutchEngagement
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackData( AuxiliaryClutchData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AuxiliaryClutchDataBitCount() )
        {
            return false;
        }
        data.MinimumPTIEngageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumPTIEngageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.PTIEngageRPMTolerance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MinimumPTIDisengageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.MaximumPTIDisengageRPM = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.PTIDisengageRPMTolerance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker );
        data.InhibitDurationAfterMainClutchEngagement = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackData( const AuxiliaryClutchData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::AuxiliaryClutchData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumPTIEngageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.MinimumPTIEngageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumPTIEngageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.MaximumPTIEngageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PTIEngageRPMTolerance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.PTIEngageRPMTolerance";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MinimumPTIDisengageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.MinimumPTIDisengageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumPTIDisengageRPM );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.MaximumPTIDisengageRPM";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PTIDisengageRPMTolerance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.PTIDisengageRPMTolerance";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InhibitDurationAfterMainClutchEngagement );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: GearboxInterface:AuxiliaryClutch.InhibitDurationAfterMainClutchEngagement";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Gearbox Control
        bitCount += GearboxControlDataBitCount();
        // Limits
        bitCount += LimitsDataBitCount();
        // Output Monitor
        bitCount += OutputMonitorDataBitCount();
        // Control Availability While Engine In Local
        bitCount += ControlAvailabilityWhileEngineInLocalDataBitCount();
        // Ratios
        bitCount += RatiosDataBitCount();
        // Auxiliary Clutch
        bitCount += AuxiliaryClutchDataBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Gearbox Control
        if ( result )
        {
            result = UnpackData( GearboxControl, unpacker );
        }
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
        // Auxiliary Clutch
        if ( result )
        {
            result = UnpackData( AuxiliaryClutch, unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::GearboxInterfaceSection::IsValid()
    {
        bool isValid = true;
        // Gearbox Control
        if ( isValid )
        {
            isValid = GearboxControl.IsValid();
        }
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
        // Auxiliary Clutch
        if ( isValid )
        {
            isValid = AuxiliaryClutch.IsValid();
        }
        return isValid;
    }
    /// End of Gearbox Interface Section


    /// Emergency Disengage Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::SignalTypesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // RolloverStateInputSignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::TriggeringType>() +
        // EngineDisengageInputSignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::TriggeringType>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::UnpackData( SignalTypesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SignalTypesDataBitCount() )
        {
            return false;
        }
        data.RolloverStateInputSignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TriggeringType>( unpacker );
        data.EngineDisengageInputSignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TriggeringType>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::PackData( const SignalTypesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::SignalTypesData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RolloverStateInputSignalType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: EmergencyDisengage:SignalTypes.RolloverStateInputSignalType";
            }
        }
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::DelaysDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // NeutralDelay
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::UnpackData( DelaysData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DelaysDataBitCount() )
        {
            return false;
        }
        data.NeutralDelay = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::PackData( const DelaysData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::DelaysData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Signal Types
        bitCount += SignalTypesDataBitCount();
        // Delays
        bitCount += DelaysDataBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::UnpackSection( Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::EmergencyDisengageSection::IsValid()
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


    /// IO Expander Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::DigitalIODataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ID
        4 +
        // OutputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // InputFunction
        HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
        // ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::UnpackData( DigitalIOData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DigitalIODataBitCount() )
        {
            return false;
        }
        data.ID = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
        data.OutputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.InputFunction = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker );
        data.ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::PackData( const DigitalIOData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::DigitalIOData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ID );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:DigitalIO.ID";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OutputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:DigitalIO.OutputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InputFunction );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:DigitalIO.InputFunction";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:DigitalIO.ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:DigitalIO.PulseTime";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::RelayOutputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Function
        HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
        // ActiveState
        HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
        // PulseTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>() +
        // ID
        4;
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::UnpackData( RelayOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RelayOutputDataBitCount() )
        {
            return false;
        }
        data.Function = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker );
        data.ActiveState = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker );
        data.PulseTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker );
        data.ID = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::PackData( const RelayOutputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::RelayOutputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Function );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:RelayOutput.Function";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ActiveState );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:RelayOutput.ActiveState";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PulseTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:RelayOutput.PulseTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ID );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:RelayOutput.ID";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::AnalogInputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Function
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogInputFunction>() +
        // ID
        4;
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::UnpackData( AnalogInputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AnalogInputDataBitCount() )
        {
            return false;
        }
        data.Function = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogInputFunction>( unpacker );
        data.ID = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::PackData( const AnalogInputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::AnalogInputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Function );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:AnalogInput.Function";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ID );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:AnalogInput.ID";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::AnalogOutputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Function
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogOutputFunction>() +
        // ID
        4;
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::UnpackData( AnalogOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AnalogOutputDataBitCount() )
        {
            return false;
        }
        data.Function = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogOutputFunction>( unpacker );
        data.ID = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::PackData( const AnalogOutputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::AnalogOutputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Function );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:AnalogOutput.Function";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ID );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: IOExpander:AnalogOutput.ID";
            }
        }
        return isValid;
    }
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Digital IO
        bitCount += DigitalIOCountWidth;
        for (uint32_t i=0; i < DigitalIOCount; i++)
        {
            bitCount += DigitalIODataBitCount();
        }
        // Relay Output
        bitCount += RelayOutputCountWidth;
        for (uint32_t i=0; i < RelayOutputCount; i++)
        {
            bitCount += RelayOutputDataBitCount();
        }
        // Analog Input
        bitCount += AnalogInputCountWidth;
        for (uint32_t i=0; i < AnalogInputCount; i++)
        {
            bitCount += AnalogInputDataBitCount();
        }
        // Analog Output
        bitCount += AnalogOutputCountWidth;
        for (uint32_t i=0; i < AnalogOutputCount; i++)
        {
            bitCount += AnalogOutputDataBitCount();
        }
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Digital IO
        if ( result )
        {
            result = (unpacker.RemainingBits() >= DigitalIOCountWidth);
            DigitalIOCount = result ? HamJet::Types::UnpackFrom<uint8_t, DigitalIOCountWidth>( unpacker ) : 0;
            if ( DigitalIOCount > MaximumDigitalIOCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < DigitalIOCount && result; i++)
                {
                    result = UnpackData( DigitalIO[i], unpacker );
                }
            }
        }
        // Relay Output
        if ( result )
        {
            result = (unpacker.RemainingBits() >= RelayOutputCountWidth);
            RelayOutputCount = result ? HamJet::Types::UnpackFrom<uint8_t, RelayOutputCountWidth>( unpacker ) : 0;
            if ( RelayOutputCount > MaximumRelayOutputCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < RelayOutputCount && result; i++)
                {
                    result = UnpackData( RelayOutput[i], unpacker );
                }
            }
        }
        // Analog Input
        if ( result )
        {
            result = (unpacker.RemainingBits() >= AnalogInputCountWidth);
            AnalogInputCount = result ? HamJet::Types::UnpackFrom<uint8_t, AnalogInputCountWidth>( unpacker ) : 0;
            if ( AnalogInputCount > MaximumAnalogInputCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < AnalogInputCount && result; i++)
                {
                    result = UnpackData( AnalogInput[i], unpacker );
                }
            }
        }
        // Analog Output
        if ( result )
        {
            result = (unpacker.RemainingBits() >= AnalogOutputCountWidth);
            AnalogOutputCount = result ? HamJet::Types::UnpackFrom<uint8_t, AnalogOutputCountWidth>( unpacker ) : 0;
            if ( AnalogOutputCount > MaximumAnalogOutputCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < AnalogOutputCount && result; i++)
                {
                    result = UnpackData( AnalogOutput[i], unpacker );
                }
            }
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::IsValid()
    {
        bool isValid = true;
        // Digital IO
        if ( ( DigitalIOCount > MaximumDigitalIOCount ) && isValid)
        {
            // Data specifies more than the maximum count of Digital IO
            isValid = false;
            pInvalidContentDescription = "Invalid: IOExpander:DigitalIOCount";
        }
        else
        {
            for( uint32_t i=0; ( i < DigitalIOCount ) && isValid; i++ )
            {
                isValid = DigitalIO[i].IsValid();
            }
        }
        // Relay Output
        if ( ( RelayOutputCount > MaximumRelayOutputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Relay Output
            isValid = false;
            pInvalidContentDescription = "Invalid: IOExpander:RelayOutputCount";
        }
        else
        {
            for( uint32_t i=0; ( i < RelayOutputCount ) && isValid; i++ )
            {
                isValid = RelayOutput[i].IsValid();
            }
        }
        // Analog Input
        if ( ( AnalogInputCount > MaximumAnalogInputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Analog Input
            isValid = false;
            pInvalidContentDescription = "Invalid: IOExpander:AnalogInputCount";
        }
        else
        {
            for( uint32_t i=0; ( i < AnalogInputCount ) && isValid; i++ )
            {
                isValid = AnalogInput[i].IsValid();
            }
        }
        // Analog Output
        if ( ( AnalogOutputCount > MaximumAnalogOutputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Analog Output
            isValid = false;
            pInvalidContentDescription = "Invalid: IOExpander:AnalogOutputCount";
        }
        else
        {
            for( uint32_t i=0; ( i < AnalogOutputCount ) && isValid; i++ )
            {
                isValid = AnalogOutput[i].IsValid();
            }
        }
        return isValid;
    }
    /// End of IO Expander Section


    /// Jet Characteristics Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PerformanceCharacteristicsDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( PerformanceCharacteristicsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const PerformanceCharacteristicsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PerformanceCharacteristicsData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::GeometryDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( GeometryData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const GeometryData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::GeometryData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IterationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SteeringSlope
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioVeryHighBipolarShortish>() +
        // BucketCylinderSlope
        HamJet::Types::Width<HamJet::Types::HJTypes::RatioUltraHighBipolar>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( IterationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IterationDataBitCount() )
        {
            return false;
        }
        data.SteeringSlope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioVeryHighBipolarShortish>( unpacker );
        data.BucketCylinderSlope = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RatioUltraHighBipolar>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const IterationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IterationData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::JetSetupDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DefaultReverseCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>() +
        // DefaultSteeringCurrent
        HamJet::Types::Width<HamJet::Types::HJTypes::Current>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( JetSetupData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < JetSetupDataBitCount() )
        {
            return false;
        }
        data.DefaultReverseCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        data.DefaultSteeringCurrent = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Current>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const JetSetupData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::JetSetupData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SectionBitCount() const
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
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IsValid()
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
        return isValid;
    }
    /// End of Jet Characteristics Section


    /// Hybrid Propulsion Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::RPMLimitsDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( RPMLimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const RPMLimitsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::RPMLimitsData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::EngineStartStopDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( EngineStartStopData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const EngineStartStopData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::EngineStartStopData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::ModeTransitionsDataBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( ModeTransitionsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const ModeTransitionsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::ModeTransitionsData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::GenerationPowerCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // Power
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( GenerationPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GenerationPowerCurveDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.Power = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const GenerationPowerCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::GenerationPowerCurveData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::HighSpeedBoostPowerCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // Power
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( HighSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HighSpeedBoostPowerCurveDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.Power = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const HighSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::HighSpeedBoostPowerCurveData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::AllSpeedBoostPowerCurveDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ShaftSpeed
        HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
        // Power
        HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackData( AllSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AllSpeedBoostPowerCurveDataBitCount() )
        {
            return false;
        }
        data.ShaftSpeed = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker );
        data.Power = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackData( const AllSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::AllSpeedBoostPowerCurveData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::SectionBitCount() const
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
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::UnpackSection( Unpacker& unpacker )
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
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::HybridPropulsionSection::IsValid()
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


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::SectionBitCount() const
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
        // Shaft Brake
        bitCount += ShaftBrakeDataBitCount();
        // FFS Interface
        bitCount += _OptionMetadataBitCount;
        if ( FFSInterfaceIsFitted )
        {
            bitCount += FFSInterfaceDataBitCount();
        }
        // FFS Control
        bitCount += FFSControlDataBitCount();
        // Direct Propulsion Control
        bitCount += _OptionMetadataBitCount;
        if ( DirectPropulsionControlIsFitted )
        {
            bitCount += DirectPropulsionControlDataBitCount();
        }
        // System
        bitCount += System.SectionBitCount();
        // Engine Interface
        bitCount += EngineInterface.SectionBitCount();
        // Gearbox Interface
        bitCount += GearboxInterface.SectionBitCount();
        // Emergency Disengage
        bitCount += EmergencyDisengage.SectionBitCount();
        // IO Expander
        bitCount += _OptionMetadataBitCount;
        if ( IOExpanderIsFitted )
        {
            bitCount += IOExpander.SectionBitCount();
        }
        // Jet Characteristics
        bitCount += JetCharacteristics.SectionBitCount();
        // Hybrid Propulsion
        bitCount += HybridPropulsion.SectionBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::UnpackSection( Unpacker& unpacker )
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
        // Shaft Brake
        if ( result )
        {
            result = UnpackData( ShaftBrake, unpacker );
        }
        // FFS Interface
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            FFSInterfaceIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( FFSInterfaceIsFitted )
            {
                result = UnpackData( FFSInterface, unpacker );
            }
        }
        // FFS Control
        if ( result )
        {
            result = UnpackData( FFSControl, unpacker );
        }
        // Direct Propulsion Control
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            DirectPropulsionControlIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( DirectPropulsionControlIsFitted )
            {
                result = UnpackData( DirectPropulsionControl, unpacker );
            }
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
        // IO Expander
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            IOExpanderIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( IOExpanderIsFitted )
            {
                result = IOExpander.UnpackSection( unpacker );
            }
        }
        // Jet Characteristics
        if ( result )
        {
            result = JetCharacteristics.UnpackSection( unpacker );
        }
        // Hybrid Propulsion
        if ( result )
        {
            result = HybridPropulsion.UnpackSection( unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IsValid()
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
        // Shaft Brake
        if ( isValid )
        {
            isValid = ShaftBrake.IsValid();
        }
        // FFS Interface
        if ( FFSInterfaceIsFitted && isValid )
        {
            isValid = FFSInterface.IsValid();
        }
        // FFS Control
        if ( isValid )
        {
            isValid = FFSControl.IsValid();
        }
        // Direct Propulsion Control
        if ( DirectPropulsionControlIsFitted && isValid )
        {
            isValid = DirectPropulsionControl.IsValid();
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
        // IO Expander
        if ( IOExpanderIsFitted && isValid )
        {
            isValid = IOExpander.IsValid();
        }
        // Jet Characteristics
        if ( isValid )
        {
            isValid = JetCharacteristics.IsValid();
        }
        // Hybrid Propulsion
        if ( isValid )
        {
            isValid = HybridPropulsion.IsValid();
        }
        return isValid;
    }
    /// End of Propulsion Line Section


    uint32_t PCUPropulsionLineNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
        bitCount += PropulsionLine.SectionBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Line
        if ( result )
        {
            result = PropulsionLine.UnpackSection( unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line
        if ( isValid )
        {
            isValid = PropulsionLine.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t PCUPropulsionLineNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void PCUPropulsionLineNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t PCUPropulsionLineNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool PCUPropulsionLineNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void PCUPropulsionLineNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUPropulsionLineNodeRecord::ContextSection::IsValid()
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


