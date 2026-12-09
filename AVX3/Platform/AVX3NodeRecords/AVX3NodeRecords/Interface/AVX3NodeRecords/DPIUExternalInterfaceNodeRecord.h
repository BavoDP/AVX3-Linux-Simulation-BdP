/// Node Record for a DPIUExternalInterface Node
///
/// @file DPIUExternalInterfaceNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/DPIUExternalInterfaceNodeRecord.h Definitions/DPIUExternalInterfaceNodeRecord.xml
///
/// @file DPIUExternalInterfaceNodeRecord.h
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
    class DPIUExternalInterfaceNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 2;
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
            struct HandshakeSignalsData
            {
                HamJet::Types::HJTypes::ValidatedUInt4 EnableInputDIO;
                HamJet::Types::HJTypes::ValidatedUInt4 AllowedOutputDIO;
                HamJet::Types::HJTypes::ValidatedUInt4 AvailableOutputDIO;
                HamJet::Types::HJTypes::ValidatedUInt4 ReadyOutputDIO;
                HamJet::Types::HJTypes::ValidatedUInt4 InputPowerSourceRelay;
                bool IsValid();
            };
            HandshakeSignalsData HandshakeSignals;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Handshake Signals
            uint32_t HandshakeSignalsDataBitCount() const;
            void PackData( const HandshakeSignalsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( HandshakeSignalsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Demand Signals Section
            struct DemandSignalsSection
            {
                /// Data for Demand Signals Section
                struct AllocationData
                {
                    HamJet::Types::HJTypes::ValidatedUInt4 AzimuthDemandAIN;
                    HamJet::Types::HJTypes::ValidatedUInt4 MagnitudeDemandAIN;
                    bool IsValid();
                };
                AllocationData Allocation;
                struct AzimuthDemandData
                {
                    HamJet::Types::HJTypes::AnalogIOType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogIOType>();
                    HamJet::Types::HJTypes::Voltage VoltageMinimum;
                    HamJet::Types::HJTypes::Voltage VoltageMaximum;
                    HamJet::Types::HJTypes::Voltage VoltageOORLowLimit;
                    HamJet::Types::HJTypes::Voltage VoltageOORHighLimit;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentOORLowLimit;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentOORHighLimit;
                    bool IsValid();
                };
                AzimuthDemandData AzimuthDemand;
                struct MagnitudeDemandData
                {
                    HamJet::Types::HJTypes::AnalogIOType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogIOType>();
                    HamJet::Types::HJTypes::Voltage VoltageMinimum;
                    HamJet::Types::HJTypes::Voltage VoltageMaximum;
                    HamJet::Types::HJTypes::Voltage VoltageOORLowLimit;
                    HamJet::Types::HJTypes::Voltage VoltageOORHighLimit;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentOORLowLimit;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentOORHighLimit;
                    bool IsValid();
                };
                MagnitudeDemandData MagnitudeDemand;
                /// Packing/Unpacking functions for Data in Demand Signals Section:
                /// Allocation
                uint32_t AllocationDataBitCount() const;
                void PackData( const AllocationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( AllocationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Azimuth Demand
                uint32_t AzimuthDemandDataBitCount() const;
                void PackData( const AzimuthDemandData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( AzimuthDemandData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Magnitude Demand
                uint32_t MagnitudeDemandDataBitCount() const;
                void PackData( const MagnitudeDemandData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( MagnitudeDemandData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Demand Signals Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            DemandSignalsSection DemandSignals;
            /// End of Demand Signals Section


            /// Feedback Signals Section
            struct FeedbackSignalsSection
            {
                /// Data for Feedback Signals Section
                struct AllocationData
                {
                    HamJet::Types::HJTypes::ValidatedUInt4 AzimuthFeedbackAOUT;
                    HamJet::Types::HJTypes::ValidatedUInt4 MagnitudeFeedbackAOUT;
                    bool IsValid();
                };
                AllocationData Allocation;
                struct AzimuthFeedbackData
                {
                    HamJet::Types::HJTypes::AnalogIOType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogIOType>();
                    HamJet::Types::HJTypes::Voltage VoltageMinimum;
                    HamJet::Types::HJTypes::Voltage VoltageMaximum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
                    bool IsValid();
                };
                AzimuthFeedbackData AzimuthFeedback;
                struct MagnitudeFeedbackData
                {
                    HamJet::Types::HJTypes::AnalogIOType Type = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogIOType>();
                    HamJet::Types::HJTypes::Voltage VoltageMinimum;
                    HamJet::Types::HJTypes::Voltage VoltageMaximum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
                    HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
                    bool IsValid();
                };
                MagnitudeFeedbackData MagnitudeFeedback;
                /// Packing/Unpacking functions for Data in Feedback Signals Section:
                /// Allocation
                uint32_t AllocationDataBitCount() const;
                void PackData( const AllocationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( AllocationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Azimuth Feedback
                uint32_t AzimuthFeedbackDataBitCount() const;
                void PackData( const AzimuthFeedbackData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( AzimuthFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Magnitude Feedback
                uint32_t MagnitudeFeedbackDataBitCount() const;
                void PackData( const MagnitudeFeedbackData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( MagnitudeFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Feedback Signals Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            FeedbackSignalsSection FeedbackSignals;
            /// End of Feedback Signals Section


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
                HamJet::Types::HJTypes::DirectPropulsionControlPriority ControlPriority = HamJet::Types::Default<HamJet::Types::HJTypes::DirectPropulsionControlPriority>();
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
    static constexpr uint32_t DPIUExternalInterfaceNodeRecordSize  = sizeof( DPIUExternalInterfaceNodeRecord );
}
// namespace AVX3


