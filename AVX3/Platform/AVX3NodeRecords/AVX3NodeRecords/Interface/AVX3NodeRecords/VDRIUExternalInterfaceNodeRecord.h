/// Node Record for a VDRIUExternalInterface Node
///
/// @file VDRIUExternalInterfaceNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/VDRIUExternalInterfaceNodeRecord.h Definitions/VDRIUExternalInterfaceNodeRecord.xml
///
/// @file VDRIUExternalInterfaceNodeRecord.h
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
// PENDING: #6678 This is included especially for VDRIUExternalInterface.
//          In the future we may look at scanning the types used in node record, and then dynamically includes different types.
#include "NMEA0183Types/Types.h"


// Defines & Macros


// Types
namespace AVX3
{
    class VDRIUExternalInterfaceNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 255;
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
                HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                HamJet::Types::HJTypes::JetRole JetRole = HamJet::Types::Default<HamJet::Types::HJTypes::JetRole>();
                bool ShaftEngagementControlIsFitted;
                HamJet::Types::AVX3Types::DesignReference SteeringJetControlUnitDesignReference;
                HamJet::Types::AVX3Types::DesignReference ReverseJetControlUnitDesignReference;
                bool FFSIsFitted;
                bool IsValid();
            };
            static const uint32_t MaximumPropulsionLineCount = 4;
            static const uint32_t PropulsionLineCountWidth = 4;
            uint8_t PropulsionLineCount;
            PropulsionLineData PropulsionLine[MaximumPropulsionLineCount];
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
            /// Propulsion Line
            uint32_t PropulsionLineDataBitCount() const;
            void PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Remote Controller
            uint32_t RemoteControllerDataBitCount() const;
            void PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Area Section
            struct AreaSection
            {
                /// Data for Area Section


                /// Packing/Unpacking functions for Data in Area Section:


                /// Packing/Unpacking functions for Area Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumAreaCount = 6;
            static const uint32_t AreaCountWidth = 4;
            uint8_t AreaCount;
            AreaSection Area[MaximumAreaCount];
            /// End of Area Section


            /// Control Station Section
            struct ControlStationSection
            {
                /// Data for Control Station Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ConfigurationData
                {
                    HamJet::Types::HJTypes::ControlStationName Name = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
                    bool IsValid();
                };
                ConfigurationData Configuration;
                /// Packing/Unpacking functions for Data in Control Station Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Control Station Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumControlStationCount = 6;
            static const uint32_t ControlStationCountWidth = 4;
            uint8_t ControlStationCount;
            ControlStationSection ControlStation[MaximumControlStationCount];
            /// End of Control Station Section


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
            struct VoyageDataRecorderInterfaceData
            {
                HamJet::Types::HJTypes::FrequencyHigh BaudRate;
                HamJet::Types::NMEA0183Types::TalkerID TalkerIdentifier = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TalkerID>();
                HamJet::Types::AVX3Types::VoyageDataReportMode ReportMode = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataReportMode>();
                bool IsValid();
            };
            VoyageDataRecorderInterfaceData VoyageDataRecorderInterface;
            struct SentenceRatesData
            {
                HamJet::Types::AVX3Types::VoyageDataSentenceRate ALRAlarm = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate PRCPropulsionRemoteControl = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate RPMRevolutionPerMinute = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate RORRudderOrderAngle = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate RSARudderSensorAngle = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRJetBearingOilSwitchTemp = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRJetBearingOilPT100Temp = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRJetHydraulicOil = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRFeedback = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRDemand = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate ZDATimeAndDate = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate FLTActiveFault = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate JSNJetSensorData = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate RRCJetSteeringDemand = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate RSXJetSteeringFeedback = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate FFIFireFighting = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate SMPStationMapping = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                HamJet::Types::AVX3Types::VoyageDataSentenceRate SVRSystemVersion = HamJet::Types::Default<HamJet::Types::AVX3Types::VoyageDataSentenceRate>();
                bool IsValid();
            };
            SentenceRatesData SentenceRates;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Voyage Data Recorder Interface
            uint32_t VoyageDataRecorderInterfaceDataBitCount() const;
            void PackData( const VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Sentence Rates
            uint32_t SentenceRatesDataBitCount() const;
            void PackData( const SentenceRatesData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( SentenceRatesData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Packing/Unpacking functions for Data in Configuration Section:


            /// Packing/Unpacking functions for Configuration Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ConfigurationSection Configuration;
        /// End of Configuration Section


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t VDRIUExternalInterfaceNodeRecordSize  = sizeof( VDRIUExternalInterfaceNodeRecord );
}
// namespace AVX3


