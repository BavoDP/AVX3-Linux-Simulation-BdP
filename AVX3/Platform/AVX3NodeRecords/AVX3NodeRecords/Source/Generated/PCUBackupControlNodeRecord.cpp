/// Node Record for a PCUBackupControl Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/PCUBackupControlNodeRecord.cpp Definitions/PCUBackupControlNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/PCUBackupControlNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* PCUBackupControlNodeRecord::pInvalidContentDescription;
    uint32_t PCUBackupControlNodeRecord::EncodedSize() const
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
    bool PCUBackupControlNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t PCUBackupControlNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool PCUBackupControlNodeRecord::IsValid()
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


    uint32_t PCUBackupControlNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t PCUBackupControlNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void PCUBackupControlNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::VesselSection::IsValid()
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


    uint32_t PCUBackupControlNodeRecord::BindingSection::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // ShaftEngagementControlIsFitted
        1 +
        // GearboxBackflushIsFitted
        1 +
        // ElectricBackflushIsFitted
        1;
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.GearboxBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ElectricBackflushIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
        return isValid;
    }
    uint32_t PCUBackupControlNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::RemoteControllerData::IsValid()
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


    uint32_t PCUBackupControlNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void PCUBackupControlNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Control Station Section


    uint32_t PCUBackupControlNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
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
    uint32_t PCUBackupControlNodeRecord::BindingSection::ControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GearboxInputsAreShared
        1;
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.GearboxInputsAreShared = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::BindingSection::ControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::ConfigurationData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( GearboxInputsAreShared );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:Configuration.GearboxInputsAreShared";
            }
        }
        return isValid;
    }
    uint32_t PCUBackupControlNodeRecord::BindingSection::ControlStationSection::BackupControlSetDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::UnpackData( BackupControlSetData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BackupControlSetDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::BindingSection::ControlStationSection::PackData( const BackupControlSetData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::BackupControlSetData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: ControlStation:BackupControlSet.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t PCUBackupControlNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        // Backup Control Set
        bitCount += BackupControlSetDataBitCount();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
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
        // Backup Control Set
        if ( result )
        {
            result = UnpackData( BackupControlSet, unpacker );
        }
        return result;
    }
    void PCUBackupControlNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::ControlStationSection::IsValid()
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
        // Backup Control Set
        if ( isValid )
        {
            isValid = BackupControlSet.IsValid();
        }
        return isValid;
    }
    /// End of Control Station Section


    /// External Control Station Section


    uint32_t PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::ContextData::IsValid()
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
    uint32_t PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Context
        if ( result )
        {
            result = UnpackData( Context, unpacker );
        }
        return result;
    }
    void PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::ExternalControlStationSection::IsValid()
    {
        bool isValid = true;
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// End of External Control Station Section


    uint32_t PCUBackupControlNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
        bitCount += PropulsionLineDataBitCount();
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
        // External Control Station
        bitCount += ExternalControlStationCountWidth;
        for (uint32_t i=0; i < ExternalControlStationCount; i++)
        {
            bitCount += ExternalControlStation[i].SectionBitCount();
        }
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Line
        if ( result )
        {
            result = UnpackData( PropulsionLine, unpacker );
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
    void PCUBackupControlNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line
        if ( isValid )
        {
            isValid = PropulsionLine.IsValid();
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


    uint32_t PCUBackupControlNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // PropulsionType
        HamJet::Types::Width<HamJet::Types::HJTypes::VesselPropulsionType>() +
        // JetRole
        HamJet::Types::Width<HamJet::Types::HJTypes::JetRole>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::ConfigurationSection::LocalData::IsValid()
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
            isValid = HamJet::Types::IsValid( JetRole );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.JetRole";
            }
        }
        return isValid;
    }
    uint32_t PCUBackupControlNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void PCUBackupControlNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::ConfigurationSection::IsValid()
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


    uint32_t PCUBackupControlNodeRecord::ParametersSection::GearboxControlDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // GearChangeWaitTime
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::ParametersSection::UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < GearboxControlDataBitCount() )
        {
            return false;
        }
        data.GearChangeWaitTime = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::ParametersSection::PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::ParametersSection::GearboxControlData::IsValid()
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
    uint32_t PCUBackupControlNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Gearbox Control
        bitCount += GearboxControlDataBitCount();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Gearbox Control
        if ( result )
        {
            result = UnpackData( GearboxControl, unpacker );
        }
        return result;
    }
    void PCUBackupControlNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Gearbox Control
        if ( isValid )
        {
            isValid = GearboxControl.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t PCUBackupControlNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void PCUBackupControlNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t PCUBackupControlNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool PCUBackupControlNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void PCUBackupControlNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCUBackupControlNodeRecord::ContextSection::IsValid()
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


