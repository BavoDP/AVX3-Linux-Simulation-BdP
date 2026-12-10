/// Node Record for a SDUConsole Node
///
/// @file SDUConsoleNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/SDUConsoleNodeRecord.h Definitions/SDUConsoleNodeRecord.xml
///
/// @file SDUConsoleNodeRecord.h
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
    class SDUConsoleNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 12;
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
                bool ShaftEngagementControlIsFitted;
                HamJet::Types::AVX3Types::SoftkeyInstance ShaftEngagementSoftkey;
                bool IsValid();
            };
            static const uint32_t MaximumPropulsionLineCount = 6;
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
            struct AssociatedAlarmAckOrSilenceHMIData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool AssociatedAlarmAckOrSilenceHMIIsFitted;
            AssociatedAlarmAckOrSilenceHMIData AssociatedAlarmAckOrSilenceHMI;
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Propulsion Line
            uint32_t PropulsionLineDataBitCount() const;
            void PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Remote Controller
            uint32_t RemoteControllerDataBitCount() const;
            void PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Associated Alarm Ack Or Silence HMI
            uint32_t AssociatedAlarmAckOrSilenceHMIDataBitCount() const;
            void PackData( const AssociatedAlarmAckOrSilenceHMIData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AssociatedAlarmAckOrSilenceHMIData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Binding Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        BindingSection Binding;
        /// End of Binding Section


        /// Configuration Section
        struct ConfigurationSection
        {
            /// Data for Configuration Section
            struct VesselData
            {
                bool SDUBackupIsFitted;
                HamJet::Types::HJTypes::VesselPropulsionType PropulsionType = HamJet::Types::Default<HamJet::Types::HJTypes::VesselPropulsionType>();
                bool HybridBoostModeIsFitted;
                bool HybridGenerationModeIsFitted;
                bool HybridAutomaticModeIsFitted;
                bool IsValid();
            };
            VesselData Vessel;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Vessel
            uint32_t VesselDataBitCount() const;
            void PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Configuration Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ConfigurationSection Configuration;
        /// End of Configuration Section


        /// Parameters Section
        struct ParametersSection
        {
            /// Data for Parameters Section
            struct SounderData
            {
                bool Disabled;
                bool IsValid();
            };
            SounderData Sounder;
            struct LoggingData
            {
                bool DisableVesselPositionData;
                bool IsValid();
            };
            LoggingData Logging;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Sounder
            uint32_t SounderDataBitCount() const;
            void PackData( const SounderData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( SounderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Logging
            uint32_t LoggingDataBitCount() const;
            void PackData( const LoggingData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LoggingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                HamJet::Types::HJTypes::AreaIndex AreaIndex;
                bool IsValid();
            };
            LocalData Local;
            struct LocalOperatingPositionData
            {
                HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
                HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex;
                HamJet::Types::AVX3Types::OperatorHMIRole Role = HamJet::Types::Default<HamJet::Types::AVX3Types::OperatorHMIRole>();
                bool IsValid();
            };
            bool LocalOperatingPositionIsFitted;
            LocalOperatingPositionData LocalOperatingPosition;
            struct LocalEngineeringStationData
            {
                HamJet::Types::HJTypes::EngineeringStationRole Role = HamJet::Types::Default<HamJet::Types::HJTypes::EngineeringStationRole>();
                bool IsValid();
            };
            bool LocalEngineeringStationIsFitted;
            LocalEngineeringStationData LocalEngineeringStation;
            /// Packing/Unpacking functions for Data in Context Section:
            /// Local
            uint32_t LocalDataBitCount() const;
            void PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Local Operating Position
            uint32_t LocalOperatingPositionDataBitCount() const;
            void PackData( const LocalOperatingPositionData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalOperatingPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Local Engineering Station
            uint32_t LocalEngineeringStationDataBitCount() const;
            void PackData( const LocalEngineeringStationData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalEngineeringStationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
    static constexpr uint32_t SDUConsoleNodeRecordSize  = sizeof( SDUConsoleNodeRecord );
}
// namespace AVX3


