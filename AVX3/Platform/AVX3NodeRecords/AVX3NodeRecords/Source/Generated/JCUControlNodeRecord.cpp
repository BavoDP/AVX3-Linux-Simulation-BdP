/// Node Record for a JCUControl Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/JCUControlNodeRecord.cpp Definitions/JCUControlNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/JCUControlNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* JCUControlNodeRecord::pInvalidContentDescription;
    uint32_t JCUControlNodeRecord::EncodedSize() const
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
    bool JCUControlNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
    int32_t JCUControlNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool JCUControlNodeRecord::IsValid()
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


    uint32_t JCUControlNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool JCUControlNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t JCUControlNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool JCUControlNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void JCUControlNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::VesselSection::IsValid()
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


    uint32_t JCUControlNodeRecord::BindingSection::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool JCUControlNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
        return isValid;
    }
    uint32_t JCUControlNodeRecord::BindingSection::RemoteControllerDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool JCUControlNodeRecord::BindingSection::UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < RemoteControllerDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::BindingSection::PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::BindingSection::RemoteControllerData::IsValid()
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
    uint32_t JCUControlNodeRecord::BindingSection::SectionBitCount() const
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
        return bitCount;
    }
    bool JCUControlNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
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
        return result;
    }
    void JCUControlNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::BindingSection::IsValid()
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
        return isValid;
    }
    /// End of Binding Section


    /// Parameters Section


    /// Propulsion Line Section


    /// Jet Axis Controller Section


    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringPositionDataBitCount() const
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( SteeringPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const SteeringPositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringPositionData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReversePositionDataBitCount() const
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( ReversePositionData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const ReversePositionData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReversePositionData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringCurrentDataBitCount() const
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( SteeringCurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const SteeringCurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SteeringCurrentData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReverseCurrentDataBitCount() const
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackData( ReverseCurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker )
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackData( const ReverseCurrentData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::ReverseCurrentData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Steering Position
        bitCount += _OptionMetadataBitCount;
        if ( SteeringPositionIsFitted )
        {
            bitCount += SteeringPositionDataBitCount();
        }
        // Reverse Position
        bitCount += _OptionMetadataBitCount;
        if ( ReversePositionIsFitted )
        {
            bitCount += ReversePositionDataBitCount();
        }
        // Steering Current
        bitCount += _OptionMetadataBitCount;
        if ( SteeringCurrentIsFitted )
        {
            bitCount += SteeringCurrentDataBitCount();
        }
        // Reverse Current
        bitCount += _OptionMetadataBitCount;
        if ( ReverseCurrentIsFitted )
        {
            bitCount += ReverseCurrentDataBitCount();
        }
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Steering Position
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            SteeringPositionIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( SteeringPositionIsFitted )
            {
                result = UnpackData( SteeringPosition, unpacker );
            }
        }
        // Reverse Position
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ReversePositionIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ReversePositionIsFitted )
            {
                result = UnpackData( ReversePosition, unpacker );
            }
        }
        // Steering Current
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            SteeringCurrentIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( SteeringCurrentIsFitted )
            {
                result = UnpackData( SteeringCurrent, unpacker );
            }
        }
        // Reverse Current
        if ( result )
        {
            result = (unpacker.RemainingBits() >= _OptionMetadataBitCount);
            ReverseCurrentIsFitted = result ? HamJet::Types::UnpackFrom<bool, _OptionMetadataBitCount>( unpacker ) : false;
            if ( ReverseCurrentIsFitted )
            {
                result = UnpackData( ReverseCurrent, unpacker );
            }
        }
        return result;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetAxisControllerSection::IsValid()
    {
        bool isValid = true;
        // Steering Position
        if ( SteeringPositionIsFitted && isValid )
        {
            isValid = SteeringPosition.IsValid();
        }
        // Reverse Position
        if ( ReversePositionIsFitted && isValid )
        {
            isValid = ReversePosition.IsValid();
        }
        // Steering Current
        if ( SteeringCurrentIsFitted && isValid )
        {
            isValid = SteeringCurrent.IsValid();
        }
        // Reverse Current
        if ( ReverseCurrentIsFitted && isValid )
        {
            isValid = ReverseCurrent.IsValid();
        }
        return isValid;
    }
    /// End of Jet Axis Controller Section


    /// Jet Oil Status Section


    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilLevelDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( HydraulicOilLevelData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HydraulicOilLevelDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const HydraulicOilLevelData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilLevelData::IsValid()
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
        return isValid;
    }
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilTemperatureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( HydraulicOilTemperatureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HydraulicOilTemperatureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.Gain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.Offset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolar>( unpacker );
        data.SensorMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.SensorMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.HighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const HydraulicOilTemperatureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilTemperatureData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilPressureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( HydraulicOilPressureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < HydraulicOilPressureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.Gain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.Offset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureBipolar>( unpacker );
        data.SensorMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.SensorMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.LowLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        data.HighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PressureShort>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const HydraulicOilPressureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::HydraulicOilPressureData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilLevelDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( BearingOilLevelData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BearingOilLevelDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const BearingOilLevelData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilLevelData::IsValid()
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
        return isValid;
    }
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilTemperatureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>() +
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( BearingOilTemperatureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BearingOilTemperatureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        data.Gain = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker );
        data.Offset = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolar>( unpacker );
        data.SensorMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.SensorMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        data.HighLimit = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TemperatureBipolarShortish>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const BearingOilTemperatureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilTemperatureData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilPressureDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SignalType
        HamJet::Types::Width<HamJet::Types::HJTypes::SignalType>() +
        // Input
        HamJet::Types::Width<HamJet::Types::AVX3Types::JetSensorInput>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackData( BearingOilPressureData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < BearingOilPressureDataBitCount() )
        {
            return false;
        }
        data.SignalType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SignalType>( unpacker );
        data.Input = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::JetSensorInput>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackData( const BearingOilPressureData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::BearingOilPressureData::IsValid()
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
        return isValid;
    }
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::SectionBitCount() const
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::UnpackSection( Unpacker& unpacker )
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection::IsValid()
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


    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::ShaftSpeedInputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // FeatureCount
        HamJet::Types::Width<HamJet::Types::HJTypes::ValidatedUInt8>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::UnpackData( ShaftSpeedInputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ShaftSpeedInputDataBitCount() )
        {
            return false;
        }
        data.FeatureCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt8>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::PackData( const ShaftSpeedInputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::ShaftSpeedInputData::IsValid()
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
        return isValid;
    }
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::SectionBitCount() const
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::UnpackSection( Unpacker& unpacker )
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetShaftSpeedSection::IsValid()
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


    /// Jet Characteristics Section


    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SteeringAxisResponseDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SensorRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // Extension
        HamJet::Types::Width<HamJet::Types::HJTypes::Position>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( SteeringAxisResponseData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < SteeringAxisResponseDataBitCount() )
        {
            return false;
        }
        data.SensorRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.Extension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Position>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const SteeringAxisResponseData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SteeringAxisResponseData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::ReverseAxisResponseDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // SensorRatio
        HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
        // Extension
        HamJet::Types::Width<HamJet::Types::HJTypes::Position>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackData( ReverseAxisResponseData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < ReverseAxisResponseDataBitCount() )
        {
            return false;
        }
        data.SensorRatio = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker );
        data.Extension = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Position>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackData( const ReverseAxisResponseData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::ReverseAxisResponseData::IsValid()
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
    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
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
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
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
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::IsValid()
    {
        bool isValid = true;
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


    uint32_t JCUControlNodeRecord::ParametersSection::PropulsionLineSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Jet Axis Controller
        bitCount += JetAxisController.SectionBitCount();
        // Jet Oil Status
        bitCount += JetOilStatus.SectionBitCount();
        // Jet Shaft Speed
        bitCount += JetShaftSpeed.SectionBitCount();
        // Jet Characteristics
        bitCount += JetCharacteristics.SectionBitCount();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Jet Axis Controller
        if ( result )
        {
            result = JetAxisController.UnpackSection( unpacker );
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
        // Jet Characteristics
        if ( result )
        {
            result = JetCharacteristics.UnpackSection( unpacker );
        }
        return result;
    }
    void JCUControlNodeRecord::ParametersSection::PropulsionLineSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::PropulsionLineSection::IsValid()
    {
        bool isValid = true;
        // Jet Axis Controller
        if ( isValid )
        {
            isValid = JetAxisController.IsValid();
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
        // Jet Characteristics
        if ( isValid )
        {
            isValid = JetCharacteristics.IsValid();
        }
        return isValid;
    }
    /// End of Propulsion Line Section


    uint32_t JCUControlNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
        bitCount += PropulsionLine.SectionBitCount();
        return bitCount;
    }
    bool JCUControlNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Line
        if ( result )
        {
            result = PropulsionLine.UnpackSection( unpacker );
        }
        return result;
    }
    void JCUControlNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ParametersSection::IsValid()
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


    /// Configuration Section


    uint32_t JCUControlNodeRecord::ConfigurationSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // BearingOilPumpOutputIsFitted
        1 +
        // AuxiliaryHydraulicPumpInputIsFitted
        1 +
        // AuxiliaryHydraulicPumpOutputIsFitted
        1 +
        // ForcedWaterLubricationPumpInputIsFitted
        1;
        return bitCount;
    }
    bool JCUControlNodeRecord::ConfigurationSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.BearingOilPumpOutputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AuxiliaryHydraulicPumpInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.AuxiliaryHydraulicPumpOutputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        data.ForcedWaterLubricationPumpInputIsFitted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ConfigurationSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ConfigurationSection::LocalData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( BearingOilPumpOutputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.BearingOilPumpOutputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryHydraulicPumpInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.AuxiliaryHydraulicPumpInputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( AuxiliaryHydraulicPumpOutputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.AuxiliaryHydraulicPumpOutputIsFitted";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( ForcedWaterLubricationPumpInputIsFitted );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: Configuration:Local.ForcedWaterLubricationPumpInputIsFitted";
            }
        }
        return isValid;
    }
    uint32_t JCUControlNodeRecord::ConfigurationSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool JCUControlNodeRecord::ConfigurationSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void JCUControlNodeRecord::ConfigurationSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ConfigurationSection::IsValid()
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


    uint32_t JCUControlNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool JCUControlNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void JCUControlNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t JCUControlNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool JCUControlNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void JCUControlNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool JCUControlNodeRecord::ContextSection::IsValid()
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


