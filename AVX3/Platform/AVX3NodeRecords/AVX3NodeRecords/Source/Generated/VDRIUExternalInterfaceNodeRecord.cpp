/// Node Record for a VDRIUExternalInterface Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/VDRIUExternalInterfaceNodeRecord.cpp Definitions/VDRIUExternalInterfaceNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/VDRIUExternalInterfaceNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* VDRIUExternalInterfaceNodeRecord::pInvalidContentDescription;
    uint32_t VDRIUExternalInterfaceNodeRecord::EncodedSize() const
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
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool VDRIUExternalInterfaceNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        return result;
    }
    int32_t VDRIUExternalInterfaceNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool VDRIUExternalInterfaceNodeRecord::IsValid()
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
        return isValid;
    }
    /// Vessel Section


    uint32_t VDRIUExternalInterfaceNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t VDRIUExternalInterfaceNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void VDRIUExternalInterfaceNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::VesselSection::IsValid()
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


    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::PropulsionLineDataBitCount() const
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
        // SteeringJetControlUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // ReverseJetControlUnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>() +
        // FFSIsFitted
        1;
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        data.JetRole = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::JetRole>( unpacker );
        data.ShaftEngagementControlIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.SteeringJetControlUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.ReverseJetControlUnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        data.FFSIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
            isValid = HamJet::Types::IsValid( JetRole );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.JetRole";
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
            isValid = HamJet::Types::IsValid( SteeringJetControlUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.SteeringJetControlUnitDesignReference";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReverseJetControlUnitDesignReference );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Binding:PropulsionLine.ReverseJetControlUnitDesignReference";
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
    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::RemoteControllerData::IsValid()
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


    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::AreaSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::AreaSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void VDRIUExternalInterfaceNodeRecord::BindingSection::AreaSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::AreaSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Area Section


    /// Control Station Section


    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::ContextDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AreaIndex
        HamJet::Types::Width<HamJet::Types::HJTypes::AreaIndex>();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ContextDataBitCount() )
        {
            return false;
        }
        data.AreaIndex = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AreaIndex>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::ContextData::IsValid()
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
    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::ConfigurationDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Name
        HamJet::Types::Width<HamJet::Types::HJTypes::ControlStationName>();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ConfigurationDataBitCount() )
        {
            return false;
        }
        data.Name = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ControlStationName>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::ConfigurationData::IsValid()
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
    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Context
        bitCount += ContextDataBitCount();
        // Configuration
        bitCount += ConfigurationDataBitCount();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::UnpackSection( Unpacker& unpacker )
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
    void VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection::IsValid()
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


    uint32_t VDRIUExternalInterfaceNodeRecord::BindingSection::SectionBitCount() const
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
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void VDRIUExternalInterfaceNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::BindingSection::IsValid()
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
        return isValid;
    }
    /// End of Binding Section


    /// Parameters Section


    uint32_t VDRIUExternalInterfaceNodeRecord::ParametersSection::VoyageDataRecorderInterfaceDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // BaudRate
        HamJet::Types::Width<HamJet::Types::HJTypes::FrequencyHigh>() +
        // TalkerIdentifier
        HamJet::Types::Width<HamJet::Types::NMEA0183Types::TalkerID>() +
        // ReportMode
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataReportMode>();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::ParametersSection::UnpackData( VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < VoyageDataRecorderInterfaceDataBitCount() )
        {
            return false;
        }
        data.BaudRate = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FrequencyHigh>( unpacker );
        data.TalkerIdentifier = HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::TalkerID>( unpacker );
        data.ReportMode = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataReportMode>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::ParametersSection::PackData( const VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::ParametersSection::VoyageDataRecorderInterfaceData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BaudRate );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VoyageDataRecorderInterface.BaudRate";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( TalkerIdentifier );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VoyageDataRecorderInterface.TalkerIdentifier";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ReportMode );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:VoyageDataRecorderInterface.ReportMode";
            }
        }
        return isValid;
    }
    uint32_t VDRIUExternalInterfaceNodeRecord::ParametersSection::SentenceRatesDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // ALRAlarm
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // PRCPropulsionRemoteControl
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // RPMRevolutionPerMinute
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // RORRudderOrderAngle
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // RSARudderSensorAngle
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // XDRJetBearingOilSwitchTemp
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // XDRJetBearingOilPT100Temp
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // XDRJetHydraulicOil
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // XDRFeedback
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // XDRDemand
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // ZDATimeAndDate
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // FLTActiveFault
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // JSNJetSensorData
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // RRCJetSteeringDemand
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // RSXJetSteeringFeedback
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // FFIFireFighting
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // SMPStationMapping
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>() +
        // SVRSystemVersion
        HamJet::Types::Width<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::ParametersSection::UnpackData( SentenceRatesData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SentenceRatesDataBitCount() )
        {
            return false;
        }
        data.ALRAlarm = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.PRCPropulsionRemoteControl = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.RPMRevolutionPerMinute = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.RORRudderOrderAngle = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.RSARudderSensorAngle = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.XDRJetBearingOilSwitchTemp = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.XDRJetBearingOilPT100Temp = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.XDRJetHydraulicOil = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.XDRFeedback = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.XDRDemand = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.ZDATimeAndDate = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.FLTActiveFault = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.JSNJetSensorData = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.RRCJetSteeringDemand = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.RSXJetSteeringFeedback = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.FFIFireFighting = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.SMPStationMapping = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        data.SVRSystemVersion = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::VoyageDataSentenceRate>( unpacker );
        return true;
    }
    void VDRIUExternalInterfaceNodeRecord::ParametersSection::PackData( const SentenceRatesData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::ParametersSection::SentenceRatesData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ALRAlarm );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.ALRAlarm";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PRCPropulsionRemoteControl );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.PRCPropulsionRemoteControl";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RPMRevolutionPerMinute );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.RPMRevolutionPerMinute";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RORRudderOrderAngle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.RORRudderOrderAngle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RSARudderSensorAngle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.RSARudderSensorAngle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( XDRJetBearingOilSwitchTemp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.XDRJetBearingOilSwitchTemp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( XDRJetBearingOilPT100Temp );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.XDRJetBearingOilPT100Temp";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( XDRJetHydraulicOil );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.XDRJetHydraulicOil";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( XDRFeedback );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.XDRFeedback";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( XDRDemand );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.XDRDemand";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ZDATimeAndDate );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.ZDATimeAndDate";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FLTActiveFault );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.FLTActiveFault";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( JSNJetSensorData );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.JSNJetSensorData";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RRCJetSteeringDemand );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.RRCJetSteeringDemand";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( RSXJetSteeringFeedback );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.RSXJetSteeringFeedback";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FFIFireFighting );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.FFIFireFighting";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SMPStationMapping );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.SMPStationMapping";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( SVRSystemVersion );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:SentenceRates.SVRSystemVersion";
            }
        }
        return isValid;
    }
    uint32_t VDRIUExternalInterfaceNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Voyage Data Recorder Interface
        bitCount += VoyageDataRecorderInterfaceDataBitCount();
        // Sentence Rates
        bitCount += SentenceRatesDataBitCount();
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Voyage Data Recorder Interface
        if ( result )
        {
            result = UnpackData( VoyageDataRecorderInterface, unpacker );
        }
        // Sentence Rates
        if ( result )
        {
            result = UnpackData( SentenceRates, unpacker );
        }
        return result;
    }
    void VDRIUExternalInterfaceNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Voyage Data Recorder Interface
        if ( isValid )
        {
            isValid = VoyageDataRecorderInterface.IsValid();
        }
        // Sentence Rates
        if ( isValid )
        {
            isValid = SentenceRates.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Configuration Section


    uint32_t VDRIUExternalInterfaceNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool VDRIUExternalInterfaceNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void VDRIUExternalInterfaceNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool VDRIUExternalInterfaceNodeRecord::ConfigurationSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Configuration Section


}
// namespace AVX3


