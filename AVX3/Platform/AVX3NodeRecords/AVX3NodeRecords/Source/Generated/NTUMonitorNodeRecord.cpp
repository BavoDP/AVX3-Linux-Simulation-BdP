/// Node Record for a NTUMonitor Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/NTUMonitorNodeRecord.cpp Definitions/NTUMonitorNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/NTUMonitorNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* NTUMonitorNodeRecord::pInvalidContentDescription;
    uint32_t NTUMonitorNodeRecord::EncodedSize() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += Vessel.SectionBitCount();
        // Configuration
        bitCount += Configuration.SectionBitCount();
        // Context
        bitCount += Context.SectionBitCount();
        // Expected Units
        bitCount += ExpectedUnits.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool NTUMonitorNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
    {
        bool result = true;
        Unpacker unpacker( pbuffer, bufferLength );
        // Vessel
        if ( result )
        {
            result = Vessel.UnpackSection( unpacker );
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
        // Expected Units
        if ( result )
        {
            result = ExpectedUnits.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t NTUMonitorNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool NTUMonitorNodeRecord::IsValid()
    {
        bool isValid = true;
        pInvalidContentDescription = nullptr;
        // Vessel
        if ( isValid )
        {
            isValid = Vessel.IsValid();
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
        // Expected Units
        if ( isValid )
        {
            isValid = ExpectedUnits.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t NTUMonitorNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool NTUMonitorNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void NTUMonitorNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t NTUMonitorNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool NTUMonitorNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void NTUMonitorNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::VesselSection::IsValid()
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


    /// Configuration Section


    uint32_t NTUMonitorNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // CANTermination
        HamJet::Types::Width<HamJet::Types::HJTypes::Discrete>();
        return bitCount;
    }
    bool NTUMonitorNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.CANTermination = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
        return true;
    }
    void NTUMonitorNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CANTermination );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.CANTermination";
            }
        }
        return isValid;
    }
    uint32_t NTUMonitorNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool NTUMonitorNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void NTUMonitorNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::ConfigurationSection::IsValid()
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


    uint32_t NTUMonitorNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // NetworkContext
        HamJet::Types::Width<HamJet::Types::AVX3Types::NetworkContext>();
        return bitCount;
    }
    bool NTUMonitorNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.NetworkContext = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::NetworkContext>( unpacker );
        return true;
    }
    void NTUMonitorNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::ContextSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( NetworkContext );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Context:Local.NetworkContext";
            }
        }
        return isValid;
    }
    uint32_t NTUMonitorNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool NTUMonitorNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void NTUMonitorNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::ContextSection::IsValid()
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


    uint32_t NTUMonitorNodeRecord::ExpectedUnitsSection::UnitDataBitCount() const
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
    bool NTUMonitorNodeRecord::ExpectedUnitsSection::UnpackData( UnitData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void NTUMonitorNodeRecord::ExpectedUnitsSection::PackData( const UnitData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::ExpectedUnitsSection::UnitData::IsValid()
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
    uint32_t NTUMonitorNodeRecord::ExpectedUnitsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Unit
        bitCount += UnitCountWidth;
        for (uint32_t i=0; i < UnitCount; i++)
        {
            bitCount += UnitDataBitCount();
        }
        return bitCount;
    }
    bool NTUMonitorNodeRecord::ExpectedUnitsSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void NTUMonitorNodeRecord::ExpectedUnitsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool NTUMonitorNodeRecord::ExpectedUnitsSection::IsValid()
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
        return isValid;
    }
    /// End of Expected Units Section


}
// namespace AVX3


