/// Node Record for a SDUAPI Node
///
/// @file SDUAPINodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/SDUAPINodeRecord.h Definitions/SDUAPINodeRecord.xml
///
/// @file SDUAPINodeRecord.h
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
    class SDUAPINodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 11;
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
            struct RemoteControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumRemoteControllerCount = 2;
            static const uint32_t RemoteControllerCountWidth = 4;
            uint8_t RemoteControllerCount;
            RemoteControllerData RemoteController[MaximumRemoteControllerCount];
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Remote Controller
            uint32_t RemoteControllerDataBitCount() const;
            void PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
            struct AutopilotInputData
            {
                HamJet::Types::HJTypes::AutopilotInputType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AutopilotInputType>();
                HamJet::Types::HJTypes::TimeIntervalShort BangBangInputSlewRate;
                HamJet::Types::HJTypes::VoltageBipolar AnalogInputPort;
                HamJet::Types::HJTypes::VoltageBipolar AnalogInputMid;
                HamJet::Types::HJTypes::VoltageBipolar AnalogInputStarboard;
                bool IsValid();
            };
            AutopilotInputData AutopilotInput;
            struct AutopilotFeedbackData
            {
                HamJet::Types::HJTypes::AutopilotFeedbackType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AutopilotFeedbackType>();
                HamJet::Types::HJTypes::VoltageBipolar VoltagePort;
                HamJet::Types::HJTypes::VoltageBipolar VoltageMid;
                HamJet::Types::HJTypes::VoltageBipolar VoltageStarboard;
                HamJet::Types::HJTypes::Frequency FrequencyPort;
                HamJet::Types::HJTypes::Frequency FrequencyMid;
                HamJet::Types::HJTypes::Frequency FrequencyStarboard;
                HamJet::Types::HJTypes::PercentageUnipolar DutyCyclePort;
                HamJet::Types::HJTypes::PercentageUnipolar DutyCycleMid;
                HamJet::Types::HJTypes::PercentageUnipolar DutyCycleStarboard;
                HamJet::Types::HJTypes::CurrentUltraLow CurrentPort;
                HamJet::Types::HJTypes::CurrentUltraLow CurrentMid;
                HamJet::Types::HJTypes::CurrentUltraLow CurrentStarboard;
                HamJet::Types::HJTypes::PercentageUnipolar OutputMonitorTolerance;
                HamJet::Types::HJTypes::AnalogOutputSource Source = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogOutputSource>();
                bool IsValid();
            };
            AutopilotFeedbackData AutopilotFeedback;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Autopilot Input
            uint32_t AutopilotInputDataBitCount() const;
            void PackData( const AutopilotInputData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AutopilotInputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Autopilot Feedback
            uint32_t AutopilotFeedbackDataBitCount() const;
            void PackData( const AutopilotFeedbackData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AutopilotFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Parameters Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ParametersSection Parameters;
        /// End of Parameters Section


        /// Configuration Section
        struct ConfigurationSection
        {
            /// Data for Configuration Section
            struct LocalData
            {
                bool AutopilotIsFitted;
                bool IsProvidingExtendedVesselIO;
                bool IsValid();
            };
            LocalData Local;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Local
            uint32_t LocalDataBitCount() const;
            void PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Configuration Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ConfigurationSection Configuration;
        /// End of Configuration Section


        /// Context Section
        struct ContextSection
        {
            /// Data for Context Section


            /// Packing/Unpacking functions for Data in Context Section:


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
    static constexpr uint32_t SDUAPINodeRecordSize  = sizeof( SDUAPINodeRecord );
}
// namespace AVX3


