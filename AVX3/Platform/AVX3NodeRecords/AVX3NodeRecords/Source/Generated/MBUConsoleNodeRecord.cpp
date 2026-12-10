/// Node Record for a MBUConsole Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/MBUConsoleNodeRecord.cpp Definitions/MBUConsoleNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/MBUConsoleNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* MBUConsoleNodeRecord::pInvalidContentDescription;
    uint32_t MBUConsoleNodeRecord::EncodedSize() const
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
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool MBUConsoleNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        return result;
    }
    int32_t MBUConsoleNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool MBUConsoleNodeRecord::IsValid()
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
        return isValid;
    }
    /// Vessel Section


    uint32_t MBUConsoleNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool MBUConsoleNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void MBUConsoleNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t MBUConsoleNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool MBUConsoleNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void MBUConsoleNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::VesselSection::IsValid()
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


    uint32_t MBUConsoleNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool MBUConsoleNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void MBUConsoleNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    uint32_t MBUConsoleNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Remote Controller
        bitCount += RemoteControllerCountWidth;
        for (uint32_t i=0; i < RemoteControllerCount; i++)
        {
            bitCount += RemoteControllerDataBitCount();
        }
        return bitCount;
    }
    bool MBUConsoleNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void MBUConsoleNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::BindingSection::IsValid()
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
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t MBUConsoleNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GainInputsAreFitted
        1 +
        // ThrustHoldModeInputIsFitted
        1 +
        // VirtualAnchorModeInputIsFitted
        1 +
        // StationKeepingModeInputIsFitted
        1 +
        // SurgeAndSwayInputsAreInverted
        1;
        return bitCount;
    }
    bool MBUConsoleNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.GainInputsAreFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ThrustHoldModeInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.VirtualAnchorModeInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.StationKeepingModeInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.SurgeAndSwayInputsAreInverted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void MBUConsoleNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GainInputsAreFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.GainInputsAreFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ThrustHoldModeInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ThrustHoldModeInputIsFitted";
            }
        }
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
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SurgeAndSwayInputsAreInverted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.SurgeAndSwayInputsAreInverted";
            }
        }
        return isValid;
    }
    uint32_t MBUConsoleNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool MBUConsoleNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void MBUConsoleNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::ConfigurationSection::IsValid()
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


    uint32_t MBUConsoleNodeRecord::ContextSection::LocalDataBitCount() const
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
    bool MBUConsoleNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void MBUConsoleNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t MBUConsoleNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool MBUConsoleNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void MBUConsoleNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool MBUConsoleNodeRecord::ContextSection::IsValid()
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


