/// Node Record for a LCULocalControl Node
///
/// @file LCULocalControlNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/LCULocalControlNodeRecord.h Definitions/LCULocalControlNodeRecord.xml
///
/// @file LCULocalControlNodeRecord.h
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
    class LCULocalControlNodeRecord : public HamJet::Data::Utilities::IPackable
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
                bool GearboxIsFitted;
                bool ShaftEngagementControlIsFitted;
                bool GearboxBackflushIsFitted;
                bool ElectricBackflushIsFitted;
                bool FFSIsFitted;
                bool IsValid();
            };
            PropulsionLineData PropulsionLine;
            struct JetControllerData
            {
                HamJet::Types::AVX3Types::DesignReference SteeringBearingUnitDesignReference;
                HamJet::Types::AVX3Types::DesignReference ReverseHydraulicUnitDesignReference;
                bool IsValid();
            };
            bool JetControllerIsFitted;
            JetControllerData JetController;
            struct ElectricMachineInterfaceData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool ElectricMachineInterfaceIsFitted;
            ElectricMachineInterfaceData ElectricMachineInterface;
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Propulsion-Line
            uint32_t PropulsionLineDataBitCount() const;
            void PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Jet Controller
            uint32_t JetControllerDataBitCount() const;
            void PackData( const JetControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( JetControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electric Machine Interface
            uint32_t ElectricMachineInterfaceDataBitCount() const;
            void PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
            struct LocalData
            {
                HamJet::Types::HJTypes::VesselPropulsionType PropulsionType = HamJet::Types::Default<HamJet::Types::HJTypes::VesselPropulsionType>();
                HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration = HamJet::Types::Default<HamJet::Types::HJTypes::ShaftBrakeConfiguration>();
                HamJet::Types::HJTypes::JetRole JetRole = HamJet::Types::Default<HamJet::Types::HJTypes::JetRole>();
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


        /// Parameters Section
        struct ParametersSection
        {
            /// Data for Parameters Section
            struct GearboxControlData
            {
                HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime;
                bool IsValid();
            };
            GearboxControlData GearboxControl;
            struct SounderData
            {
                bool Disabled;
                bool IsValid();
            };
            SounderData Sounder;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Gearbox Control
            uint32_t GearboxControlDataBitCount() const;
            void PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Sounder
            uint32_t SounderDataBitCount() const;
            void PackData( const SounderData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( SounderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Parameters Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ParametersSection Parameters;
        /// End of Parameters Section


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t LCULocalControlNodeRecordSize  = sizeof( LCULocalControlNodeRecord );
}
// namespace AVX3


