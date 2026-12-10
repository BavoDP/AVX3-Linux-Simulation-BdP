/// Node Record for a PCXUInputOutput Node
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.cpp.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Source/Generated/PCXUInputOutputNodeRecord.cpp Definitions/PCXUInputOutputNodeRecord.xml
///


// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3NodeRecords/PCXUInputOutputNodeRecord.h"


// Defines & Macros
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
// Types
namespace AVX3
{ const char* PCXUInputOutputNodeRecord::pInvalidContentDescription;
    uint32_t PCXUInputOutputNodeRecord::EncodedSize() const
    {
        uint32_t bitCount = 0;
        // Vessel
        bitCount += Vessel.SectionBitCount();
        // Binding
        bitCount += Binding.SectionBitCount();
        // Parameters
        bitCount += Parameters.SectionBitCount();
        // Context
        bitCount += Context.SectionBitCount();
        return Ceil<uint32_t>(bitCount, 8);
    }
    bool PCXUInputOutputNodeRecord::UnpackFromBytes(const uint8_t* pbuffer, uint32_t bufferLength)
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
        // Context
        if ( result )
        {
            result = Context.UnpackSection( unpacker );
        }
        return result;
    }
    int32_t PCXUInputOutputNodeRecord::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferLength) const
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
        return 0;
    }
    bool PCXUInputOutputNodeRecord::IsValid()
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
        // Context
        if ( isValid )
        {
            isValid = Context.IsValid();
        }
        return isValid;
    }
    /// Vessel Section


    uint32_t PCXUInputOutputNodeRecord::VesselSection::IdentityDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // VesselKey
        HamJet::Types::Width<HamJet::Types::HJTypes::Key32>();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::VesselSection::UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < IdentityDataBitCount() )
        {
            return false;
        }
        data.VesselKey = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Key32>( unpacker );
        return true;
    }
    void PCXUInputOutputNodeRecord::VesselSection::PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::VesselSection::IdentityData::IsValid()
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
    uint32_t PCXUInputOutputNodeRecord::VesselSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Identity
        bitCount += IdentityDataBitCount();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::VesselSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Identity
        if ( result )
        {
            result = UnpackData( Identity, unpacker );
        }
        return result;
    }
    void PCXUInputOutputNodeRecord::VesselSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::VesselSection::IsValid()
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


    uint32_t PCXUInputOutputNodeRecord::BindingSection::PropulsionLineDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // UnitDesignReference
        HamJet::Types::Width<HamJet::Types::AVX3Types::DesignReference>();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::BindingSection::UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < PropulsionLineDataBitCount() )
        {
            return false;
        }
        data.UnitDesignReference = HamJet::Types::UnpackFrom<HamJet::Types::AVX3Types::DesignReference>( unpacker );
        return true;
    }
    void PCXUInputOutputNodeRecord::BindingSection::PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::BindingSection::PropulsionLineData::IsValid()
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
    uint32_t PCXUInputOutputNodeRecord::BindingSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Propulsion Line
        bitCount += PropulsionLineDataBitCount();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::BindingSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Propulsion Line
        if ( result )
        {
            result = UnpackData( PropulsionLine, unpacker );
        }
        return result;
    }
    void PCXUInputOutputNodeRecord::BindingSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::BindingSection::IsValid()
    {
        bool isValid = true;
        // Propulsion Line
        if ( isValid )
        {
            isValid = PropulsionLine.IsValid();
        }
        return isValid;
    }
    /// End of Binding Section


    /// Parameters Section


    /// Analog IOs Section


    uint32_t PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogIOType>() +
        // VoltageMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // CurrentMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // FrequencyVoltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // FrequencyDutyCycle
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // FrequencyMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // FrequencyMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // PWMVoltage
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // PWMFrequency
        HamJet::Types::Width<HamJet::Types::HJTypes::Frequency>() +
        // PWMMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
        // PWMMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::UnpackData( OutputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < OutputDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogIOType>( unpacker );
        data.VoltageMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.CurrentMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.FrequencyVoltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.FrequencyDutyCycle = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.FrequencyMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.FrequencyMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.PWMVoltage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.PWMFrequency = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Frequency>( unpacker );
        data.PWMMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        data.PWMMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker );
        return true;
    }
    void PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::PackData( const OutputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.VoltageMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.VoltageMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.CurrentMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.CurrentMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyVoltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.FrequencyVoltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyDutyCycle );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.FrequencyDutyCycle";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.FrequencyMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( FrequencyMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.FrequencyMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PWMVoltage );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.PWMVoltage";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PWMFrequency );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.PWMFrequency";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PWMMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.PWMMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( PWMMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Output.PWMMaximum";
            }
        }
        return isValid;
    }
    uint32_t PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::InputDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Type
        HamJet::Types::Width<HamJet::Types::HJTypes::AnalogIOType>() +
        // VoltageMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // VoltageMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::Voltage>() +
        // CurrentMinimum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>() +
        // CurrentMaximum
        HamJet::Types::Width<HamJet::Types::HJTypes::CurrentUltraLow>();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < InputDataBitCount() )
        {
            return false;
        }
        data.Type = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AnalogIOType>( unpacker );
        data.VoltageMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.VoltageMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Voltage>( unpacker );
        data.CurrentMinimum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        data.CurrentMaximum = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::CurrentUltraLow>( unpacker );
        return true;
    }
    void PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::InputData::IsValid()
    {
        bool isValid = true;
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( Type );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Input.Type";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Input.VoltageMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( VoltageMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Input.VoltageMaximum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMinimum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Input.CurrentMinimum";
            }
        }
        if ( isValid )
        {
            isValid = HamJet::Types::IsValid( CurrentMaximum );
            if ( !isValid )
            {
                pInvalidContentDescription = "Invalid: AnalogIOs:Input.CurrentMaximum";
            }
        }
        return isValid;
    }
    uint32_t PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Output
        bitCount += OutputCountWidth;
        for (uint32_t i=0; i < OutputCount; i++)
        {
            bitCount += OutputDataBitCount();
        }
        // Input
        bitCount += InputCountWidth;
        for (uint32_t i=0; i < InputCount; i++)
        {
            bitCount += InputDataBitCount();
        }
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Output
        if ( result )
        {
            result = (unpacker.RemainingBits() >= OutputCountWidth);
            OutputCount = result ? HamJet::Types::UnpackFrom<uint8_t, OutputCountWidth>( unpacker ) : 0;
            if ( OutputCount > MaximumOutputCount )
            {
                // Don't unpack anything, this NodeRecord won't validate anyway
            }
            else
            {
                for (uint32_t i=0; i < OutputCount && result; i++)
                {
                    result = UnpackData( Output[i], unpacker );
                }
            }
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
    void PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::IsValid()
    {
        bool isValid = true;
        // Output
        if ( ( OutputCount > MaximumOutputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Output
            isValid = false;
            pInvalidContentDescription = "Invalid: AnalogIOs:OutputCount";
        }
        else
        {
            for( uint32_t i=0; ( i < OutputCount ) && isValid; i++ )
            {
                isValid = Output[i].IsValid();
            }
        }
        // Input
        if ( ( InputCount > MaximumInputCount ) && isValid)
        {
            // Data specifies more than the maximum count of Input
            isValid = false;
            pInvalidContentDescription = "Invalid: AnalogIOs:InputCount";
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
    /// End of Analog IOs Section


    uint32_t PCXUInputOutputNodeRecord::ParametersSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Analog IOs
        bitCount += AnalogIOs.SectionBitCount();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Analog IOs
        if ( result )
        {
            result = AnalogIOs.UnpackSection( unpacker );
        }
        return result;
    }
    void PCXUInputOutputNodeRecord::ParametersSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::ParametersSection::IsValid()
    {
        bool isValid = true;
        // Analog IOs
        if ( isValid )
        {
            isValid = AnalogIOs.IsValid();
        }
        return isValid;
    }
    /// End of Parameters Section


    /// Context Section


    uint32_t PCXUInputOutputNodeRecord::ContextSection::LocalDataBitCount() const
    {
        constexpr uint32_t bitCount =
        // Location
        HamJet::Types::Width<HamJet::Types::HJTypes::PropulsionLineLocation>();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::ContextSection::UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker )
    {
        if ( unpacker.RemainingBits() < LocalDataBitCount() )
        {
            return false;
        }
        data.Location = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PropulsionLineLocation>( unpacker );
        return true;
    }
    void PCXUInputOutputNodeRecord::ContextSection::PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::ContextSection::LocalData::IsValid()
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
    uint32_t PCXUInputOutputNodeRecord::ContextSection::SectionBitCount() const
    {
        uint32_t bitCount = 0;
        // Local
        bitCount += LocalDataBitCount();
        return bitCount;
    }
    bool PCXUInputOutputNodeRecord::ContextSection::UnpackSection( Unpacker& unpacker )
    {
        bool result = true;
        // Local
        if ( result )
        {
            result = UnpackData( Local, unpacker );
        }
        return result;
    }
    void PCXUInputOutputNodeRecord::ContextSection::PackSection( Packer& packer )
    {
        // Not implemented for C++
        _DEBUG_ASSERT_(false);
    }
    bool PCXUInputOutputNodeRecord::ContextSection::IsValid()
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


