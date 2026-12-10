/// Node Record for a ACUControl Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/ACUControlNodeRecord.cpp Definitions/ACUControlNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/ACUControlNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* ACUControlNodeRecord::pInvalidContentDescription;
    uint32_t ACUControlNodeRecord::EncodedSize() const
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
    bool ACUControlNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t ACUControlNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool ACUControlNodeRecord::IsValid()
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


    uint32_t ACUControlNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool ACUControlNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t ACUControlNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void ACUControlNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::VesselSection::IsValid()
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


    uint32_t ACUControlNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    /// Area Section


    uint32_t ACUControlNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void ACUControlNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Control Station Section


    uint32_t ACUControlNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        return result;
    }
    void ACUControlNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ControlStationSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// End of Control Station Section


    /// Operating Position Section


    uint32_t ACUControlNodeRecord::BindingSection::OperatingPositionSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::OperatingPositionSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::OperatingPositionSection::ContextData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::OperatingPositionSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::OperatingPositionSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        return result;
    }
    void ACUControlNodeRecord::BindingSection::OperatingPositionSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::OperatingPositionSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// End of Operating Position Section


    /// Standard Control Set Section


    uint32_t ACUControlNodeRecord::BindingSection::StandardControlSetSection::ContextDataBitCount() const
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
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void ACUControlNodeRecord::BindingSection::StandardControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::ContextData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::StandardControlSetSection::HelmDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HelmDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::StandardControlSetSection::PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::HelmData::IsValid()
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


    uint32_t ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::ProviderData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surface
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlSurface>() +
        // Target
        HamJet::Types::Width<HamJet::Types::HJTypes::InputTarget>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InputDataBitCount() )
        {
            return false;
        }
        data.Surface = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlSurface>( unpacker );
        data.Target = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputTarget>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::InputData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::SectionBitCount() const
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
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::UnpackSection( Unpacker& unpacker )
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
    void ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::TargetedInputsSection::IsValid()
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


    uint32_t ACUControlNodeRecord::BindingSection::StandardControlSetSection::SectionBitCount() const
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
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void ACUControlNodeRecord::BindingSection::StandardControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::StandardControlSetSection::IsValid()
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


    uint32_t ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextDataBitCount() const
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
    bool ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ContextData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::ProviderData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::UnpackSection( Unpacker& unpacker )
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
    void ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ThreeAxisControlSetSection::IsValid()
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


    uint32_t ACUControlNodeRecord::BindingSection::ExternalControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ExternalControlStationSection::ContextData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::ExternalControlStationSection::ProviderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ProviderDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ExternalControlStationSection::ProviderData::IsValid()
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
    uint32_t ACUControlNodeRecord::BindingSection::ExternalControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Provider
        bitCount += ProviderDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackSection( Unpacker& unpacker )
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
    void ACUControlNodeRecord::BindingSection::ExternalControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::ExternalControlStationSection::IsValid()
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
    /// End of External Control Station Section


    uint32_t ACUControlNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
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
        // External Control Station
        bitCount += ExternalControlStationCountWidth;
        for (uint32_t i=0; i < ExternalControlStationCount; i++)
        {
            bitCount += ExternalControlStation[i].SectionBitCount();
        }
        return bitCount;
    }
    bool ACUControlNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void ACUControlNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::BindingSection::IsValid()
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
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t ACUControlNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // RTCMIsFitted
        1 +
        // GPSType
        HamJet::Types::Width<HamJet::Types::HJTypes::GPSType>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.RTCMIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GPSType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GPSType>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RTCMIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.RTCMIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GPSType );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.GPSType";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void ACUControlNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ConfigurationSection::IsValid()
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


    /// Parameters Section


    uint32_t ACUControlNodeRecord::ParametersSection::AHReferenceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Qw
        HamJet::Types::Width<HamJet::Types::HJTypes::UnityScalarBipolarLong>() +
        // Qx
        HamJet::Types::Width<HamJet::Types::HJTypes::UnityScalarBipolarLong>() +
        // Qy
        HamJet::Types::Width<HamJet::Types::HJTypes::UnityScalarBipolarLong>() +
        // Qz
        HamJet::Types::Width<HamJet::Types::HJTypes::UnityScalarBipolarLong>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( AHReferenceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AHReferenceDataBitCount() )
        {
            return false;
        }
        data.Qw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::UnityScalarBipolarLong>( unpacker );
        data.Qx = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::UnityScalarBipolarLong>( unpacker );
        data.Qy = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::UnityScalarBipolarLong>( unpacker );
        data.Qz = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::UnityScalarBipolarLong>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const AHReferenceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::AHReferenceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Qw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AHReference.Qw";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Qx );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AHReference.Qx";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Qy );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AHReference.Qy";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Qz );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AHReference.Qz";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::GPSAntennaLocationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // OffsetX
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthBipolar>() +
        // OffsetY
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthBipolar>() +
        // OffsetZ
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthBipolar>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( GPSAntennaLocationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GPSAntennaLocationDataBitCount() )
        {
            return false;
        }
        data.OffsetX = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthBipolar>( unpacker );
        data.OffsetY = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthBipolar>( unpacker );
        data.OffsetZ = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthBipolar>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const GPSAntennaLocationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::GPSAntennaLocationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OffsetX );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GPSAntennaLocation.OffsetX";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OffsetY );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GPSAntennaLocation.OffsetY";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OffsetZ );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GPSAntennaLocation.OffsetZ";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::GPSBaudDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GPSBaudRate
        HamJet::Types::Width<HamJet::Types::HJTypes::FrequencyHigh>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( GPSBaudData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GPSBaudDataBitCount() )
        {
            return false;
        }
        data.GPSBaudRate = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FrequencyHigh>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const GPSBaudData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::GPSBaudData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GPSBaudRate );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:GPSBaud.GPSBaudRate";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::MaximumVelocityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // MaximumSurgeVelocity
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>() +
        // InitialMaximumSwayVelocity
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>() +
        // InitialMaximumYawVelocity
        HamJet::Types::Width<HamJet::Types::HJTypes::AngularVelocity>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( MaximumVelocityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < MaximumVelocityDataBitCount() )
        {
            return false;
        }
        data.MaximumSurgeVelocity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        data.InitialMaximumSwayVelocity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        data.InitialMaximumYawVelocity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngularVelocity>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const MaximumVelocityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::MaximumVelocityData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( MaximumSurgeVelocity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:MaximumVelocity.MaximumSurgeVelocity";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumSwayVelocity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:MaximumVelocity.InitialMaximumSwayVelocity";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( InitialMaximumYawVelocity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:MaximumVelocity.InitialMaximumYawVelocity";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::VesselCharacteristicsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // WaterlineLength
        HamJet::Types::Width<HamJet::Types::HJTypes::LengthHigh>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( VesselCharacteristicsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselCharacteristicsDataBitCount() )
        {
            return false;
        }
        data.WaterlineLength = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthHigh>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const VesselCharacteristicsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::VesselCharacteristicsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( WaterlineLength );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselCharacteristics.WaterlineLength";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::AdvancedControlsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ZeroInputDeadband
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalBipolar>() +
        // PositionJumpLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::DistanceSuperHighBipolarLong>() +
        // HeadingJumpLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegrees>() +
        // NetRotationalVelocityLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::AngularVelocityCoarse>() +
        // HDOPLimit
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageLowShort>() +
        // GPSMajorEventRecoveryTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>() +
        // GPSMinorEventRecoveryTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalUltraHigh>() +
        // SendExtendedVesselDynamicsMessages
        1 +
        // ControllerEnvelopeProportion
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // FullThrustSteeringAllocationLimiterMargin
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // LowSpeedModeMaximumVelocity
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>() +
        // HighSpeedModeMinimumVelocity
        HamJet::Types::Width<HamJet::Types::HJTypes::Velocity>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( AdvancedControlsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AdvancedControlsDataBitCount() )
        {
            return false;
        }
        data.ZeroInputDeadband = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalBipolar>( unpacker );
        data.PositionJumpLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DistanceSuperHighBipolarLong>( unpacker );
        data.HeadingJumpLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegrees>( unpacker );
        data.NetRotationalVelocityLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngularVelocityCoarse>( unpacker );
        data.HDOPLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageLowShort>( unpacker );
        data.GPSMajorEventRecoveryTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        data.GPSMinorEventRecoveryTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( unpacker );
        data.SendExtendedVesselDynamicsMessages = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ControllerEnvelopeProportion = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.FullThrustSteeringAllocationLimiterMargin = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.LowSpeedModeMaximumVelocity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        data.HighSpeedModeMinimumVelocity = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Velocity>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const AdvancedControlsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::AdvancedControlsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ZeroInputDeadband );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.ZeroInputDeadband";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionJumpLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.PositionJumpLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HeadingJumpLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.HeadingJumpLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NetRotationalVelocityLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.NetRotationalVelocityLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HDOPLimit );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.HDOPLimit";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GPSMajorEventRecoveryTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.GPSMajorEventRecoveryTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GPSMinorEventRecoveryTime );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.GPSMinorEventRecoveryTime";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SendExtendedVesselDynamicsMessages );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.SendExtendedVesselDynamicsMessages";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControllerEnvelopeProportion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.ControllerEnvelopeProportion";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FullThrustSteeringAllocationLimiterMargin );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.FullThrustSteeringAllocationLimiterMargin";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( LowSpeedModeMaximumVelocity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.LowSpeedModeMaximumVelocity";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( HighSpeedModeMinimumVelocity );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AdvancedControls.HighSpeedModeMinimumVelocity";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::InitialSurgeGainsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PositionKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
        // RateKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
        // RateKi
        HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
        // RateKaw
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( InitialSurgeGainsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InitialSurgeGainsDataBitCount() )
        {
            return false;
        }
        data.PositionKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.RateKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker );
        data.RateKi = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker );
        data.RateKaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const InitialSurgeGainsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::InitialSurgeGainsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSurgeGains.PositionKp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSurgeGains.RateKp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKi );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSurgeGains.RateKi";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSurgeGains.RateKaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::InitialSwayGainsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PositionKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
        // RateKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
        // RateKi
        HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
        // RateKaw
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( InitialSwayGainsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InitialSwayGainsDataBitCount() )
        {
            return false;
        }
        data.PositionKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.RateKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker );
        data.RateKi = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker );
        data.RateKaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const InitialSwayGainsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::InitialSwayGainsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSwayGains.PositionKp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSwayGains.RateKp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKi );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSwayGains.RateKi";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialSwayGains.RateKaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::InitialYawGainsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PositionKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
        // RateKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
        // RateKi
        HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
        // RateKaw
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( InitialYawGainsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InitialYawGainsDataBitCount() )
        {
            return false;
        }
        data.PositionKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.RateKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker );
        data.RateKi = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker );
        data.RateKaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const InitialYawGainsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::InitialYawGainsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialYawGains.PositionKp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialYawGains.RateKp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKi );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialYawGains.RateKi";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RateKaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:InitialYawGains.RateKaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::AntiSwayDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PositionKp
        HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( AntiSwayData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AntiSwayDataBitCount() )
        {
            return false;
        }
        data.PositionKp = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const AntiSwayData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::AntiSwayData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PositionKp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AntiSway.PositionKp";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::VesselSetPointFilterTimeConstantsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surge
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Sway
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Yaw
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( VesselSetPointFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselSetPointFilterTimeConstantsDataBitCount() )
        {
            return false;
        }
        data.Surge = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Sway = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Yaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const VesselSetPointFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::VesselSetPointFilterTimeConstantsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Surge );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselSetPointFilterTimeConstants.Surge";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Sway );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselSetPointFilterTimeConstants.Sway";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Yaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselSetPointFilterTimeConstants.Yaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::VesselVelocityFilterTimeConstantsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surge
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Sway
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Yaw
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( VesselVelocityFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselVelocityFilterTimeConstantsDataBitCount() )
        {
            return false;
        }
        data.Surge = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Sway = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Yaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const VesselVelocityFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::VesselVelocityFilterTimeConstantsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Surge );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselVelocityFilterTimeConstants.Surge";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Sway );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselVelocityFilterTimeConstants.Sway";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Yaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VesselVelocityFilterTimeConstants.Yaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::ThreeAxisInputFilterTimeConstantsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surge
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Sway
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Yaw
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( ThreeAxisInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ThreeAxisInputFilterTimeConstantsDataBitCount() )
        {
            return false;
        }
        data.Surge = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Sway = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Yaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const ThreeAxisInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::ThreeAxisInputFilterTimeConstantsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Surge );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisInputFilterTimeConstants.Surge";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Sway );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisInputFilterTimeConstants.Sway";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Yaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:ThreeAxisInputFilterTimeConstants.Yaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::StandardInputFilterTimeConstantsDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Surge
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Sway
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
        // Yaw
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackData( StandardInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < StandardInputFilterTimeConstantsDataBitCount() )
        {
            return false;
        }
        data.Surge = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Sway = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        data.Yaw = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ParametersSection::PackData( const StandardInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::StandardInputFilterTimeConstantsData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Surge );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardInputFilterTimeConstants.Surge";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Sway );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardInputFilterTimeConstants.Sway";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Yaw );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:StandardInputFilterTimeConstants.Yaw";
            }
        }
        return isValid;
    }
    uint32_t ACUControlNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // AH Reference
        bitCount += AHReferenceDataBitCount();
        // GPS Antenna Location
        bitCount += GPSAntennaLocationDataBitCount();
        // GPS Baud
        bitCount += GPSBaudDataBitCount();
        // Maximum Velocity
        bitCount += MaximumVelocityDataBitCount();
        // Vessel Characteristics
        bitCount += VesselCharacteristicsDataBitCount();
        // Advanced Controls
        bitCount += AdvancedControlsDataBitCount();
        // Initial Surge Gains
        bitCount += InitialSurgeGainsDataBitCount();
        // Initial Sway Gains
        bitCount += InitialSwayGainsDataBitCount();
        // Initial Yaw Gains
        bitCount += InitialYawGainsDataBitCount();
        // Anti Sway
        bitCount += AntiSwayDataBitCount();
        // Vessel Set Point Filter Time Constants
        bitCount += VesselSetPointFilterTimeConstantsDataBitCount();
        // Vessel Velocity Filter Time Constants
        bitCount += VesselVelocityFilterTimeConstantsDataBitCount();
        // Three Axis Input Filter Time Constants
        bitCount += ThreeAxisInputFilterTimeConstantsDataBitCount();
        // Standard Input Filter Time Constants
        bitCount += StandardInputFilterTimeConstantsDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // AH Reference
        if ( result )
        {
            result = UnpackData( AHReference, unpacker );
        }
        // GPS Antenna Location
        if ( result )
        {
            result = UnpackData( GPSAntennaLocation, unpacker );
        }
        // GPS Baud
        if ( result )
        {
            result = UnpackData( GPSBaud, unpacker );
        }
        // Maximum Velocity
        if ( result )
        {
            result = UnpackData( MaximumVelocity, unpacker );
        }
        // Vessel Characteristics
        if ( result )
        {
            result = UnpackData( VesselCharacteristics, unpacker );
        }
        // Advanced Controls
        if ( result )
        {
            result = UnpackData( AdvancedControls, unpacker );
        }
        // Initial Surge Gains
        if ( result )
        {
            result = UnpackData( InitialSurgeGains, unpacker );
        }
        // Initial Sway Gains
        if ( result )
        {
            result = UnpackData( InitialSwayGains, unpacker );
        }
        // Initial Yaw Gains
        if ( result )
        {
            result = UnpackData( InitialYawGains, unpacker );
        }
        // Anti Sway
        if ( result )
        {
            result = UnpackData( AntiSway, unpacker );
        }
        // Vessel Set Point Filter Time Constants
        if ( result )
        {
            result = UnpackData( VesselSetPointFilterTimeConstants, unpacker );
        }
        // Vessel Velocity Filter Time Constants
        if ( result )
        {
            result = UnpackData( VesselVelocityFilterTimeConstants, unpacker );
        }
        // Three Axis Input Filter Time Constants
        if ( result )
        {
            result = UnpackData( ThreeAxisInputFilterTimeConstants, unpacker );
        }
        // Standard Input Filter Time Constants
        if ( result )
        {
            result = UnpackData( StandardInputFilterTimeConstants, unpacker );
        }
        return result;
    }
    void ACUControlNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // AH Reference
        if ( isValid )
        {
            isValid = AHReference.IsValid();
        }
        // GPS Antenna Location
        if ( isValid )
        {
            isValid = GPSAntennaLocation.IsValid();
        }
        // GPS Baud
        if ( isValid )
        {
            isValid = GPSBaud.IsValid();
        }
        // Maximum Velocity
        if ( isValid )
        {
            isValid = MaximumVelocity.IsValid();
        }
        // Vessel Characteristics
        if ( isValid )
        {
            isValid = VesselCharacteristics.IsValid();
        }
        // Advanced Controls
        if ( isValid )
        {
            isValid = AdvancedControls.IsValid();
        }
        // Initial Surge Gains
        if ( isValid )
        {
            isValid = InitialSurgeGains.IsValid();
        }
        // Initial Sway Gains
        if ( isValid )
        {
            isValid = InitialSwayGains.IsValid();
        }
        // Initial Yaw Gains
        if ( isValid )
        {
            isValid = InitialYawGains.IsValid();
        }
        // Anti Sway
        if ( isValid )
        {
            isValid = AntiSway.IsValid();
        }
        // Vessel Set Point Filter Time Constants
        if ( isValid )
        {
            isValid = VesselSetPointFilterTimeConstants.IsValid();
        }
        // Vessel Velocity Filter Time Constants
        if ( isValid )
        {
            isValid = VesselVelocityFilterTimeConstants.IsValid();
        }
        // Three Axis Input Filter Time Constants
        if ( isValid )
        {
            isValid = ThreeAxisInputFilterTimeConstants.IsValid();
        }
        // Standard Input Filter Time Constants
        if ( isValid )
        {
            isValid = StandardInputFilterTimeConstants.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t ACUControlNodeRecord::ContextSection::TimeServerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SourceOrder
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeSourceOrder>();
        return bitCount;
    }
    bool ACUControlNodeRecord::ContextSection::UnpackData( TimeServerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < TimeServerDataBitCount() )
        {
            return false;
        }
        data.SourceOrder = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeSourceOrder>( unpacker );
        return true;
    }
    void ACUControlNodeRecord::ContextSection::PackData( const TimeServerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ContextSection::TimeServerData::IsValid()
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
    uint32_t ACUControlNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Time Server
        bitCount += TimeServerDataBitCount();
        return bitCount;
    }
    bool ACUControlNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Time Server
        if ( result )
        {
            result = UnpackData( TimeServer, unpacker );
        }
        return result;
    }
    void ACUControlNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool ACUControlNodeRecord::ContextSection::IsValid()
    {
        bool isValid = true;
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


