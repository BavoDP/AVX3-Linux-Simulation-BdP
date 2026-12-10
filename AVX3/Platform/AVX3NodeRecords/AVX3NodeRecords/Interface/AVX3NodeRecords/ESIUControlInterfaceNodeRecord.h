/// Node Record for a ESIUControlInterface Node
///
/// @file ESIUControlInterfaceNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h Definitions/ESIUControlInterfaceNodeRecord.xml
///
/// @file ESIUControlInterfaceNodeRecord.h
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
// PENDING: This is included especially for ESIUControlInterface.
//          In the future we may look at scanning the types used in node record, and then dynamically includes different types.
//          Or just hook up a command line argument, the same as Protocol CodeGen.
#include "XCTypes/Types.h"
#include "DanfossECSTypes/Types.h"
#include "CorvusESSTypes/Types.h"


// Defines & Macros


// Types
namespace AVX3
{
    class ESIUControlInterfaceNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 5;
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


            /// Packing/Unpacking functions for Data in Binding Section:


            /// AVX3 Section
            struct AVX3Section
            {
                /// Data for AVX3 Section
                struct PropulsionLineData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                    HamJet::Types::HJTypes::JetRole JetRole = HamJet::Types::Default<HamJet::Types::HJTypes::JetRole>();
                    bool ShaftEngagementControlIsFitted;
                    HamJet::Types::HJTypes::CountShorter InverterCount;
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
                /// Packing/Unpacking functions for Data in AVX3 Section:
                /// Propulsion-Line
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


                /// Packing/Unpacking functions for AVX3 Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            AVX3Section AVX3;
            /// End of AVX3 Section


            /// XCP Electrical System Section
            struct XCPElectricalSystemSection
            {
                /// Data for XCP Electrical System Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
                    bool IsValid();
                };
                ContextData Context;
                struct ElectricalSystemControllerData
                {
                    bool AlarmIndicationIsFitted;
                    bool IsValid();
                };
                ElectricalSystemControllerData ElectricalSystemController;
                struct ElectricPropulsionLineData
                {
                    HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                    bool AlarmIndicationIsFitted;
                    bool GearboxInterlockIsFitted;
                    bool IsValid();
                };
                static const uint32_t MaximumElectricPropulsionLineCount = 4;
                static const uint32_t ElectricPropulsionLineCountWidth = 4;
                uint8_t ElectricPropulsionLineCount;
                ElectricPropulsionLineData ElectricPropulsionLine[MaximumElectricPropulsionLineCount];
                struct EnergyStorageSystemData
                {
                    bool IsValid();
                };
                bool EnergyStorageSystemIsFitted;
                EnergyStorageSystemData EnergyStorageSystem;
                /// Packing/Unpacking functions for Data in XCP Electrical System Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electrical System Controller
                uint32_t ElectricalSystemControllerDataBitCount() const;
                void PackData( const ElectricalSystemControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ElectricalSystemControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electric Propulsion-Line
                uint32_t ElectricPropulsionLineDataBitCount() const;
                void PackData( const ElectricPropulsionLineData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ElectricPropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Energy Storage System
                uint32_t EnergyStorageSystemDataBitCount() const;
                void PackData( const EnergyStorageSystemData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( EnergyStorageSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for XCP Electrical System Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            bool XCPElectricalSystemIsFitted;
            XCPElectricalSystemSection XCPElectricalSystem;
            /// End of XCP Electrical System Section


            /// Danfoss ECS Section
            struct DanfossECSSection
            {
                /// Data for Danfoss ECS Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
                    bool IsValid();
                };
                ContextData Context;
                struct ConfigurationData
                {
                    bool UseHoldingRegistersForReadOnly;
                    bool IsValid();
                };
                ConfigurationData Configuration;
                struct V1BatteryStringGroupData
                {
                    HamJet::Types::DanfossECSTypes::V1BatteryStringGroupLayoutBinding Layout;
                    bool IsValid();
                };
                bool V1BatteryStringGroupIsFitted;
                V1BatteryStringGroupData V1BatteryStringGroup;
                struct V2BatteryStringGroupData
                {
                    HamJet::Types::DanfossECSTypes::V2BatteryStringGroupLayoutBinding Layout;
                    bool IsValid();
                };
                bool V2BatteryStringGroupIsFitted;
                V2BatteryStringGroupData V2BatteryStringGroup;
                struct V1DCDCConverterData
                {
                    HamJet::Types::DanfossECSTypes::V1DCDCConverterLayoutBinding Layout;
                    bool IsValid();
                };
                bool V1DCDCConverterIsFitted;
                V1DCDCConverterData V1DCDCConverter;
                struct V2DCDCConverterData
                {
                    HamJet::Types::DanfossECSTypes::V2DCDCConverterLayoutBinding Layout;
                    bool IsValid();
                };
                bool V2DCDCConverterIsFitted;
                V2DCDCConverterData V2DCDCConverter;
                struct V1InverterData
                {
                    HamJet::Types::DanfossECSTypes::V1InverterLayoutBinding Layout;
                    bool IsValid();
                };
                bool V1InverterIsFitted;
                V1InverterData V1Inverter;
                struct V2InverterData
                {
                    HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding Layout1;
                    HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding Layout2;
                    bool IsValid();
                };
                bool V2InverterIsFitted;
                V2InverterData V2Inverter;
                struct V2HouseInverterData
                {
                    HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding Layout1;
                    HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding Layout2;
                    bool IsValid();
                };
                bool V2HouseInverterIsFitted;
                V2HouseInverterData V2HouseInverter;
                struct EditronControlSystemData
                {
                    HamJet::Types::DanfossECSTypes::EditronControlSystemBinding2 Binding;
                    bool IsValid();
                };
                static const uint32_t MaximumEditronControlSystemCount = 1;
                static const uint32_t EditronControlSystemCountWidth = 4;
                uint8_t EditronControlSystemCount;
                EditronControlSystemData EditronControlSystem[MaximumEditronControlSystemCount];
                /// Packing/Unpacking functions for Data in Danfoss ECS Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V1 Battery String Group
                uint32_t V1BatteryStringGroupDataBitCount() const;
                void PackData( const V1BatteryStringGroupData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V1BatteryStringGroupData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V2 Battery String Group
                uint32_t V2BatteryStringGroupDataBitCount() const;
                void PackData( const V2BatteryStringGroupData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V2BatteryStringGroupData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V1 DC-DC Converter
                uint32_t V1DCDCConverterDataBitCount() const;
                void PackData( const V1DCDCConverterData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V1DCDCConverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V2 DC-DC Converter
                uint32_t V2DCDCConverterDataBitCount() const;
                void PackData( const V2DCDCConverterData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V2DCDCConverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V1 Inverter
                uint32_t V1InverterDataBitCount() const;
                void PackData( const V1InverterData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V1InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V2 Inverter
                uint32_t V2InverterDataBitCount() const;
                void PackData( const V2InverterData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V2InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// V2 House Inverter
                uint32_t V2HouseInverterDataBitCount() const;
                void PackData( const V2HouseInverterData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( V2HouseInverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Editron Control System
                uint32_t EditronControlSystemDataBitCount() const;
                void PackData( const EditronControlSystemData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( EditronControlSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electric Propulsion Line Section
                struct ElectricPropulsionLineSection
                {
                    /// Data for Electric Propulsion Line Section
                    struct BindingData
                    {
                        HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                        HamJet::Types::DanfossECSTypes::ElectricPropulsionLineBinding2 ElectricPropulsionLine;
                        HamJet::Types::DanfossECSTypes::ElectricMachineBinding ElectricMachine;
                        bool IsValid();
                    };
                    BindingData Binding;
                    struct InverterData
                    {
                        HamJet::Types::DanfossECSTypes::PropulsionInverterBinding Binding;
                        HamJet::Types::DanfossECSTypes::InverterBinding InverterBinding;
                        bool IsValid();
                    };
                    static const uint32_t MaximumInverterCount = 4;
                    static const uint32_t InverterCountWidth = 4;
                    uint8_t InverterCount;
                    InverterData Inverter[MaximumInverterCount];
                    /// Packing/Unpacking functions for Data in Electric Propulsion Line Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Inverter
                    uint32_t InverterDataBitCount() const;
                    void PackData( const InverterData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Electric Propulsion Line Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumElectricPropulsionLineCount = 4;
                static const uint32_t ElectricPropulsionLineCountWidth = 4;
                uint8_t ElectricPropulsionLineCount;
                ElectricPropulsionLineSection ElectricPropulsionLine[MaximumElectricPropulsionLineCount];
                /// End of Electric Propulsion Line Section


                /// Energy Storage System Section
                struct EnergyStorageSystemSection
                {
                    /// Data for Energy Storage System Section
                    struct BindingData
                    {
                        HamJet::Types::DanfossECSTypes::EnergyStorageSystemBinding EnergyStorageSystem;
                        bool IsValid();
                    };
                    BindingData Binding;
                    struct BatteryStringGroupData
                    {
                        HamJet::Types::DanfossECSTypes::BatteryStringGroupBinding2 Binding;
                        HamJet::Types::DanfossECSTypes::DCDCConverterBinding DCDCConverter;
                        bool IsValid();
                    };
                    static const uint32_t MaximumBatteryStringGroupCount = 12;
                    static const uint32_t BatteryStringGroupCountWidth = 4;
                    uint8_t BatteryStringGroupCount;
                    BatteryStringGroupData BatteryStringGroup[MaximumBatteryStringGroupCount];
                    /// Packing/Unpacking functions for Data in Energy Storage System Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Battery String Group
                    uint32_t BatteryStringGroupDataBitCount() const;
                    void PackData( const BatteryStringGroupData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BatteryStringGroupData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Energy Storage System Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                bool EnergyStorageSystemIsFitted;
                EnergyStorageSystemSection EnergyStorageSystem;
                /// End of Energy Storage System Section


                /// AC House Load Section
                struct ACHouseLoadSection
                {
                    /// Data for AC House Load Section
                    struct BindingData
                    {
                        HamJet::Types::DanfossECSTypes::ACHouseLoadBinding2 ACHouseLoad;
                        bool IsValid();
                    };
                    BindingData Binding;
                    struct InverterData
                    {
                        HamJet::Types::DanfossECSTypes::HouseInverterBinding Binding;
                        HamJet::Types::DanfossECSTypes::InverterBinding InverterBinding;
                        bool IsValid();
                    };
                    static const uint32_t MaximumInverterCount = 1;
                    static const uint32_t InverterCountWidth = 4;
                    uint8_t InverterCount;
                    InverterData Inverter[MaximumInverterCount];
                    /// Packing/Unpacking functions for Data in AC House Load Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Inverter
                    uint32_t InverterDataBitCount() const;
                    void PackData( const InverterData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for AC House Load Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumACHouseLoadCount = 1;
                static const uint32_t ACHouseLoadCountWidth = 4;
                uint8_t ACHouseLoadCount;
                ACHouseLoadSection ACHouseLoad[MaximumACHouseLoadCount];
                /// End of AC House Load Section


                /// Genset Section
                struct GensetSection
                {
                    /// Data for Genset Section
                    struct BindingData
                    {
                        HamJet::Types::DanfossECSTypes::GensetBinding2 Genset;
                        HamJet::Types::DanfossECSTypes::ElectricMachineBinding ElectricMachine;
                        bool IsValid();
                    };
                    BindingData Binding;
                    struct InverterData
                    {
                        HamJet::Types::DanfossECSTypes::GensetInverterBinding Binding;
                        HamJet::Types::DanfossECSTypes::InverterBinding InverterBinding;
                        bool IsValid();
                    };
                    static const uint32_t MaximumInverterCount = 4;
                    static const uint32_t InverterCountWidth = 4;
                    uint8_t InverterCount;
                    InverterData Inverter[MaximumInverterCount];
                    /// Packing/Unpacking functions for Data in Genset Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Inverter
                    uint32_t InverterDataBitCount() const;
                    void PackData( const InverterData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( InverterData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Genset Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                bool GensetIsFitted;
                GensetSection Genset;
                /// End of Genset Section


                /// DC Link Section
                struct DCLinkSection
                {
                    /// Data for DC Link Section
                    struct BindingData
                    {
                        HamJet::Types::DanfossECSTypes::DCLinkMonitorBinding DCLink;
                        bool IsValid();
                    };
                    BindingData Binding;
                    /// Packing/Unpacking functions for Data in DC Link Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for DC Link Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                bool DCLinkIsFitted;
                DCLinkSection DCLink;
                /// End of DC Link Section


                /// SystemControl Section
                struct SystemControlSection
                {
                    /// Data for SystemControl Section
                    struct BindingData
                    {
                        HamJet::Types::DanfossECSTypes::SystemControllerBinding2 SystemControl;
                        bool IsValid();
                    };
                    BindingData Binding;
                    /// Packing/Unpacking functions for Data in SystemControl Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for SystemControl Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                bool SystemControlIsFitted;
                SystemControlSection SystemControl;
                /// End of SystemControl Section


                /// Packing/Unpacking functions for Danfoss ECS Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            bool DanfossECSIsFitted;
            DanfossECSSection DanfossECS;
            /// End of Danfoss ECS Section


            /// Corvus ESS Section
            struct CorvusESSSection
            {
                /// Data for Corvus ESS Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
                    HamJet::Types::CorvusESSTypes::ModbusInterfaceVersion ModbusInterfaceVersion = HamJet::Types::Default<HamJet::Types::CorvusESSTypes::ModbusInterfaceVersion>();
                    bool IsValid();
                };
                ContextData Context;
                struct Gen1BatterySystemControllerData
                {
                    HamJet::Types::CorvusESSTypes::Gen1BatterySystemControllerLayoutBinding Layout;
                    bool IsValid();
                };
                bool Gen1BatterySystemControllerIsFitted;
                Gen1BatterySystemControllerData Gen1BatterySystemController;
                struct Gen4BatterySystemControllerData
                {
                    HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding Layout;
                    HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerFaultsLayoutBinding FaultsLayout;
                    bool IsValid();
                };
                bool Gen4BatterySystemControllerIsFitted;
                Gen4BatterySystemControllerData Gen4BatterySystemController;
                struct Gen1BatteryStringData
                {
                    HamJet::Types::CorvusESSTypes::Gen1BatteryStringLayoutBinding Layout;
                    bool IsValid();
                };
                bool Gen1BatteryStringIsFitted;
                Gen1BatteryStringData Gen1BatteryString;
                struct Gen4BatteryStringData
                {
                    HamJet::Types::CorvusESSTypes::Gen4BatteryStringLayoutBinding Layout;
                    HamJet::Types::CorvusESSTypes::Gen4BatteryStringFaultsLayoutBinding FaultsLayout;
                    bool IsValid();
                };
                bool Gen4BatteryStringIsFitted;
                Gen4BatteryStringData Gen4BatteryString;
                struct Gen4BatteryStackData
                {
                    HamJet::Types::CorvusESSTypes::Gen4BatteryStackLayoutBinding Layout;
                    bool IsValid();
                };
                bool Gen4BatteryStackIsFitted;
                Gen4BatteryStackData Gen4BatteryStack;
                struct BatteryStringConfigurationData
                {
                    HamJet::Types::HJTypes::Energy Capacity;
                    bool IsValid();
                };
                BatteryStringConfigurationData BatteryStringConfiguration;
                /// Packing/Unpacking functions for Data in Corvus ESS Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Gen1 Battery System Controller
                uint32_t Gen1BatterySystemControllerDataBitCount() const;
                void PackData( const Gen1BatterySystemControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( Gen1BatterySystemControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Gen4 Battery System Controller
                uint32_t Gen4BatterySystemControllerDataBitCount() const;
                void PackData( const Gen4BatterySystemControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( Gen4BatterySystemControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Gen1 Battery String
                uint32_t Gen1BatteryStringDataBitCount() const;
                void PackData( const Gen1BatteryStringData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( Gen1BatteryStringData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Gen4 Battery String
                uint32_t Gen4BatteryStringDataBitCount() const;
                void PackData( const Gen4BatteryStringData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( Gen4BatteryStringData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Gen4 Battery Stack
                uint32_t Gen4BatteryStackDataBitCount() const;
                void PackData( const Gen4BatteryStackData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( Gen4BatteryStackData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Battery String Configuration
                uint32_t BatteryStringConfigurationDataBitCount() const;
                void PackData( const BatteryStringConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( BatteryStringConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Battery System Controllers Section
                struct BatterySystemControllersSection
                {
                    /// Data for Battery System Controllers Section
                    struct BindingData
                    {
                        HamJet::Types::CorvusESSTypes::BatterySystemControllerBinding BatterySystemController;
                        bool IsValid();
                    };
                    BindingData Binding;
                    struct BatteryStackData
                    {
                        HamJet::Types::CorvusESSTypes::BatteryStackBinding Binding;
                        bool IsValid();
                    };
                    bool BatteryStackIsFitted;
                    BatteryStackData BatteryStack;
                    /// Packing/Unpacking functions for Data in Battery System Controllers Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Battery Stack
                    uint32_t BatteryStackDataBitCount() const;
                    void PackData( const BatteryStackData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BatteryStackData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Battery System Controllers Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumBatterySystemControllersCount = 12;
                static const uint32_t BatterySystemControllersCountWidth = 4;
                uint8_t BatterySystemControllersCount;
                BatterySystemControllersSection BatterySystemControllers[MaximumBatterySystemControllersCount];
                /// End of Battery System Controllers Section


                /// Battery Strings Section
                struct BatteryStringsSection
                {
                    /// Data for Battery Strings Section
                    struct BindingData
                    {
                        HamJet::Types::CorvusESSTypes::BatteryStringBinding BatteryString;
                        bool IsValid();
                    };
                    BindingData Binding;
                    /// Packing/Unpacking functions for Data in Battery Strings Section:
                    /// Binding
                    uint32_t BindingDataBitCount() const;
                    void PackData( const BindingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BindingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Battery Strings Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumBatteryStringsCount = 12;
                static const uint32_t BatteryStringsCountWidth = 4;
                uint8_t BatteryStringsCount;
                BatteryStringsSection BatteryStrings[MaximumBatteryStringsCount];
                /// End of Battery Strings Section


                /// Packing/Unpacking functions for Corvus ESS Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            bool CorvusESSIsFitted;
            CorvusESSSection CorvusESS;
            /// End of Corvus ESS Section


            /// InTech CLL Section
            struct InTechCLLSection
            {
                /// Data for InTech CLL Section


                /// Packing/Unpacking functions for Data in InTech CLL Section:


                /// Charge Controller Section
                struct ChargeControllerSection
                {
                    /// Data for Charge Controller Section
                    struct ControllerConfigurationData
                    {
                        HamJet::Types::XCTypes::Address Address;
                        bool CheckCRCOnSafePlugStates;
                        bool IsValid();
                    };
                    ControllerConfigurationData ControllerConfiguration;
                    struct ControllerIDData
                    {
                        uint64_t ElectricVesselCommunicationControllerID;
                        bool IsValid();
                    };
                    bool ControllerIDIsFitted;
                    ControllerIDData ControllerID;
                    /// Packing/Unpacking functions for Data in Charge Controller Section:
                    /// Controller Configuration
                    uint32_t ControllerConfigurationDataBitCount() const;
                    void PackData( const ControllerConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ControllerConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Controller ID
                    uint32_t ControllerIDDataBitCount() const;
                    void PackData( const ControllerIDData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ControllerIDData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Charge Controller Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumChargeControllerCount = 1;
                static const uint32_t ChargeControllerCountWidth = 4;
                uint8_t ChargeControllerCount;
                ChargeControllerSection ChargeController[MaximumChargeControllerCount];
                /// End of Charge Controller Section


                /// Packing/Unpacking functions for InTech CLL Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            InTechCLLSection InTechCLL;
            /// End of InTech CLL Section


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
            struct EHDUInterfaceData
            {
                bool IsValid();
            };
            bool EHDUInterfaceIsFitted;
            EHDUInterfaceData EHDUInterface;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// EHDU Interface
            uint32_t EHDUInterfaceDataBitCount() const;
            void PackData( const EHDUInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( EHDUInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electrical Control System Section
            struct ElectricalControlSystemSection
            {
                /// Data for Electrical Control System Section
                struct InterfaceData
                {
                    HamJet::Types::HJTypes::ElectricalSystemInterfaceType Type = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemInterfaceType>();
                    bool IsValid();
                };
                InterfaceData Interface;
                struct ControlData
                {
                    HamJet::Types::AVX3Types::ElectricalSystemControlStrategy Strategy = HamJet::Types::Default<HamJet::Types::AVX3Types::ElectricalSystemControlStrategy>();
                    bool SwitchboardStartIsFitted;
                    bool GensetStartIsFitted;
                    bool StopIsFitted;
                    bool GensetWarmUpIsFitted;
                    bool IsValid();
                };
                ControlData Control;
                /// Packing/Unpacking functions for Data in Electrical Control System Section:
                /// Interface
                uint32_t InterfaceDataBitCount() const;
                void PackData( const InterfaceData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( InterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Control
                uint32_t ControlDataBitCount() const;
                void PackData( const ControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Electrical Control System Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            ElectricalControlSystemSection ElectricalControlSystem;
            /// End of Electrical Control System Section


            /// Energy Storage System Section
            struct EnergyStorageSystemSection
            {
                /// Data for Energy Storage System Section
                struct InterfaceData
                {
                    HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType Type = HamJet::Types::Default<HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType>();
                    bool IsValid();
                };
                InterfaceData Interface;
                /// Packing/Unpacking functions for Data in Energy Storage System Section:
                /// Interface
                uint32_t InterfaceDataBitCount() const;
                void PackData( const InterfaceData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( InterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Energy Storage System Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            EnergyStorageSystemSection EnergyStorageSystem;
            /// End of Energy Storage System Section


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
            struct InternetProtocolData
            {
                HamJet::Types::HJTypes::IPv4Address IPAddress;
                HamJet::Types::HJTypes::ValidatedUInt6 NetworkMaskLength;
                HamJet::Types::HJTypes::IPv4Address Gateway;
                bool IsValid();
            };
            InternetProtocolData InternetProtocol;
            struct BatteryData
            {
                HamJet::Types::HJTypes::PercentageBipolar SOCFullLimit;
                HamJet::Types::HJTypes::PercentageBipolar SOCLowLimit;
                HamJet::Types::HJTypes::PercentageBipolar SOCLowLowLimit;
                HamJet::Types::HJTypes::BatteryConnectionMode BatteryConnectionMode = HamJet::Types::Default<HamJet::Types::HJTypes::BatteryConnectionMode>();
                HamJet::Types::HJTypes::TimeIntervalUltraHigh AutoDisconnectTime;
                bool AutoConnectIsFitted;
                HamJet::Types::HJTypes::PowerUltraHigh TotalChargePowerLimit;
                bool IsValid();
            };
            BatteryData Battery;
            struct DCLinkData
            {
                HamJet::Types::HJTypes::VoltageVeryHigh LowVoltageWarningLimit;
                HamJet::Types::HJTypes::VoltageVeryHigh LowVoltageLimit;
                HamJet::Types::HJTypes::VoltageVeryHigh HighVoltageWarningLimit;
                HamJet::Types::HJTypes::VoltageVeryHigh HighVoltageLimit;
                HamJet::Types::HJTypes::TimeIntervalUltraHigh RiseTime;
                bool IsValid();
            };
            DCLinkData DCLink;
            struct ElectricMachineData
            {
                HamJet::Types::HJTypes::TimeIntervalUltraHigh ModeChangeWaitTime;
                HamJet::Types::HJTypes::TimeIntervalUltraHigh RPMFollowUpWaitTime;
                bool InvertRotationSense;
                bool IsValid();
            };
            ElectricMachineData ElectricMachine;
            struct ElectricalSystemData
            {
                HamJet::Types::HJTypes::TimeIntervalHighShortFine ModeCommandAcknowledgeWaitTime;
                HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine ModeCommandCompletionWaitTime;
                HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine ModeCommandAllowedTimeout;
                HamJet::Types::HJTypes::TimeIntervalHighShortFine HouseLoadStartupWaitTime;
                bool IsValid();
            };
            ElectricalSystemData ElectricalSystem;
            struct GearboxRatiosData
            {
                HamJet::Types::HJTypes::RatioHigh DriveRatio;
                HamJet::Types::HJTypes::RatioHigh BackflushRatio;
                bool IsValid();
            };
            static const uint32_t MaximumGearboxRatiosCount = 4;
            static const uint32_t GearboxRatiosCountWidth = 4;
            uint8_t GearboxRatiosCount;
            GearboxRatiosData GearboxRatios[MaximumGearboxRatiosCount];
            struct ShoreChargingInterfaceData
            {
                HamJet::Types::XCTypes::Address SourceAddress;
                HamJet::Types::HJTypes::VoltageVeryHigh VoltageLimit;
                HamJet::Types::HJTypes::CurrentBipolarUltraHigh CurrentLimit;
                HamJet::Types::HJTypes::PowerUltraHigh PowerLimit;
                HamJet::Types::HJTypes::VoltageVeryHigh VoltageTarget;
                HamJet::Types::HJTypes::VoltageSlewRateVeryHighShort VoltageSlewRateLimit;
                HamJet::Types::HJTypes::CurrentSlewRateUltraHighShort CurrentSlewRateLimit;
                HamJet::Types::HJTypes::CurrentBipolarUltraHigh InitialCurrent;
                HamJet::Types::HJTypes::PercentageShorter MaximumUnderconnectedCurrent;
                HamJet::Types::HJTypes::PowerUltraHigh BatteryChargePowerControlMargin;
                HamJet::Types::HJTypes::TimeIntervalShorter PlugLockDelayTime;
                bool IsValid();
            };
            ShoreChargingInterfaceData ShoreChargingInterface;
            struct BatteryChargeLevelsData
            {
                HamJet::Types::HJTypes::PercentageShortish DeadFlatIfBelowReportedSOC;
                HamJet::Types::HJTypes::PercentageShortish FlatIfBelowReportedSOC;
                HamJet::Types::HJTypes::PercentageShortish FullIfBelowReportedSOC;
                HamJet::Types::HJTypes::PercentageShortish LowIfBelowUserSOC;
                HamJet::Types::HJTypes::PercentageShortish MediumIfBelowUserSOC;
                bool IsValid();
            };
            BatteryChargeLevelsData BatteryChargeLevels;
            struct EnergyStorageSystemMonitoringData
            {
                HamJet::Types::HJTypes::VoltageLowShortish CellHighVoltageAlarmThreshold;
                HamJet::Types::HJTypes::VoltageLowShortish CellHighVoltageWarningThreshold;
                HamJet::Types::HJTypes::VoltageLowShortish CellLowVoltageWarningThreshold;
                HamJet::Types::HJTypes::VoltageLowShortish CellLowVoltageAlarmThreshold;
                HamJet::Types::HJTypes::TemperatureBipolarShortish CellHighTemperatureAlarmThreshold;
                HamJet::Types::HJTypes::TemperatureBipolarShortish CellHighTemperatureWarningThreshold;
                HamJet::Types::HJTypes::TemperatureBipolarShortish CellLowTemperatureWarningThreshold;
                HamJet::Types::HJTypes::TemperatureBipolarShortish CellLowTemperatureAlarmThreshold;
                bool IsValid();
            };
            EnergyStorageSystemMonitoringData EnergyStorageSystemMonitoring;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Internet Protocol
            uint32_t InternetProtocolDataBitCount() const;
            void PackData( const InternetProtocolData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( InternetProtocolData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Battery
            uint32_t BatteryDataBitCount() const;
            void PackData( const BatteryData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( BatteryData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// DC-Link
            uint32_t DCLinkDataBitCount() const;
            void PackData( const DCLinkData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( DCLinkData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electric Machine
            uint32_t ElectricMachineDataBitCount() const;
            void PackData( const ElectricMachineData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ElectricMachineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electrical System
            uint32_t ElectricalSystemDataBitCount() const;
            void PackData( const ElectricalSystemData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ElectricalSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Gearbox Ratios
            uint32_t GearboxRatiosDataBitCount() const;
            void PackData( const GearboxRatiosData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GearboxRatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Shore Charging Interface
            uint32_t ShoreChargingInterfaceDataBitCount() const;
            void PackData( const ShoreChargingInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ShoreChargingInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Battery Charge Levels
            uint32_t BatteryChargeLevelsDataBitCount() const;
            void PackData( const BatteryChargeLevelsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( BatteryChargeLevelsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Energy Storage System Monitoring
            uint32_t EnergyStorageSystemMonitoringDataBitCount() const;
            void PackData( const EnergyStorageSystemMonitoringData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( EnergyStorageSystemMonitoringData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electrical Control System Section
            struct ElectricalControlSystemSection
            {
                /// Data for Electrical Control System Section
                struct ECSModbusTCPConfigurationData
                {
                    HamJet::Types::HJTypes::ValidatedUInt16 MaximumRequestGap;
                    HamJet::Types::HJTypes::TimeInterval TargetCycleTime;
                    bool IsValid();
                };
                ECSModbusTCPConfigurationData ECSModbusTCPConfiguration;
                struct ECSModbusTCPSocketData
                {
                    HamJet::Types::HJTypes::IPv4Address IPAddress;
                    HamJet::Types::HJTypes::InternetPort Port;
                    bool IsValid();
                };
                static const uint32_t MaximumECSModbusTCPSocketCount = 2;
                static const uint32_t ECSModbusTCPSocketCountWidth = 4;
                uint8_t ECSModbusTCPSocketCount;
                ECSModbusTCPSocketData ECSModbusTCPSocket[MaximumECSModbusTCPSocketCount];
                struct BSCModbusTCPConfigurationData
                {
                    HamJet::Types::HJTypes::ValidatedUInt16 MaximumRequestGap;
                    HamJet::Types::HJTypes::TimeInterval TargetCycleTime;
                    bool IsValid();
                };
                BSCModbusTCPConfigurationData BSCModbusTCPConfiguration;
                struct BSCModbusTCPSocketSequenceData
                {
                    HamJet::Types::HJTypes::IPv4Address BaseIPAddress;
                    HamJet::Types::HJTypes::InternetPort BasePort;
                    HamJet::Types::HJTypes::IPv4Address IncrementIPAddress;
                    HamJet::Types::HJTypes::InternetPort IncrementPort;
                    HamJet::Types::HJTypes::IPv4Address SecondaryBaseIPAddress;
                    HamJet::Types::HJTypes::InternetPort SecondaryBasePort;
                    bool IsValid();
                };
                BSCModbusTCPSocketSequenceData BSCModbusTCPSocketSequence;
                struct RedundantPeerData
                {
                    HamJet::Types::HJTypes::IPv4Address IPAddress;
                    HamJet::Types::HJTypes::InternetPort NegotiationUDPPort;
                    bool IsValid();
                };
                RedundantPeerData RedundantPeer;
                /// Packing/Unpacking functions for Data in Electrical Control System Section:
                /// ECS Modbus TCP Configuration
                uint32_t ECSModbusTCPConfigurationDataBitCount() const;
                void PackData( const ECSModbusTCPConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ECSModbusTCPConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// ECS Modbus TCP Socket
                uint32_t ECSModbusTCPSocketDataBitCount() const;
                void PackData( const ECSModbusTCPSocketData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ECSModbusTCPSocketData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// BSC Modbus TCP Configuration
                uint32_t BSCModbusTCPConfigurationDataBitCount() const;
                void PackData( const BSCModbusTCPConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( BSCModbusTCPConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// BSC Modbus TCP Socket Sequence
                uint32_t BSCModbusTCPSocketSequenceDataBitCount() const;
                void PackData( const BSCModbusTCPSocketSequenceData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( BSCModbusTCPSocketSequenceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Redundant Peer
                uint32_t RedundantPeerDataBitCount() const;
                void PackData( const RedundantPeerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( RedundantPeerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Electrical Control System Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            ElectricalControlSystemSection ElectricalControlSystem;
            /// End of Electrical Control System Section


            /// J1939 Interface Section
            struct J1939InterfaceSection
            {
                /// Data for J1939 Interface Section
                struct GatewayData
                {
                    HamJet::Types::XCTypes::Address PreferredAddress;
                    HamJet::Types::HJTypes::Discrete CAN1Termination = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                    HamJet::Types::HJTypes::Discrete CAN2Termination = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                    bool IsValid();
                };
                GatewayData Gateway;
                /// Packing/Unpacking functions for Data in J1939 Interface Section:
                /// Gateway
                uint32_t GatewayDataBitCount() const;
                void PackData( const GatewayData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( GatewayData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for J1939 Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            J1939InterfaceSection J1939Interface;
            /// End of J1939 Interface Section


            /// Series Hybrid Section
            struct SeriesHybridSection
            {
                /// Data for Series Hybrid Section
                struct GensetControlData
                {
                    HamJet::Types::HJTypes::TimeIntervalHighShortFine HybridModeGensetStartDelayOnEntry;
                    HamJet::Types::HJTypes::TimeIntervalHighShortFine HybridModeGensetStartDelayOnPowerChange;
                    HamJet::Types::HJTypes::TimeIntervalHighShortFine HybridModeGensetStopDelayOnPowerChange;
                    HamJet::Types::HJTypes::PowerUltraHigh HybridModeGensetHysteresis;
                    HamJet::Types::HJTypes::PowerUltraHigh GensetMinimumPower;
                    HamJet::Types::HJTypes::PowerUltraHigh GensetStartPower;
                    HamJet::Types::HJTypes::PowerUltraHigh GensetWarmUpPower;
                    HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine GensetWarmUpTimeLimit;
                    bool IsValid();
                };
                GensetControlData GensetControl;
                /// Packing/Unpacking functions for Data in Series Hybrid Section:
                /// Genset Control
                uint32_t GensetControlDataBitCount() const;
                void PackData( const GensetControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( GensetControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Genset Contribution Strategy 0 Section
                struct GensetContributionStrategy0Section
                {
                    /// Data for Genset Contribution Strategy 0 Section
                    struct PowerCurvePointData
                    {
                        HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair Pair;
                        bool IsValid();
                    };
                    static const uint32_t MaximumPowerCurvePointCount = 8;
                    static const uint32_t PowerCurvePointCountWidth = 4;
                    uint8_t PowerCurvePointCount;
                    PowerCurvePointData PowerCurvePoint[MaximumPowerCurvePointCount];
                    /// Packing/Unpacking functions for Data in Genset Contribution Strategy 0 Section:
                    /// Power Curve Point
                    uint32_t PowerCurvePointDataBitCount() const;
                    void PackData( const PowerCurvePointData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( PowerCurvePointData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Genset Contribution Strategy 0 Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                GensetContributionStrategy0Section GensetContributionStrategy0;
                /// End of Genset Contribution Strategy 0 Section


                /// Genset Contribution Strategy 1 Section
                struct GensetContributionStrategy1Section
                {
                    /// Data for Genset Contribution Strategy 1 Section
                    struct PowerCurvePointData
                    {
                        HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair Pair;
                        bool IsValid();
                    };
                    static const uint32_t MaximumPowerCurvePointCount = 8;
                    static const uint32_t PowerCurvePointCountWidth = 4;
                    uint8_t PowerCurvePointCount;
                    PowerCurvePointData PowerCurvePoint[MaximumPowerCurvePointCount];
                    /// Packing/Unpacking functions for Data in Genset Contribution Strategy 1 Section:
                    /// Power Curve Point
                    uint32_t PowerCurvePointDataBitCount() const;
                    void PackData( const PowerCurvePointData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( PowerCurvePointData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Genset Contribution Strategy 1 Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                GensetContributionStrategy1Section GensetContributionStrategy1;
                /// End of Genset Contribution Strategy 1 Section


                /// Packing/Unpacking functions for Series Hybrid Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            SeriesHybridSection SeriesHybrid;
            /// End of Series Hybrid Section


            /// External Interface Section
            struct ExternalInterfaceSection
            {
                /// Data for External Interface Section
                struct RangeFeedbackData
                {
                    HamJet::Types::HJTypes::TimeIntervalShorter TimeConstant;
                    bool IsValid();
                };
                RangeFeedbackData RangeFeedback;
                /// Packing/Unpacking functions for Data in External Interface Section:
                /// Range Feedback
                uint32_t RangeFeedbackDataBitCount() const;
                void PackData( const RangeFeedbackData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( RangeFeedbackData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for External Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            ExternalInterfaceSection ExternalInterface;
            /// End of External Interface Section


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
                HamJet::Types::HJTypes::Instance XCIInstance;
                HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier ElectricalSystemInterfaceIdentifier;
                HamJet::Types::AVX3Types::Group Group = HamJet::Types::Default<HamJet::Types::AVX3Types::Group>();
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
    static constexpr uint32_t ESIUControlInterfaceNodeRecordSize  = sizeof( ESIUControlInterfaceNodeRecord );
}
// namespace AVX3


