/// Node Record for a SDUAPI Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/SDUAPINodeRecord.cpp Definitions/SDUAPINodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/SDUAPINodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* SDUAPINodeRecord::pInvalidContentDescription;
    uint32_t SDUAPINodeRecord::EncodedSize() const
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
    bool SDUAPINodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t SDUAPINodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool SDUAPINodeRecord::IsValid()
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


    uint32_t SDUAPINodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool SDUAPINodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void SDUAPINodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t SDUAPINodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool SDUAPINodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void SDUAPINodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::VesselSection::IsValid()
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


    uint32_t SDUAPINodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool SDUAPINodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void SDUAPINodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    uint32_t SDUAPINodeRecord::BindingSection::SectionBitCount() const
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
    bool SDUAPINodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
    void SDUAPINodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::BindingSection::IsValid()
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


    /// Parameters Section


    uint32_t SDUAPINodeRecord::ParametersSection::AutopilotInputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AutopilotInputType>() +
        // BangBangInputSlewRate
        HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalShort>() +
        // AnalogInputPort
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageBipolar>() +
        // AnalogInputMid
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageBipolar>() +
        // AnalogInputStarboard
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageBipolar>();
        return bitCount;
    }
    bool SDUAPINodeRecord::ParametersSection::UnpackData( AutopilotInputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotInputDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AutopilotInputType>( unpacker );
        data.BangBangInputSlewRate = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalShort>( unpacker );
        data.AnalogInputPort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageBipolar>( unpacker );
        data.AnalogInputMid = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageBipolar>( unpacker );
        data.AnalogInputStarboard = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageBipolar>( unpacker );
        return true;
    }
    void SDUAPINodeRecord::ParametersSection::PackData( const AutopilotInputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::ParametersSection::AutopilotInputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotInput.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BangBangInputSlewRate );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotInput.BangBangInputSlewRate";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AnalogInputPort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotInput.AnalogInputPort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AnalogInputMid );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotInput.AnalogInputMid";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AnalogInputStarboard );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotInput.AnalogInputStarboard";
            }
        }
        return isValid;
    }
    uint32_t SDUAPINodeRecord::ParametersSection::AutopilotFeedbackDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AutopilotFeedbackType>() +
        // VoltagePort
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageBipolar>() +
        // VoltageMid
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageBipolar>() +
        // VoltageStarboard
        HamJet::Types::Width<HamJet::Types::HJTypes::VoltageBipolar>() +
        // FrequencyPort
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // FrequencyMid
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // FrequencyStarboard
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // DutyCyclePort
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // DutyCycleMid
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // DutyCycleStarboard
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // CurrentPort
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMid
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentStarboard
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // OutputMonitorTolerance
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // Source
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogOutputSource>();
        return bitCount;
    }
    bool SDUAPINodeRecord::ParametersSection::UnpackData( AutopilotFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < AutopilotFeedbackDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AutopilotFeedbackType>( unpacker );
        data.VoltagePort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageBipolar>( unpacker );
        data.VoltageMid = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageBipolar>( unpacker );
        data.VoltageStarboard = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VoltageBipolar>( unpacker );
        data.FrequencyPort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.FrequencyMid = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.FrequencyStarboard = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.DutyCyclePort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.DutyCycleMid = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.DutyCycleStarboard = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.CurrentPort = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMid = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentStarboard = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.OutputMonitorTolerance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.Source = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogOutputSource>( unpacker );
        return true;
    }
    void SDUAPINodeRecord::ParametersSection::PackData( const AutopilotFeedbackData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::ParametersSection::AutopilotFeedbackData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltagePort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.VoltagePort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMid );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.VoltageMid";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageStarboard );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.VoltageStarboard";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyPort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.FrequencyPort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyMid );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.FrequencyMid";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyStarboard );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.FrequencyStarboard";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DutyCyclePort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.DutyCyclePort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DutyCycleMid );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.DutyCycleMid";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( DutyCycleStarboard );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.DutyCycleStarboard";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentPort );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.CurrentPort";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMid );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.CurrentMid";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentStarboard );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.CurrentStarboard";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( OutputMonitorTolerance );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.OutputMonitorTolerance";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Source );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Parameters:AutopilotFeedback.Source";
            }
        }
        return isValid;
    }
    uint32_t SDUAPINodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Autopilot Input
        bitCount += AutopilotInputDataBitCount();
        // Autopilot Feedback
        bitCount += AutopilotFeedbackDataBitCount();
        return bitCount;
    }
    bool SDUAPINodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Autopilot Input
        if ( result )
        {
            result = UnpackData( AutopilotInput, unpacker );
        }
        // Autopilot Feedback
        if ( result )
        {
            result = UnpackData( AutopilotFeedback, unpacker );
        }
        return result;
    }
    void SDUAPINodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Autopilot Input
        if ( isValid )
        {
            isValid = AutopilotInput.IsValid();
        }
        // Autopilot Feedback
        if ( isValid )
        {
            isValid = AutopilotFeedback.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Configuration Section


    uint32_t SDUAPINodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // AutopilotIsFitted
        1 +
        // IsProvidingExtendedVesselIO
        1;
        return bitCount;
    }
    bool SDUAPINodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.AutopilotIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.IsProvidingExtendedVesselIO = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void SDUAPINodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AutopilotIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.AutopilotIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( IsProvidingExtendedVesselIO );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.IsProvidingExtendedVesselIO";
            }
        }
        return isValid;
    }
    uint32_t SDUAPINodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool SDUAPINodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void SDUAPINodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::ConfigurationSection::IsValid()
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


    uint32_t SDUAPINodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        return bitCount;
    }
    bool SDUAPINodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        return result;
    }
    void SDUAPINodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool SDUAPINodeRecord::ContextSection::IsValid()
    {
        bool isValid = true;
        return isValid;
    }
    /// End of Context Section


}
// namespace AVX3


