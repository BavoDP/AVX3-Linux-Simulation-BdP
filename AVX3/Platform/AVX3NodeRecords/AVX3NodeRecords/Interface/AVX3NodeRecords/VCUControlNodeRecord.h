/// Node Record for a VCUControl Node
///
/// @file VCUControlNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/VCUControlNodeRecord.h Definitions/VCUControlNodeRecord.xml
///
/// @file VCUControlNodeRecord.h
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
    class VCUControlNodeRecord : public HamJet::Data::Utilities::IPackable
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
            struct VesselIOExpanderData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumVesselIOExpanderCount = 1;
            static const uint32_t VesselIOExpanderCountWidth = 4;
            uint8_t VesselIOExpanderCount;
            VesselIOExpanderData VesselIOExpander[MaximumVesselIOExpanderCount];
            struct IntegratedBridgeSystemInterfaceData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool IntegratedBridgeSystemInterfaceIsFitted;
            IntegratedBridgeSystemInterfaceData IntegratedBridgeSystemInterface;
            struct VoyageDataRecorderInterfaceData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool VoyageDataRecorderInterfaceIsFitted;
            VoyageDataRecorderInterfaceData VoyageDataRecorderInterface;
            struct PeerRemoteControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            PeerRemoteControllerData PeerRemoteController;
            struct LocalRemoteNetworkExtenderData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumLocalRemoteNetworkExtenderCount = 5;
            static const uint32_t LocalRemoteNetworkExtenderCountWidth = 4;
            uint8_t LocalRemoteNetworkExtenderCount;
            LocalRemoteNetworkExtenderData LocalRemoteNetworkExtender[MaximumLocalRemoteNetworkExtenderCount];
            struct PeerRemoteNetworkExtenderData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumPeerRemoteNetworkExtenderCount = 5;
            static const uint32_t PeerRemoteNetworkExtenderCountWidth = 4;
            uint8_t PeerRemoteNetworkExtenderCount;
            PeerRemoteNetworkExtenderData PeerRemoteNetworkExtender[MaximumPeerRemoteNetworkExtenderCount];
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Advanced Controller
            uint32_t AdvancedControllerDataBitCount() const;
            void PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Autopilot Interface
            uint32_t AutopilotInterfaceDataBitCount() const;
            void PackData( const AutopilotInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AutopilotInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Vessel IO Expander
            uint32_t VesselIOExpanderDataBitCount() const;
            void PackData( const VesselIOExpanderData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselIOExpanderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Integrated Bridge System Interface
            uint32_t IntegratedBridgeSystemInterfaceDataBitCount() const;
            void PackData( const IntegratedBridgeSystemInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( IntegratedBridgeSystemInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Voyage Data Recorder Interface
            uint32_t VoyageDataRecorderInterfaceDataBitCount() const;
            void PackData( const VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Peer Remote Controller
            uint32_t PeerRemoteControllerDataBitCount() const;
            void PackData( const PeerRemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PeerRemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Local Remote Network Extender
            uint32_t LocalRemoteNetworkExtenderDataBitCount() const;
            void PackData( const LocalRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Peer Remote Network Extender
            uint32_t PeerRemoteNetworkExtenderDataBitCount() const;
            void PackData( const PeerRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PeerRemoteNetworkExtenderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Propulsion Line Section
            struct PropulsionLineSection
            {
                /// Data for Propulsion Line Section
                struct PropulsionControllerData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                    HamJet::Types::HJTypes::JetRole JetRole = HamJet::Types::Default<HamJet::Types::HJTypes::JetRole>();
                    bool GearboxIsFitted;
                    bool ShaftEngagementControlIsFitted;
                    bool GearboxBackflushIsFitted;
                    bool ElectricBackflushIsFitted;
                    HamJet::Types::HJTypes::ElectricMachineCoupling ElectricMachineCoupling = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricMachineCoupling>();
                    HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration = HamJet::Types::Default<HamJet::Types::HJTypes::ShaftBrakeConfiguration>();
                    bool IsValid();
                };
                PropulsionControllerData PropulsionController;
                struct ElectricMachineInterfaceData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    HamJet::Types::HJTypes::CountShorter InverterCount;
                    bool IsValid();
                };
                bool ElectricMachineInterfaceIsFitted;
                ElectricMachineInterfaceData ElectricMachineInterface;
                /// Packing/Unpacking functions for Data in Propulsion Line Section:
                /// Propulsion Controller
                uint32_t PropulsionControllerDataBitCount() const;
                void PackData( const PropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( PropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electric Machine Interface
                uint32_t ElectricMachineInterfaceDataBitCount() const;
                void PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Propulsion Line Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumPropulsionLineCount = 6;
            static const uint32_t PropulsionLineCountWidth = 4;
            uint8_t PropulsionLineCount;
            PropulsionLineSection PropulsionLine[MaximumPropulsionLineCount];
            /// End of Propulsion Line Section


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
                struct ContextData
                {
                    HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier Identifier;
                    bool IsValid();
                };
                ContextData Context;
                /// Packing/Unpacking functions for Data in Electrical System Interface Section:
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                    struct ConfigurationData
                    {
                        HamJet::Types::HJTypes::ValidatedUInt8 ElectricalControlSystemCount;
                        bool IsValid();
                    };
                    ConfigurationData Configuration;
                    struct EnergyStorageSystemData
                    {
                        HamJet::Types::HJTypes::ValidatedUInt8 StringGroupCount;
                        HamJet::Types::HJTypes::ValidatedUInt8 StringCount;
                        bool IsValid();
                    };
                    bool EnergyStorageSystemIsFitted;
                    EnergyStorageSystemData EnergyStorageSystem;
                    /// Packing/Unpacking functions for Data in Electrical System Section:
                    /// Context
                    uint32_t ContextDataBitCount() const;
                    void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Configuration
                    uint32_t ConfigurationDataBitCount() const;
                    void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Energy Storage System
                    uint32_t EnergyStorageSystemDataBitCount() const;
                    void PackData( const EnergyStorageSystemData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( EnergyStorageSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Engineering Station Section
            struct EngineeringStationSection
            {
                /// Data for Engineering Station Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ConfigurationData
                {
                    HamJet::Types::HJTypes::EngineeringStationRole Role = HamJet::Types::Default<HamJet::Types::HJTypes::EngineeringStationRole>();
                    bool IsValid();
                };
                ConfigurationData Configuration;
                /// Packing/Unpacking functions for Data in Engineering Station Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Engineer HMI Section
                struct EngineerHMISection
                {
                    /// Data for Engineer HMI Section
                    struct ProviderData
                    {
                        HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                        bool IsValid();
                    };
                    ProviderData Provider;
                    /// Packing/Unpacking functions for Data in Engineer HMI Section:
                    /// Provider
                    uint32_t ProviderDataBitCount() const;
                    void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Engineer HMI Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                EngineerHMISection EngineerHMI;
                /// End of Engineer HMI Section


                /// Packing/Unpacking functions for Engineering Station Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumEngineeringStationCount = 8;
            static const uint32_t EngineeringStationCountWidth = 4;
            uint8_t EngineeringStationCount;
            EngineeringStationSection EngineeringStation[MaximumEngineeringStationCount];
            /// End of Engineering Station Section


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
                    bool IgnoreLock;
                    bool AutopilotIsAllowed;
                    bool DP1IsAllowed;
                    bool DP2IsAllowed;
                    bool DP3IsAllowed;
                    HamJet::Types::HJTypes::ControlStationName Name = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
                    bool IsValid();
                };
                ConfigurationData Configuration;
                struct BackupControlSetData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    HamJet::Types::HJTypes::PropulsionLineLocation Target = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                    bool IsValid();
                };
                static const uint32_t MaximumBackupControlSetCount = 6;
                static const uint32_t BackupControlSetCountWidth = 4;
                uint8_t BackupControlSetCount;
                BackupControlSetData BackupControlSet[MaximumBackupControlSetCount];
                struct FireFightingControlSetData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    HamJet::Types::HJTypes::PropulsionLineLocation Target = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                    bool IsValid();
                };
                static const uint32_t MaximumFireFightingControlSetCount = 6;
                static const uint32_t FireFightingControlSetCountWidth = 4;
                uint8_t FireFightingControlSetCount;
                FireFightingControlSetData FireFightingControlSet[MaximumFireFightingControlSetCount];
                /// Packing/Unpacking functions for Data in Control Station Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Backup Control Set
                uint32_t BackupControlSetDataBitCount() const;
                void PackData( const BackupControlSetData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( BackupControlSetData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Fire Fighting Control Set
                uint32_t FireFightingControlSetDataBitCount() const;
                void PackData( const FireFightingControlSetData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( FireFightingControlSetData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                    bool IsAftFacing;
                    bool FiFiIsAllowed;
                    bool IsValid();
                };
                ConfigurationData Configuration;
                struct AssociatedOperatorHMIData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                bool AssociatedOperatorHMIIsFitted;
                AssociatedOperatorHMIData AssociatedOperatorHMI;
                /// Packing/Unpacking functions for Data in Operating Position Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Associated Operator HMI
                uint32_t AssociatedOperatorHMIDataBitCount() const;
                void PackData( const AssociatedOperatorHMIData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( AssociatedOperatorHMIData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Operator HMI Section
                struct OperatorHMISection
                {
                    /// Data for Operator HMI Section
                    struct ProviderData
                    {
                        HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                        HamJet::Types::AVX3Types::OperatorHMIRole Role = HamJet::Types::Default<HamJet::Types::AVX3Types::OperatorHMIRole>();
                        bool IsValid();
                    };
                    ProviderData Provider;
                    struct GearboxInputData
                    {
                        HamJet::Types::HJTypes::PropulsionLineLocation Target = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                        bool IsValid();
                    };
                    static const uint32_t MaximumGearboxInputCount = 5;
                    static const uint32_t GearboxInputCountWidth = 4;
                    uint8_t GearboxInputCount;
                    GearboxInputData GearboxInput[MaximumGearboxInputCount];
                    /// Packing/Unpacking functions for Data in Operator HMI Section:
                    /// Provider
                    uint32_t ProviderDataBitCount() const;
                    void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Gearbox Input
                    uint32_t GearboxInputDataBitCount() const;
                    void PackData( const GearboxInputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( GearboxInputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Operator HMI Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                static const uint32_t MaximumOperatorHMICount = 2;
                static const uint32_t OperatorHMICountWidth = 4;
                uint8_t OperatorHMICount;
                OperatorHMISection OperatorHMI[MaximumOperatorHMICount];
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
                /// Packing/Unpacking functions for Data in Standard Control Set Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Helm
                uint32_t HelmDataBitCount() const;
                void PackData( const HelmData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( HelmData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// External Illumination Control Interface Section
            struct ExternalIlluminationControlInterfaceSection
            {
                /// Data for External Illumination Control Interface Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ProviderData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                ProviderData Provider;
                /// Packing/Unpacking functions for Data in External Illumination Control Interface Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for External Illumination Control Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumExternalIlluminationControlInterfaceCount = 6;
            static const uint32_t ExternalIlluminationControlInterfaceCountWidth = 4;
            uint8_t ExternalIlluminationControlInterfaceCount;
            ExternalIlluminationControlInterfaceSection ExternalIlluminationControlInterface[MaximumExternalIlluminationControlInterfaceCount];
            /// End of External Illumination Control Interface Section


            /// External Control Station Section
            struct ExternalControlStationSection
            {
                /// Data for External Control Station Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ConfigurationData
                {
                    bool IgnoreLock;
                    HamJet::Types::HJTypes::ControlStationName Name = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
                    bool IsValid();
                };
                ConfigurationData Configuration;
                struct ProviderData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                ProviderData Provider;
                /// Packing/Unpacking functions for Data in External Control Station Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for External Control Station Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumExternalControlStationCount = 2;
            static const uint32_t ExternalControlStationCountWidth = 4;
            uint8_t ExternalControlStationCount;
            ExternalControlStationSection ExternalControlStation[MaximumExternalControlStationCount];
            /// End of External Control Station Section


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
                bool ThrustVectorControlMethodIsEnabled;
                bool IsLockable;
                bool IsExemptFromRegistration;
                bool SDUBackupIsFitted;
                bool IsValid();
            };
            LocalData Local;
            struct VesselData
            {
                HamJet::Types::HJTypes::VesselPropulsionType PropulsionType = HamJet::Types::Default<HamJet::Types::HJTypes::VesselPropulsionType>();
                bool HybridBoostModeIsFitted;
                bool HybridGenerationModeIsFitted;
                bool HybridAutomaticModeIsFitted;
                bool HybridPowerModeDependsOnBatterySOC;
                bool HybridBoostModeRequiresButtonHold;
                bool FFSIsFitted;
                bool DPIsFitted;
                bool IsValid();
            };
            VesselData Vessel;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Local
            uint32_t LocalDataBitCount() const;
            void PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
            struct AutopilotData
            {
                HamJet::Types::HJTypes::PercentageShort EngageLimit;
                bool AutopilotPreventsDP;
                bool IsValid();
            };
            AutopilotData Autopilot;
            struct StandardControlData
            {
                HamJet::Types::HJTypes::ValidatedUInt8 HelmWheelCurveId;
                HamJet::Types::HJTypes::ValidatedUInt8 HelmJoystickCurveId;
                HamJet::Types::HJTypes::ValidatedUInt8 HelmTillerCurveId;
                HamJet::Types::HJTypes::ValidatedUInt8 SteeringJoystickCurveId;
                bool BucketAssistedSteeringOn;
                HamJet::Types::HJTypes::PercentageShort LeverWidth;
                bool CentreDemandAllocationIsCalculated;
                HamJet::Types::HJTypes::PercentageShort CentreDemandAllocationBias;
                HamJet::Types::HJTypes::PercentageUnipolar CombinedLeverMaximumAsternThrottle;
                bool IsValid();
            };
            StandardControlData StandardControl;
            struct ThrottleLeverCurveData
            {
                HamJet::Types::HJTypes::PercentageUnipolar Input;
                HamJet::Types::HJTypes::PercentageUnipolar Demand;
                bool IsValid();
            };
            static const uint32_t MaximumThrottleLeverCurveCount = 15;
            static const uint32_t ThrottleLeverCurveCountWidth = 4;
            uint8_t ThrottleLeverCurveCount;
            ThrottleLeverCurveData ThrottleLeverCurve[MaximumThrottleLeverCurveCount];
            struct ThreeAxisControlData
            {
                HamJet::Types::HJTypes::PercentageShort InitialMaximumSwayThrottle;
                HamJet::Types::HJTypes::PercentageShort InitialMaximumAheadThrottle;
                HamJet::Types::HJTypes::PercentageShort InitialMaximumAsternThrottle;
                HamJet::Types::HJTypes::PercentageShort InitialMaximumYawThrottle;
                HamJet::Types::HJTypes::AngleDegrees InitialSwayHeadingCompensation;
                HamJet::Types::HJTypes::PercentageShort InitialSwaySurgeCompensation;
                HamJet::Types::HJTypes::PercentageShort FullAheadDemand;
                HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband;
                HamJet::Types::HJTypes::PercentageShort InitialMaximumThrottle;
                HamJet::Types::HJTypes::PercentageShort IdleThrottleMaximum;
                HamJet::Types::HJTypes::PercentageShort FullThrottleMinimum;
                bool IsValid();
            };
            ThreeAxisControlData ThreeAxisControl;
            struct GearboxControlData
            {
                HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime;
                HamJet::Types::HJTypes::TimeInterval ElectricShaftEngagementWaitTime;
                HamJet::Types::HJTypes::PercentageBipolarShortish AutomaticShaftEngagementReverseDuctThreshold;
                HamJet::Types::HJTypes::PercentageShortFine AutomaticShaftEngagementThrottleThreshold;
                HamJet::Types::HJTypes::TimeInterval AutomaticShaftEngagementDelay;
                HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelay;
                bool IsValid();
            };
            GearboxControlData GearboxControl;
            struct EngineControlData
            {
                HamJet::Types::HJTypes::PercentageShort MaximumIdleThrottleAdjustment;
                HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleLimit;
                HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleJack;
                bool IsValid();
            };
            EngineControlData EngineControl;
            struct HMIData
            {
                bool IlluminationOffIsAllowed;
                bool NightVisionModeIsAllowed;
                bool IsValid();
            };
            HMIData HMI;
            struct AdvancedControlsData
            {
                HamJet::Types::HJTypes::TimeInterval SettleTimeout;
                HamJet::Types::HJTypes::Velocity SurgeStationaryLimit;
                HamJet::Types::HJTypes::Velocity SwayStationaryLimit;
                HamJet::Types::HJTypes::AngularVelocity YawStationaryLimit;
                bool OnlyUseOuterPropulsionLines;
                bool AllowAdvancedControlsInElectricMode;
                bool IsValid();
            };
            AdvancedControlsData AdvancedControls;
            struct JetOffsetsData
            {
                HamJet::Types::HJTypes::LengthHigh InX;
                HamJet::Types::HJTypes::Length InY;
                bool IsValid();
            };
            static const uint32_t MaximumJetOffsetsCount = 6;
            static const uint32_t JetOffsetsCountWidth = 4;
            uint8_t JetOffsetsCount;
            JetOffsetsData JetOffsets[MaximumJetOffsetsCount];
            struct ShoreChargingData
            {
                HamJet::Types::HJTypes::TimeIntervalVeryHigh ChargePermissionExpiryTime;
                bool IsValid();
            };
            ShoreChargingData ShoreCharging;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// Autopilot
            uint32_t AutopilotDataBitCount() const;
            void PackData( const AutopilotData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AutopilotData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// StandardControl
            uint32_t StandardControlDataBitCount() const;
            void PackData( const StandardControlData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( StandardControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Throttle Lever Curve
            uint32_t ThrottleLeverCurveDataBitCount() const;
            void PackData( const ThrottleLeverCurveData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ThrottleLeverCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// ThreeAxisControl
            uint32_t ThreeAxisControlDataBitCount() const;
            void PackData( const ThreeAxisControlData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ThreeAxisControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Gearbox Control
            uint32_t GearboxControlDataBitCount() const;
            void PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Engine Control
            uint32_t EngineControlDataBitCount() const;
            void PackData( const EngineControlData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( EngineControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// HMI
            uint32_t HMIDataBitCount() const;
            void PackData( const HMIData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( HMIData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Advanced Controls
            uint32_t AdvancedControlsDataBitCount() const;
            void PackData( const AdvancedControlsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AdvancedControlsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Jet Offsets
            uint32_t JetOffsetsDataBitCount() const;
            void PackData( const JetOffsetsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( JetOffsetsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Shore Charging
            uint32_t ShoreChargingDataBitCount() const;
            void PackData( const ShoreChargingData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ShoreChargingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Fire Fighting Section
            struct FireFightingSection
            {
                /// Data for Fire Fighting Section
                struct FiFiThrottleData
                {
                    HamJet::Types::HJTypes::PercentageShortish Maximum;
                    HamJet::Types::HJTypes::RatioHighShort Sensitivity;
                    bool IsValid();
                };
                static const uint32_t MaximumFiFiThrottleCount = 6;
                static const uint32_t FiFiThrottleCountWidth = 4;
                uint8_t FiFiThrottleCount;
                FiFiThrottleData FiFiThrottle[MaximumFiFiThrottleCount];
                struct FFSControlData
                {
                    bool FiFiIsAllowedInThreeAxisControl;
                    bool IsValid();
                };
                FFSControlData FFSControl;
                /// Packing/Unpacking functions for Data in Fire Fighting Section:
                /// FiFi Throttle
                uint32_t FiFiThrottleDataBitCount() const;
                void PackData( const FiFiThrottleData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( FiFiThrottleData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// FFS Control
                uint32_t FFSControlDataBitCount() const;
                void PackData( const FFSControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( FFSControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Fire Fighting Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            FireFightingSection FireFighting;
            /// End of Fire Fighting Section


            /// Packing/Unpacking functions for Parameters Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ParametersSection Parameters;
        /// End of Parameters Section


        /// System Ring Bus Cross Segment Units Section
        struct SystemRingBusCrossSegmentUnitsSection
        {
            /// Data for System Ring Bus Cross Segment Units Section
            struct ExpectedUnitData
            {
                HamJet::Types::AVX3Types::UnitType UnitType = HamJet::Types::Default<HamJet::Types::AVX3Types::UnitType>();
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                HamJet::Types::AVX3Types::SystemContext SystemContext = HamJet::Types::Default<HamJet::Types::AVX3Types::SystemContext>();
                bool IsValid();
            };
            static const uint32_t MaximumExpectedUnitCount = 15;
            static const uint32_t ExpectedUnitCountWidth = 4;
            uint8_t ExpectedUnitCount;
            ExpectedUnitData ExpectedUnit[MaximumExpectedUnitCount];
            struct IgnoredUnitData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumIgnoredUnitCount = 4;
            static const uint32_t IgnoredUnitCountWidth = 4;
            uint8_t IgnoredUnitCount;
            IgnoredUnitData IgnoredUnit[MaximumIgnoredUnitCount];
            /// Packing/Unpacking functions for Data in System Ring Bus Cross Segment Units Section:
            /// Expected Unit
            uint32_t ExpectedUnitDataBitCount() const;
            void PackData( const ExpectedUnitData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ExpectedUnitData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Ignored Unit
            uint32_t IgnoredUnitDataBitCount() const;
            void PackData( const IgnoredUnitData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( IgnoredUnitData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for System Ring Bus Cross Segment Units Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        SystemRingBusCrossSegmentUnitsSection SystemRingBusCrossSegmentUnits;
        /// End of System Ring Bus Cross Segment Units Section


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t VCUControlNodeRecordSize  = sizeof( VCUControlNodeRecord );
}
// namespace AVX3


