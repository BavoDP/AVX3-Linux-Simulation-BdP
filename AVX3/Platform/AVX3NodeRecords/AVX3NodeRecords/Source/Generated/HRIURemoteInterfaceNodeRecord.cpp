/// Node Record for an HRIURemoteInterface Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/HRIURemoteInterfaceNodeRecord.cpp Definitions/HRIURemoteInterfaceNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/HRIURemoteInterfaceNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* HRIURemoteInterfaceNodeRecord::pInvalidContentDescription;
    uint32_t HRIURemoteInterfaceNodeRecord::EncodedSize() const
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
    bool HRIURemoteInterfaceNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t HRIURemoteInterfaceNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool HRIURemoteInterfaceNodeRecord::IsValid()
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


    uint32_t HRIURemoteInterfaceNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void HRIURemoteInterfaceNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t HRIURemoteInterfaceNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void HRIURemoteInterfaceNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::VesselSection::IsValid()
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


    uint32_t HRIURemoteInterfaceNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void HRIURemoteInterfaceNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    uint32_t HRIURemoteInterfaceNodeRecord::BindingSection::DisplayControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::BindingSection::UnpackData( DisplayControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < DisplayControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void HRIURemoteInterfaceNodeRecord::BindingSection::PackData( const DisplayControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::BindingSection::DisplayControllerData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:DisplayController.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t HRIURemoteInterfaceNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Remote Controller
        bitCount += RemoteControllerCountWidth;
        for (uint32_t i=0; i < RemoteControllerCount; i++)
        {
            bitCount += RemoteControllerDataBitCount();
        }
        // Display Controller
        bitCount += DisplayControllerDataBitCount();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
        // Display Controller
        if ( result )
        {
            result = UnpackData( DisplayController, unpacker );
        }
        return result;
    }
    void HRIURemoteInterfaceNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::BindingSection::IsValid()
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
        // Display Controller
        if ( isValid )
        {
            isValid = DisplayController.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t HRIURemoteInterfaceNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VirtualAnchorModeInputIsFitted
        1 +
        // StationKeepingModeInputIsFitted
        1;
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.VirtualAnchorModeInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.StationKeepingModeInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void HRIURemoteInterfaceNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VirtualAnchorModeInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.VirtualAnchorModeInputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( StationKeepingModeInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.StationKeepingModeInputIsFitted";
            }
        }
        return isValid;
    }
    uint32_t HRIURemoteInterfaceNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void HRIURemoteInterfaceNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::ConfigurationSection::IsValid()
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


    uint32_t HRIURemoteInterfaceNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>() +
        // ControlStationIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationIndex>() +
        // OperatingPositionIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::OperatingPositionIndex>() +
        // ThreeAxisControlSetIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlSetIndex>();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        data.ControlStationIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationIndex>( unpacker );
        data.OperatingPositionIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OperatingPositionIndex>( unpacker );
        data.ThreeAxisControlSetIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlSetIndex>( unpacker );
        return true;
    }
    void HRIURemoteInterfaceNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::ContextSection::LocalData::IsValid()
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ControlStationIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.ControlStationIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OperatingPositionIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.OperatingPositionIndex";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThreeAxisControlSetIndex );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.ThreeAxisControlSetIndex";
            }
        }
        return isValid;
    }
    uint32_t HRIURemoteInterfaceNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void HRIURemoteInterfaceNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::ContextSection::IsValid()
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


    uint32_t HRIURemoteInterfaceNodeRecord::ParametersSection::SounderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Disabled
        1;
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::ParametersSection::UnpackData( SounderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SounderDataBitCount() )
        {
            return false;
        }
        data.Disabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void HRIURemoteInterfaceNodeRecord::ParametersSection::PackData( const SounderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::ParametersSection::SounderData::IsValid()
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
    uint32_t HRIURemoteInterfaceNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Sounder
        bitCount += SounderDataBitCount();
        return bitCount;
    }
    bool HRIURemoteInterfaceNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Sounder
        if ( result )
        {
            result = UnpackData( Sounder, unpacker );
        }
        return result;
    }
    void HRIURemoteInterfaceNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool HRIURemoteInterfaceNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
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


