/// Node Record for a XCIUControlInterface Node
///
/// @file XCIUControlInterfaceNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/XCIUControlInterfaceNodeRecord.h Definitions/XCIUControlInterfaceNodeRecord.xml
///
/// @file XCIUControlInterfaceNodeRecord.h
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
// PENDING: This is included especially for XCIUControlInterface.
//          In the future we may look at scanning the types used in node record, and then dynamically includes different types.
#include "XCTypes/Types.h"


// Defines & Macros


// Types
namespace AVX3
{
    class XCIUControlInterfaceNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 10;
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
                bool GearboxIsFitted;
                bool ShaftEngagementControlIsFitted;
                HamJet::Types::AVX3Types::DesignReference ReverseJetControlUnitDesignReference;
                HamJet::Types::AVX3Types::DesignReference SteeringJetControlUnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumPropulsionLineCount = 6;
            static const uint32_t PropulsionLineCountWidth = 4;
            uint8_t PropulsionLineCount;
            PropulsionLineData PropulsionLine[MaximumPropulsionLineCount];
            struct AdvancedControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumAdvancedControllerCount = 2;
            static const uint32_t AdvancedControllerCountWidth = 4;
            uint8_t AdvancedControllerCount;
            AdvancedControllerData AdvancedController[MaximumAdvancedControllerCount];
            struct AutopilotInterfaceData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool AutopilotInterfaceIsFitted;
            AutopilotInterfaceData AutopilotInterface;
            struct RemoteControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool AggregatedEnergyStorageSystemIsFitted;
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
            /// Advanced Controller
            uint32_t AdvancedControllerDataBitCount() const;
            void PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Autopilot Interface
            uint32_t AutopilotInterfaceDataBitCount() const;
            void PackData( const AutopilotInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AutopilotInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Operating Position Section
            struct OperatingPositionSection
            {
                /// Data for Operating Position Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ConfigurationData
                {
                    bool AssociatedOperatorHMIIsFitted;
                    bool IsValid();
                };
                ConfigurationData Configuration;
                /// Packing/Unpacking functions for Data in Operating Position Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Operator HMI Section
                struct OperatorHMISection
                {
                    /// Data for Operator HMI Section
                    struct ProviderData
                    {
                        HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                        bool IsValid();
                    };
                    ProviderData Provider;
                    /// Packing/Unpacking functions for Data in Operator HMI Section:
                    /// Provider
                    uint32_t ProviderDataBitCount() const;
                    void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Operator HMI Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                OperatorHMISection OperatorHMI;
                /// End of Operator HMI Section


                /// Packing/Unpacking functions for Operating Position Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumOperatingPositionCount = 15;
            static const uint32_t OperatingPositionCountWidth = 4;
            uint8_t OperatingPositionCount;
            OperatingPositionSection OperatingPosition[MaximumOperatingPositionCount];
            /// End of Operating Position Section


            /// Standard Control Set Section
            struct StandardControlSetSection
            {
                /// Data for Standard Control Set Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
                    HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct HelmData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                HelmData Helm;
                struct ConfigurationData
                {
                    bool IsJETsenseControlPoint;
                    bool IsValid();
                };
                ConfigurationData Configuration;
                /// Packing/Unpacking functions for Data in Standard Control Set Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Helm
                uint32_t HelmDataBitCount() const;
                void PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Targeted Inputs Section
                struct TargetedInputsSection
                {
                    /// Data for Targeted Inputs Section
                    struct ProviderData
                    {
                        HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                        bool IsValid();
                    };
                    ProviderData Provider;
                    struct InputData
                    {
                        HamJet::Types::HJTypes::ControlSurface Surface = HamJet::Types::Default<HamJet::Types::HJTypes::ControlSurface>();
                        HamJet::Types::HJTypes::InputTarget Target = HamJet::Types::Default<HamJet::Types::HJTypes::InputTarget>();
                        bool IsValid();
                    };
                    static const uint32_t MaximumInputCount = 2;
                    static const uint32_t InputCountWidth = 4;
                    uint8_t InputCount;
                    InputData Input[MaximumInputCount];
                    /// Packing/Unpacking functions for Data in Targeted Inputs Section:
                    /// Provider
                    uint32_t ProviderDataBitCount() const;
                    void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Input
                    uint32_t InputDataBitCount() const;
                    void PackData( const InputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( InputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Targeted Inputs Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumTargetedInputsCount = 2;
                static const uint32_t TargetedInputsCountWidth = 4;
                uint8_t TargetedInputsCount;
                TargetedInputsSection TargetedInputs[MaximumTargetedInputsCount];
                /// End of Targeted Inputs Section


                /// Packing/Unpacking functions for Standard Control Set Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumStandardControlSetCount = 15;
            static const uint32_t StandardControlSetCountWidth = 4;
            uint8_t StandardControlSetCount;
            StandardControlSetSection StandardControlSet[MaximumStandardControlSetCount];
            /// End of Standard Control Set Section


            /// Three Axis Control Set Section
            struct ThreeAxisControlSetSection
            {
                /// Data for Three Axis Control Set Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
                    HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ProviderData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                ProviderData Provider;
                /// Packing/Unpacking functions for Data in Three Axis Control Set Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Three Axis Control Set Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumThreeAxisControlSetCount = 14;
            static const uint32_t ThreeAxisControlSetCountWidth = 4;
            uint8_t ThreeAxisControlSetCount;
            ThreeAxisControlSetSection ThreeAxisControlSet[MaximumThreeAxisControlSetCount];
            /// End of Three Axis Control Set Section


            /// Electrical System Interface Section
            struct ElectricalSystemInterfaceSection
            {
                /// Data for Electrical System Interface Section
                struct ProviderData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                ProviderData Provider;
                /// Packing/Unpacking functions for Data in Electrical System Interface Section:
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electrical System Section
                struct ElectricalSystemSection
                {
                    /// Data for Electrical System Section
                    struct ContextData
                    {
                        HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
                        bool IsValid();
                    };
                    ContextData Context;
                    /// Packing/Unpacking functions for Data in Electrical System Section:
                    /// Context
                    uint32_t ContextDataBitCount() const;
                    void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Electrical System Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                ElectricalSystemSection ElectricalSystem;
                /// End of Electrical System Section


                /// Packing/Unpacking functions for Electrical System Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumElectricalSystemInterfaceCount = 4;
            static const uint32_t ElectricalSystemInterfaceCountWidth = 4;
            uint8_t ElectricalSystemInterfaceCount;
            ElectricalSystemInterfaceSection ElectricalSystemInterface[MaximumElectricalSystemInterfaceCount];
            /// End of Electrical System Interface Section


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
                HamJet::Types::HJTypes::VesselPropulsionType PropulsionType = HamJet::Types::Default<HamJet::Types::HJTypes::VesselPropulsionType>();
                bool IsValid();
            };
            VesselData Vessel;
            struct ExternalControlStationData
            {
                HamJet::Types::HJTypes::AreaIndex AreaIndex;
                HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
                HamJet::Types::HJTypes::ControlStationName Name = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
                bool IsValid();
            };
            bool ExternalControlStationIsFitted;
            ExternalControlStationData ExternalControlStation;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Vessel
            uint32_t VesselDataBitCount() const;
            void PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// External Control Station
            uint32_t ExternalControlStationDataBitCount() const;
            void PackData( const ExternalControlStationData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ExternalControlStationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Packing/Unpacking functions for Data in Parameters Section:


            /// J1939 Interface Section
            struct J1939InterfaceSection
            {
                /// Data for J1939 Interface Section
                struct GatewayData
                {
                    bool ArbitraryAddressCapable;
                    HamJet::Types::XCTypes::Address LowestArbitraryAddress;
                    HamJet::Types::XCTypes::Address HighestArbitraryAddress;
                    HamJet::Types::XCTypes::Address PreferredAddress;
                    HamJet::Types::HJTypes::Discrete CAN1Termination = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                    bool IsValid();
                };
                GatewayData Gateway;
                struct StationsData
                {
                    HamJet::Types::XCTypes::Address PreferredAddress;
                    bool IsValid();
                };
                static const uint32_t MaximumStationsCount = 6;
                static const uint32_t StationsCountWidth = 4;
                uint8_t StationsCount;
                StationsData Stations[MaximumStationsCount];
                struct WaterjetsData
                {
                    HamJet::Types::XCTypes::Address PreferredAddress;
                    bool IsValid();
                };
                static const uint32_t MaximumWaterjetsCount = 6;
                static const uint32_t WaterjetsCountWidth = 4;
                uint8_t WaterjetsCount;
                WaterjetsData Waterjets[MaximumWaterjetsCount];
                struct EnginesData
                {
                    HamJet::Types::XCTypes::Address PreferredAddress;
                    bool IsValid();
                };
                static const uint32_t MaximumEnginesCount = 6;
                static const uint32_t EnginesCountWidth = 4;
                uint8_t EnginesCount;
                EnginesData Engines[MaximumEnginesCount];
                struct ElectricalSystemAlarmControllerData
                {
                    HamJet::Types::XCTypes::Address PreferredAddress;
                    bool IsValid();
                };
                ElectricalSystemAlarmControllerData ElectricalSystemAlarmController;
                struct AssociatedHMIsData
                {
                    HamJet::Types::XCTypes::Address SourceAddress;
                    bool IsValid();
                };
                static const uint32_t MaximumAssociatedHMIsCount = 15;
                static const uint32_t AssociatedHMIsCountWidth = 4;
                uint8_t AssociatedHMIsCount;
                AssociatedHMIsData AssociatedHMIs[MaximumAssociatedHMIsCount];
                /// Packing/Unpacking functions for Data in J1939 Interface Section:
                /// Gateway
                uint32_t GatewayDataBitCount() const;
                void PackData( const GatewayData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( GatewayData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Stations
                uint32_t StationsDataBitCount() const;
                void PackData( const StationsData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( StationsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Waterjets
                uint32_t WaterjetsDataBitCount() const;
                void PackData( const WaterjetsData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( WaterjetsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Engines
                uint32_t EnginesDataBitCount() const;
                void PackData( const EnginesData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( EnginesData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electrical System Alarm Controller
                uint32_t ElectricalSystemAlarmControllerDataBitCount() const;
                void PackData( const ElectricalSystemAlarmControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ElectricalSystemAlarmControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Associated HMIs
                uint32_t AssociatedHMIsDataBitCount() const;
                void PackData( const AssociatedHMIsData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( AssociatedHMIsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for J1939 Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            J1939InterfaceSection J1939Interface;
            /// End of J1939 Interface Section


            /// CAN2 Interface Section
            struct CAN2InterfaceSection
            {
                /// Data for CAN2 Interface Section
                struct GatewayData
                {
                    HamJet::Types::HJTypes::Discrete CAN2Termination = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                    bool IsValid();
                };
                GatewayData Gateway;
                /// Packing/Unpacking functions for Data in CAN2 Interface Section:
                /// Gateway
                uint32_t GatewayDataBitCount() const;
                void PackData( const GatewayData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( GatewayData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for CAN2 Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            CAN2InterfaceSection CAN2Interface;
            /// End of CAN2 Interface Section


            /// Gearbox Interface Section
            struct GearboxInterfaceSection
            {
                /// Data for Gearbox Interface Section
                struct LimitsData
                {
                    HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputEngageLimit;
                    HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputDisengageLimit;
                    bool IsValid();
                };
                static const uint32_t MaximumLimitsCount = 6;
                static const uint32_t LimitsCountWidth = 4;
                uint8_t LimitsCount;
                LimitsData Limits[MaximumLimitsCount];
                /// Packing/Unpacking functions for Data in Gearbox Interface Section:
                /// Limits
                uint32_t LimitsDataBitCount() const;
                void PackData( const LimitsData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( LimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Gearbox Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            GearboxInterfaceSection GearboxInterface;
            /// End of Gearbox Interface Section


            /// Control Interface Section
            struct ControlInterfaceSection
            {
                /// Data for Control Interface Section
                struct ThreeAxisControlData
                {
                    HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband;
                    bool IsValid();
                };
                ThreeAxisControlData ThreeAxisControl;
                /// Packing/Unpacking functions for Data in Control Interface Section:
                /// Three Axis Control
                uint32_t ThreeAxisControlDataBitCount() const;
                void PackData( const ThreeAxisControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ThreeAxisControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Control Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            ControlInterfaceSection ControlInterface;
            /// End of Control Interface Section


            /// External Interface Section
            struct ExternalInterfaceSection
            {
                /// Data for External Interface Section
                struct RangeFeedbackData
                {
                    HamJet::Types::HJTypes::Velocity VesselSpeedThreshold;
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


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t XCIUControlInterfaceNodeRecordSize  = sizeof( XCIUControlInterfaceNodeRecord );
}
// namespace AVX3


