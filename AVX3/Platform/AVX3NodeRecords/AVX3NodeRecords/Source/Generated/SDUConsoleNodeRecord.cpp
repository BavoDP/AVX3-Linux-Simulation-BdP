/// Node Record for a SDUConsole Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/SDUConsoleNodeRecord.cpp Definitions/SDUConsoleNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/SDUConsoleNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* SDUConsoleNodeRecord::pInvalidContentDescription;
    uint32_t SDUConsoleNodeRecord::EncodedSize() const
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
    bool SDUConsoleNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t SDUConsoleNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool SDUConsoleNodeRecord::IsValid()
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


    uint32_t SDUConsoleNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t SDUConsoleNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void SDUConsoleNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::VesselSection::IsValid()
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


    uint32_t SDUConsoleNodeRecord::BindingSection::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>() +
        // ShaftEngagementControlIsFitted
        1 +
        // ShaftEngagementSoftkey
        HamJet::Types::Width<HamJet::Types::AVX3Types::SoftkeyInstance>();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ShaftEngagementSoftkey = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::SoftkeyInstance>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
            isValid = HamJet::Types::IsValid( Location );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.Location";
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
            isValid = HamJet::Types::IsValid( ShaftEngagementSoftkey );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.ShaftEngagementSoftkey";
            }
        }
        return isValid;
    }
    uint32_t SDUConsoleNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    uint32_t SDUConsoleNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMIDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::BindingSection::UnpackData( AssociatedAlarmAckOrSilenceHMIData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AssociatedAlarmAckOrSilenceHMIDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::BindingSection::PackData( const AssociatedAlarmAckOrSilenceHMIData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::BindingSection::AssociatedAlarmAckOrSilenceHMIData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( UnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:AssociatedAlarmAckOrSilenceHMI.UnitDesignReference";
            }
        }
        return isValid;
    }
    uint32_t SDUConsoleNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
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
        // Associated Alarm Ack Or Silence HMI
        bitCount += _OptionMetadataBitCount;
        if ( AssociatedAlarmAckOrSilenceHMIIsFitted )
        {
            bitCount += AssociatedAlarmAckOrSilenceHMIDataBitCount();
        }
        return bitCount;
    }
    bool SDUConsoleNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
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
        // Associated Alarm Ack Or Silence HMI
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            AssociatedAlarmAckOrSilenceHMIIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( AssociatedAlarmAckOrSilenceHMIIsFitted )
            {
                result = UnpackData( AssociatedAlarmAckOrSilenceHMI, unpacker );
            }
        }
        return result;
    }
    void SDUConsoleNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line
        if ( ( PropulsionLineCount > MaximumPropulsionLineCount ) && isValid)
        {
            // Data specifies more than the maximum count of Propulsion Line
            isValid = false;
            pInvalidContentDescription = "Invalid: Binding:PropulsionLineCount";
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
            pInvalidContentDescription = "Invalid: Binding:RemoteControllerCount";
        }
        else
        {
            for( uint32_t i=0; ( i < RemoteControllerCount ) && isValid; i++ )
            {
                isValid = RemoteController[i].IsValid();
            }
        }
        // Associated Alarm Ack Or Silence HMI
        if ( AssociatedAlarmAckOrSilenceHMIIsFitted && isValid )
        {
            isValid = AssociatedAlarmAckOrSilenceHMI.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Configuration Section


    uint32_t SDUConsoleNodeRecord::ConfigurationSection::VesselDataBitCount() const
    {
        constexpr uint32_t bitCount =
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
    bool SDUConsoleNodeRecord::ConfigurationSection::UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VesselDataBitCount() )
        {
            return false;
        }
        data.SDUBackupIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.PropulsionType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VesselPropulsionType>( unpacker );
        data.HybridBoostModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridGenerationModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.HybridAutomaticModeIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::ConfigurationSection::PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ConfigurationSection::VesselData::IsValid()
    {
        bool isValid = true;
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
    uint32_t SDUConsoleNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += VesselDataBitCount();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Vessel
        if ( result )
        {
            result = UnpackData( Vessel, unpacker );
        }
        return result;
    }
    void SDUConsoleNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        // Vessel
        if ( isValid )
        {
            isValid = Vessel.IsValid();
        }
        return isValid;
    }
    /// End of Configuration Section


    /// Parameters Section


    uint32_t SDUConsoleNodeRecord::ParametersSection::SounderDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Disabled
        1;
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ParametersSection::UnpackData( SounderData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SounderDataBitCount() )
        {
            return false;
        }
        data.Disabled = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::ParametersSection::PackData( const SounderData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ParametersSection::SounderData::IsValid()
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
    uint32_t SDUConsoleNodeRecord::ParametersSection::LoggingDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // DisableVesselPositionData
        1;
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ParametersSection::UnpackData( LoggingData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LoggingDataBitCount() )
        {
            return false;
        }
        data.DisableVesselPositionData = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::ParametersSection::PackData( const LoggingData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ParametersSection::LoggingData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DisableVesselPositionData );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:Logging.DisableVesselPositionData";
            }
        }
        return isValid;
    }
    uint32_t SDUConsoleNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Sounder
        bitCount += SounderDataBitCount();
        // Logging
        bitCount += LoggingDataBitCount();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Sounder
        if ( result )
        {
            result = UnpackData( Sounder, unpacker );
        }
        // Logging
        if ( result )
        {
            result = UnpackData( Logging, unpacker );
        }
        return result;
    }
    void SDUConsoleNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Sounder
        if ( isValid )
        {
            isValid = Sounder.IsValid();
        }
        // Logging
        if ( isValid )
        {
            isValid = Logging.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t SDUConsoleNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t SDUConsoleNodeRecord::ContextSection::LocalOperatingPositionDataBitCount() const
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
    bool SDUConsoleNodeRecord::ContextSection::UnpackData( LocalOperatingPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void SDUConsoleNodeRecord::ContextSection::PackData( const LocalOperatingPositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ContextSection::LocalOperatingPositionData::IsValid()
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
    uint32_t SDUConsoleNodeRecord::ContextSection::LocalEngineeringStationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Role
        HamJet::Types::Width<HamJet::Types::HJTypes::EngineeringStationRole>();
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ContextSection::UnpackData( LocalEngineeringStationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalEngineeringStationDataBitCount() )
        {
            return false;
        }
        data.Role = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::EngineeringStationRole>( unpacker );
        return true;
    }
    void SDUConsoleNodeRecord::ContextSection::PackData( const LocalEngineeringStationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ContextSection::LocalEngineeringStationData::IsValid()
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
    uint32_t SDUConsoleNodeRecord::ContextSection::SectionBitCount() const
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
        return bitCount;
    }
    bool SDUConsoleNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void SDUConsoleNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUConsoleNodeRecord::ContextSection::IsValid()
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
        return isValid;
    }
    /// End of Context Section


}
// namespace AVX3


