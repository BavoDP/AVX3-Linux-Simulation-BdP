/// Node Record for a PCXUInputOutput Node
///
/// @file PCXUInputOutputNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/PCXUInputOutputNodeRecord.h Definitions/PCXUInputOutputNodeRecord.xml
///
/// @file PCXUInputOutputNodeRecord.h
/// @generated
///


#pragma once
// Includes
#include <stdint.h>
#include "HJDataUtilities/IPackable.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"


// Defines & Macros


// Types
namespace AVX3
{
    class PCXUInputOutputNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 1;
        static const char* pInvalidContentDescription;
        /// @see IPackable::EncodedSize
        /// Note this EncodedSize calculates the size based off the current state of the NodeRecord data.
        /// This will differ based on sizes of arrays and optional data.
        /// Calling this before all Count and Option fields are set will give an undefined result
        ///
        uint32_t EncodedSize() const override;
        /// @see IPackable::PackIntoBytes
        /// Not implemented for C++
        ///
        int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override;
        /// @see IPackable::UnpackFromBytes
        ///
        bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override;
        /// Validate the counts and that all data fields are Valid in the NodeRecord once it is unpacked.
        /// Checking before it is unpacked will check against whatever values are currently in memory.
        /// All *Count values are checked against the maximum. This isn't foolproof and
        /// will result in false negatives, but it won't cause false positives, and will
        /// provide protection against corrupted or badly formatted data.
        ///
        bool IsValid();
public:
        /// Vessel Section
        struct VesselSection
        {
            /// Data for Vessel Section
            struct IdentityData
            {
                HamJet::Types::HJTypes::Key32 VesselKey;
                bool IsValid();
            };
            IdentityData Identity;
            /// Packing/Unpacking functions for Data in Vessel Section:
            /// Identity
            uint32_t IdentityDataBitCount() const;
            void PackData( const IdentityData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( IdentityData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Vessel Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        VesselSection Vessel;
        /// End of Vessel Section


        /// Binding Section
        struct BindingSection
        {
            /// Data for Binding Section
            struct PropulsionLineData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            PropulsionLineData PropulsionLine;
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Propulsion Line
            uint32_t PropulsionLineDataBitCount() const;
            void PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Binding Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        BindingSection Binding;
        /// End of Binding Section


        /// Parameters Section
        struct ParametersSection
        {
            /// Data for Parameters Section


            /// Packing/Unpacking functions for Data in Parameters Section:


            /// Analog IOs Section
            struct AnalogIOsSection
            {
                /// Data for Analog IOs Section
                struct OutputData
                {
                    HamJet::Types::HJTypes::AnalogIOType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogIOType>();
                    HamJet::Types::HJTypes::Voltage VoltageMinimum;
                    HamJet::Types::HJTypes::Voltage VoltageMaximum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
                    HamJet::Types::HJTypes::Voltage FrequencyVoltage;
                    HamJet::Types::HJTypes::PercentageUnipolar FrequencyDutyCycle;
                    HamJet::Types::HJTypes::Frequency FrequencyMinimum;
                    HamJet::Types::HJTypes::Frequency FrequencyMaximum;
                    HamJet::Types::HJTypes::Voltage PWMVoltage;
                    HamJet::Types::HJTypes::Frequency PWMFrequency;
                    HamJet::Types::HJTypes::PercentageUnipolar PWMMinimum;
                    HamJet::Types::HJTypes::PercentageUnipolar PWMMaximum;
                    bool IsValid();
                };
                static const uint32_t MaximumOutputCount = 2;
                static const uint32_t OutputCountWidth = 4;
                uint8_t OutputCount;
                OutputData Output[MaximumOutputCount];
                struct InputData
                {
                    HamJet::Types::HJTypes::AnalogIOType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogIOType>();
                    HamJet::Types::HJTypes::Voltage VoltageMinimum;
                    HamJet::Types::HJTypes::Voltage VoltageMaximum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
                    bool IsValid();
                };
                static const uint32_t MaximumInputCount = 4;
                static const uint32_t InputCountWidth = 4;
                uint8_t InputCount;
                InputData Input[MaximumInputCount];
                /// Packing/Unpacking functions for Data in Analog IOs Section:
                /// Output
                uint32_t OutputDataBitCount() const;
                void PackData( const OutputData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( OutputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Input
                uint32_t InputDataBitCount() const;
                void PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Analog IOs Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            AnalogIOsSection AnalogIOs;
            /// End of Analog IOs Section


            /// Packing/Unpacking functions for Parameters Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ParametersSection Parameters;
        /// End of Parameters Section


        /// Context Section
        struct ContextSection
        {
            /// Data for Context Section
            struct LocalData
            {
                HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                bool IsValid();
            };
            LocalData Local;
            /// Packing/Unpacking functions for Data in Context Section:
            /// Local
            uint32_t LocalDataBitCount() const;
            void PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Context Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ContextSection Context;
        /// End of Context Section


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t PCXUInputOutputNodeRecordSize  = sizeof( PCXUInputOutputNodeRecord );
}
// namespace AVX3


