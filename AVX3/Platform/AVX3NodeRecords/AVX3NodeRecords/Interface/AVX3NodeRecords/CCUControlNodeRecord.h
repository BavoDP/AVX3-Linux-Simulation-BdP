/// Node Record for a CCUControl Node
///
/// @file CCUControlNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/CCUControlNodeRecord.h Definitions/CCUControlNodeRecord.xml
///
/// @file CCUControlNodeRecord.h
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
    class CCUControlNodeRecord : public HamJet::Data::Utilities::IPackable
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
            bool PeerRemoteControllerIsFitted;
            PeerRemoteControllerData PeerRemoteController;
            struct PeerMeasurementsBackupStoreData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool PeerMeasurementsBackupStoreIsFitted;
            PeerMeasurementsBackupStoreData PeerMeasurementsBackupStore;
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
            /// Voyage Data Recorder Interface
            uint32_t VoyageDataRecorderInterfaceDataBitCount() const;
            void PackData( const VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VoyageDataRecorderInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Peer Remote Controller
            uint32_t PeerRemoteControllerDataBitCount() const;
            void PackData( const PeerRemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PeerRemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Peer Measurements Backup Store
            uint32_t PeerMeasurementsBackupStoreDataBitCount() const;
            void PackData( const PeerMeasurementsBackupStoreData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PeerMeasurementsBackupStoreData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                    bool IgnoreLock;
                    bool AutopilotIsAllowed;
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
                    bool IsAftFacing;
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
                bool EngineDisengageInputIsFitted;
                HamJet::Types::HJTypes::HydraulicPowerDetectionMethod HydraulicPowerDetectionMethod = HamJet::Types::Default<HamJet::Types::HJTypes::HydraulicPowerDetectionMethod>();
                bool SDUBackupIsFitted;
                bool AllowHybridModeTransitionsAtSpeed;
                bool AllowShaftEngagementControlInGeneration;
                bool AllowTransitionsBetweenGenerationAndElectric;
                bool GenerationPowerControlIsFitted;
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
                bool IsValid();
            };
            VesselData Vessel;
            struct GearboxInterfaceData
            {
                HamJet::Types::HJTypes::TimeInterval SimulatedFeedbackEngageTime;
                HamJet::Types::HJTypes::TimeInterval SimulatedFeedbackDisengageTime;
                HamJet::Types::HJTypes::OutputFunction DriveSolenoidOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState DriveSolenoidActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh DriveSolenoidPulseTime;
                HamJet::Types::HJTypes::OutputFunction NeutralSolenoidOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState NeutralSolenoidActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh NeutralSolenoidPulseTime;
                HamJet::Types::HJTypes::OutputFunction BackflushSolenoidOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState BackflushSolenoidActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh BackflushSolenoidPulseTime;
                HamJet::Types::HJTypes::InputFunction Feedback1InputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState Feedback1ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::InputFunction Feedback2InputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState Feedback2ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::InputFunction ShiftInhibit1InputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState ShiftInhibit1ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                bool IsValid();
            };
            GearboxInterfaceData GearboxInterface;
            struct EngineInterfaceData
            {
                bool UseInternalThrottleSwitching;
                HamJet::Types::HJTypes::ThrottleType PrimaryThrottleOutputType = HamJet::Types::Default<HamJet::Types::HJTypes::ThrottleType>();
                bool SecondaryThrottleOutputIsFitted;
                HamJet::Types::HJTypes::ThrottleType SecondaryThrottleOutputType = HamJet::Types::Default<HamJet::Types::HJTypes::ThrottleType>();
                bool PrimaryAndSecondaryThrottlesAreSimultaneous;
                bool ThrottleSelectIsWiredToIncrementDecrement;
                bool EngineStartInhibitOutputIsFitted;
                bool EngineStateInputIsFitted;
                bool EngineSpeedInputIsFitted;
                HamJet::Types::HJTypes::OutputFunction ThrottleSelectSwitchOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState ThrottleSelectSwitchActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleSelectSwitchPulseTime;
                HamJet::Types::HJTypes::OutputFunction ThrottleIncrementOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState ThrottleIncrementActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleIncrementPulseTime;
                HamJet::Types::HJTypes::OutputFunction ThrottleDecrementOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState ThrottleDecrementActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh ThrottleDecrementPulseTime;
                HamJet::Types::HJTypes::OutputFunction EngineStartInterlockOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState EngineStartInterlockActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineStartInterlockPulseTime;
                bool IsValid();
            };
            EngineInterfaceData EngineInterface;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Local
            uint32_t LocalDataBitCount() const;
            void PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Vessel
            uint32_t VesselDataBitCount() const;
            void PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Gearbox Interface
            uint32_t GearboxInterfaceDataBitCount() const;
            void PackData( const GearboxInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GearboxInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Engine Interface
            uint32_t EngineInterfaceDataBitCount() const;
            void PackData( const EngineInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( EngineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                bool ForceEngineIdleOnEntryToRemoteBackup;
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
            /// Propulsion Line Section
            struct PropulsionLineSection
            {
                /// Data for Propulsion Line Section
                struct PropulsionLineStateDetectionData
                {
                    HamJet::Types::HJTypes::RPM JetShaftSpeedThreshold;
                    HamJet::Types::HJTypes::PressureShort JetHydraulicOilPressureThreshold;
                    HamJet::Types::HJTypes::TimeInterval CheckEngineStateDelay;
                    HamJet::Types::HJTypes::TimeInterval HydraulicPowerTimeThreshold;
                    HamJet::Types::HJTypes::RPM JetShaftFreewheelingDetectionShaftSpeed;
                    HamJet::Types::HJTypes::TimeInterval JetShaftFreewheelingDetectionTime;
                    bool IsValid();
                };
                PropulsionLineStateDetectionData PropulsionLineStateDetection;
                struct PhysicalPropertiesData
                {
                    HamJet::Types::HJTypes::Density WaterDensity;
                    bool IsValid();
                };
                PhysicalPropertiesData PhysicalProperties;
                struct VectoredControlData
                {
                    HamJet::Types::HJTypes::PowerTremendouslyHighLong ImpellerRatingAt1000;
                    HamJet::Types::HJTypes::AngleDegreesBipolar JetDeadrise;
                    HamJet::Types::HJTypes::RPM UpperJetShaftSpeedLimit;
                    bool IsValid();
                };
                VectoredControlData VectoredControl;
                struct RelayData
                {
                    HamJet::Types::HJTypes::OutputFunction IdleSwitch1OutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                    HamJet::Types::HJTypes::SwitchState IdleSwitch1ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                    HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch1PulseTime;
                    bool IsValid();
                };
                RelayData Relay;
                /// Packing/Unpacking functions for Data in Propulsion Line Section:
                /// Propulsion Line State Detection
                uint32_t PropulsionLineStateDetectionDataBitCount() const;
                void PackData( const PropulsionLineStateDetectionData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( PropulsionLineStateDetectionData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Physical Properties
                uint32_t PhysicalPropertiesDataBitCount() const;
                void PackData( const PhysicalPropertiesData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( PhysicalPropertiesData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Vectored Control
                uint32_t VectoredControlDataBitCount() const;
                void PackData( const VectoredControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( VectoredControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Relay
                uint32_t RelayDataBitCount() const;
                void PackData( const RelayData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( RelayData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// System Section
                struct SystemSection
                {
                    /// Data for System Section
                    struct RampTimesData
                    {
                        HamJet::Types::HJTypes::TimeInterval SteeringRampTime;
                        HamJet::Types::HJTypes::TimeInterval ReverseRampTime;
                        HamJet::Types::HJTypes::TimeInterval ThrottleRampTime;
                        bool IsValid();
                    };
                    RampTimesData RampTimes;
                    struct ControlData
                    {
                        bool ForceEngineIdleOnEntryToBackupOrLocal;
                        bool ForceEngineDisengageOnEntryToBackupOrLocal;
                        bool ForceEngineDisengageOnExitFromBackupOrLocal;
                        bool ThrottleShutdownOnLossOfJetControl;
                        bool AllowRemoteJetControlDuringThrottleShutdown;
                        HamJet::Types::HJTypes::PercentageUnipolar ReverseDuctClearThrottleLimit;
                        HamJet::Types::HJTypes::TimeInterval ReverseDuctClearTimeout;
                        bool IsValid();
                    };
                    ControlData Control;
                    struct InterlocksData
                    {
                        HamJet::Types::HJTypes::PercentageUnipolar ReverseDuctProtectionThrottleLimit;
                        bool ReverseDuctThrottleInhibitIsEnabled;
                        bool IsValid();
                    };
                    InterlocksData Interlocks;
                    struct InternalCombustionPowertrainData
                    {
                        HamJet::Types::HJTypes::RPM IdleRPMDeadband;
                        bool IsValid();
                    };
                    InternalCombustionPowertrainData InternalCombustionPowertrain;
                    /// Packing/Unpacking functions for Data in System Section:
                    /// Ramp Times
                    uint32_t RampTimesDataBitCount() const;
                    void PackData( const RampTimesData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( RampTimesData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Control
                    uint32_t ControlDataBitCount() const;
                    void PackData( const ControlData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Interlocks
                    uint32_t InterlocksDataBitCount() const;
                    void PackData( const InterlocksData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( InterlocksData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Internal Combustion Powertrain
                    uint32_t InternalCombustionPowertrainDataBitCount() const;
                    void PackData( const InternalCombustionPowertrainData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( InternalCombustionPowertrainData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for System Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                SystemSection System;
                /// End of System Section


                /// Engine Interface Section
                struct EngineInterfaceSection
                {
                    /// Data for Engine Interface Section
                    struct ThrottleOutputData
                    {
                        HamJet::Types::HJTypes::PercentageUnipolar Minimum;
                        HamJet::Types::HJTypes::PercentageUnipolar Maximum;
                        HamJet::Types::HJTypes::PercentageUnipolar IdleSwitchThreshold;
                        HamJet::Types::HJTypes::PercentageUnipolar HighThrottleThreshold;
                        bool IsValid();
                    };
                    ThrottleOutputData ThrottleOutput;
                    struct RPMSensorData
                    {
                        HamJet::Types::HJTypes::ValidatedUInt8 ShaftFeatureCount;
                        bool IsValid();
                    };
                    RPMSensorData RPMSensor;
                    /// Packing/Unpacking functions for Data in Engine Interface Section:
                    /// Throttle Output
                    uint32_t ThrottleOutputDataBitCount() const;
                    void PackData( const ThrottleOutputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ThrottleOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// RPM Sensor
                    uint32_t RPMSensorDataBitCount() const;
                    void PackData( const RPMSensorData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( RPMSensorData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Primary Throttle Section
                    struct PrimaryThrottleSection
                    {
                        /// Data for Primary Throttle Section
                        struct BiasData
                        {
                            HamJet::Types::HJTypes::Voltage Voltage;
                            HamJet::Types::HJTypes::CurrentUltraLow Current;
                            HamJet::Types::HJTypes::ResistanceHigh ThrottleInputImpedance;
                            bool IsValid();
                        };
                        BiasData Bias;
                        struct VoltageData
                        {
                            HamJet::Types::HJTypes::Voltage Minimum;
                            HamJet::Types::HJTypes::Voltage Maximum;
                            bool IsValid();
                        };
                        bool VoltageIsFitted;
                        VoltageData Voltage;
                        struct CurrentData
                        {
                            HamJet::Types::HJTypes::CurrentUltraLow Minimum;
                            HamJet::Types::HJTypes::CurrentUltraLow Maximum;
                            bool IsValid();
                        };
                        bool CurrentIsFitted;
                        CurrentData Current;
                        struct FrequencyData
                        {
                            HamJet::Types::HJTypes::Voltage Voltage;
                            HamJet::Types::HJTypes::Frequency Minimum;
                            HamJet::Types::HJTypes::Frequency Maximum;
                            bool IsValid();
                        };
                        bool FrequencyIsFitted;
                        FrequencyData Frequency;
                        struct PWMData
                        {
                            HamJet::Types::HJTypes::Voltage Voltage;
                            HamJet::Types::HJTypes::Frequency Frequency;
                            HamJet::Types::HJTypes::PercentageUnipolar Minimum;
                            HamJet::Types::HJTypes::PercentageUnipolar Maximum;
                            bool IsValid();
                        };
                        bool PWMIsFitted;
                        PWMData PWM;
                        /// Packing/Unpacking functions for Data in Primary Throttle Section:
                        /// Bias
                        uint32_t BiasDataBitCount() const;
                        void PackData( const BiasData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( BiasData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Voltage
                        uint32_t VoltageDataBitCount() const;
                        void PackData( const VoltageData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( VoltageData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Current
                        uint32_t CurrentDataBitCount() const;
                        void PackData( const CurrentData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( CurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Frequency
                        uint32_t FrequencyDataBitCount() const;
                        void PackData( const FrequencyData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( FrequencyData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// PWM
                        uint32_t PWMDataBitCount() const;
                        void PackData( const PWMData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( PWMData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Packing/Unpacking functions for Primary Throttle Section:
                        uint32_t SectionBitCount() const;
                        void PackSection( HamJet::Data::Utilities::Packer& packer );
                        bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                        bool IsValid();
                    };
                    PrimaryThrottleSection PrimaryThrottle;
                    /// End of Primary Throttle Section


                    /// Secondary Throttle Section
                    struct SecondaryThrottleSection
                    {
                        /// Data for Secondary Throttle Section
                        struct BiasData
                        {
                            HamJet::Types::HJTypes::Voltage Voltage;
                            HamJet::Types::HJTypes::CurrentUltraLow Current;
                            HamJet::Types::HJTypes::ResistanceHigh ThrottleInputImpedance;
                            bool IsValid();
                        };
                        BiasData Bias;
                        struct VoltageData
                        {
                            HamJet::Types::HJTypes::Voltage Minimum;
                            HamJet::Types::HJTypes::Voltage Maximum;
                            bool IsValid();
                        };
                        bool VoltageIsFitted;
                        VoltageData Voltage;
                        struct CurrentData
                        {
                            HamJet::Types::HJTypes::CurrentUltraLow Minimum;
                            HamJet::Types::HJTypes::CurrentUltraLow Maximum;
                            bool IsValid();
                        };
                        bool CurrentIsFitted;
                        CurrentData Current;
                        struct FrequencyData
                        {
                            HamJet::Types::HJTypes::Voltage Voltage;
                            HamJet::Types::HJTypes::Frequency Minimum;
                            HamJet::Types::HJTypes::Frequency Maximum;
                            bool IsValid();
                        };
                        bool FrequencyIsFitted;
                        FrequencyData Frequency;
                        struct PWMData
                        {
                            HamJet::Types::HJTypes::Voltage Voltage;
                            HamJet::Types::HJTypes::Frequency Frequency;
                            HamJet::Types::HJTypes::PercentageUnipolar Minimum;
                            HamJet::Types::HJTypes::PercentageUnipolar Maximum;
                            bool IsValid();
                        };
                        bool PWMIsFitted;
                        PWMData PWM;
                        /// Packing/Unpacking functions for Data in Secondary Throttle Section:
                        /// Bias
                        uint32_t BiasDataBitCount() const;
                        void PackData( const BiasData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( BiasData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Voltage
                        uint32_t VoltageDataBitCount() const;
                        void PackData( const VoltageData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( VoltageData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Current
                        uint32_t CurrentDataBitCount() const;
                        void PackData( const CurrentData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( CurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Frequency
                        uint32_t FrequencyDataBitCount() const;
                        void PackData( const FrequencyData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( FrequencyData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// PWM
                        uint32_t PWMDataBitCount() const;
                        void PackData( const PWMData& data, HamJet::Data::Utilities::Packer& packer );
                        bool UnpackData( PWMData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                        /// Packing/Unpacking functions for Secondary Throttle Section:
                        uint32_t SectionBitCount() const;
                        void PackSection( HamJet::Data::Utilities::Packer& packer );
                        bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                        bool IsValid();
                    };
                    SecondaryThrottleSection SecondaryThrottle;
                    /// End of Secondary Throttle Section


                    /// Packing/Unpacking functions for Engine Interface Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                EngineInterfaceSection EngineInterface;
                /// End of Engine Interface Section


                /// Gearbox Interface Section
                struct GearboxInterfaceSection
                {
                    /// Data for Gearbox Interface Section
                    struct LimitsData
                    {
                        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputEngageLimit;
                        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputDisengageLimit;
                        HamJet::Types::HJTypes::PercentageUnipolar RemoteDriveIdleThrottleJack;
                        bool IsValid();
                    };
                    LimitsData Limits;
                    struct OutputMonitorData
                    {
                        HamJet::Types::HJTypes::Current DriveEngagedThreshold;
                        HamJet::Types::HJTypes::Current NeutralEngagedThreshold;
                        HamJet::Types::HJTypes::Current BackflushEngagedThreshold;
                        bool IsValid();
                    };
                    OutputMonitorData OutputMonitor;
                    struct ControlAvailabilityWhileEngineInLocalData
                    {
                        bool RemoteControlAvailable;
                        bool BackupControlAvailable;
                        bool LocalControlAvailable;
                        bool IsValid();
                    };
                    ControlAvailabilityWhileEngineInLocalData ControlAvailabilityWhileEngineInLocal;
                    struct RatiosData
                    {
                        HamJet::Types::HJTypes::RatioHigh DriveRatio;
                        HamJet::Types::HJTypes::RatioHigh BackflushRatio;
                        HamJet::Types::HJTypes::RatioHigh DriveHighRatio;
                        bool IsValid();
                    };
                    RatiosData Ratios;
                    /// Packing/Unpacking functions for Data in Gearbox Interface Section:
                    /// Limits
                    uint32_t LimitsDataBitCount() const;
                    void PackData( const LimitsData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( LimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Output Monitor
                    uint32_t OutputMonitorDataBitCount() const;
                    void PackData( const OutputMonitorData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( OutputMonitorData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Control Availability While Engine In Local
                    uint32_t ControlAvailabilityWhileEngineInLocalDataBitCount() const;
                    void PackData( const ControlAvailabilityWhileEngineInLocalData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ControlAvailabilityWhileEngineInLocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Ratios
                    uint32_t RatiosDataBitCount() const;
                    void PackData( const RatiosData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( RatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Gearbox Interface Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                GearboxInterfaceSection GearboxInterface;
                /// End of Gearbox Interface Section


                /// Emergency Disengage Section
                struct EmergencyDisengageSection
                {
                    /// Data for Emergency Disengage Section
                    struct SignalTypesData
                    {
                        HamJet::Types::HJTypes::TriggeringType EngineDisengageInputSignalType = HamJet::Types::Default<HamJet::Types::HJTypes::TriggeringType>();
                        bool IsValid();
                    };
                    SignalTypesData SignalTypes;
                    struct DelaysData
                    {
                        HamJet::Types::HJTypes::TimeInterval NeutralDelay;
                        bool IsValid();
                    };
                    DelaysData Delays;
                    /// Packing/Unpacking functions for Data in Emergency Disengage Section:
                    /// Signal Types
                    uint32_t SignalTypesDataBitCount() const;
                    void PackData( const SignalTypesData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( SignalTypesData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Delays
                    uint32_t DelaysDataBitCount() const;
                    void PackData( const DelaysData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( DelaysData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Emergency Disengage Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                EmergencyDisengageSection EmergencyDisengage;
                /// End of Emergency Disengage Section


                /// Jet Characteristics Section
                struct JetCharacteristicsSection
                {
                    /// Data for Jet Characteristics Section
                    struct PerformanceCharacteristicsData
                    {
                        HamJet::Types::HJTypes::PercentageShortish PumpEfficiency;
                        HamJet::Types::HJTypes::PercentageShortish InletEfficiency;
                        HamJet::Types::HJTypes::Ratio WakeFactor;
                        HamJet::Types::HJTypes::RatioHighShort MaximumStreamToVesselVelocityRatio;
                        HamJet::Types::HJTypes::Ratio StaticReductionFactor;
                        HamJet::Types::HJTypes::PercentageShortish DuctEfficiency;
                        bool IsValid();
                    };
                    PerformanceCharacteristicsData PerformanceCharacteristics;
                    struct GeometryData
                    {
                        HamJet::Types::HJTypes::LengthLow NozzleRadius;
                        HamJet::Types::HJTypes::LengthLow HorizontalSplitterToBucketPivot;
                        HamJet::Types::HJTypes::LengthLow BucketCylinderEndToBucketPivot;
                        HamJet::Types::HJTypes::LengthLow BucketCylinderPivotToBucketPivot;
                        HamJet::Types::HJTypes::LengthLow BucketPivotOffset;
                        HamJet::Types::HJTypes::AngleDegreesBipolar HorizontalSplitterToBucketCylinderEndAngle;
                        HamJet::Types::HJTypes::AngleDegreesBipolar BucketCylinderPivotAngle;
                        HamJet::Types::HJTypes::LengthLow BucketPivotToNozzlePivotOffset;
                        HamJet::Types::HJTypes::LengthLow MinimumBucketCylinderPivotToBucketCylinderEnd;
                        HamJet::Types::HJTypes::AngleDegreesBipolar DuctOutletAngleInVertical;
                        HamJet::Types::HJTypes::AngleDegreesBipolar DuctOutletAngleInHorizontal;
                        HamJet::Types::HJTypes::AngleDegreesBipolar SteeringNozzleLimit;
                        HamJet::Types::HJTypes::LengthLow MinimumBucketCylinderExtension;
                        HamJet::Types::HJTypes::LengthLow CutBucketCylinderExtension;
                        HamJet::Types::HJTypes::LengthLow DefaultZeroSpeedBucketCylinderExtension;
                        HamJet::Types::HJTypes::LengthLow MaximumBucketCylinderExtension;
                        HamJet::Types::HJTypes::PercentageUnipolar FullAheadStroke;
                        HamJet::Types::HJTypes::PercentageUnipolar FullReverseStroke;
                        HamJet::Types::HJTypes::AngleDegreesBipolar FullPortSteeringNozzleAngle;
                        HamJet::Types::HJTypes::AngleDegreesBipolar FullStarboardSteeringNozzleAngle;
                        HamJet::Types::HJTypes::PercentageUnipolar FullPortSteeringStroke;
                        HamJet::Types::HJTypes::PercentageUnipolar FullStarboardSteeringStroke;
                        bool IsValid();
                    };
                    GeometryData Geometry;
                    struct IterationData
                    {
                        HamJet::Types::HJTypes::RatioVeryHighBipolarShortish SteeringSlope;
                        HamJet::Types::HJTypes::RatioUltraHighBipolar BucketCylinderSlope;
                        bool IsValid();
                    };
                    IterationData Iteration;
                    struct JetSetupData
                    {
                        HamJet::Types::HJTypes::Current DefaultReverseCurrent;
                        HamJet::Types::HJTypes::Current DefaultSteeringCurrent;
                        bool IsValid();
                    };
                    JetSetupData JetSetup;
                    struct SteeringAxisResponseData
                    {
                        HamJet::Types::HJTypes::Ratio SensorRatio;
                        HamJet::Types::HJTypes::Position Extension;
                        bool IsValid();
                    };
                    static const uint32_t MaximumSteeringAxisResponseCount = 15;
                    static const uint32_t SteeringAxisResponseCountWidth = 4;
                    uint8_t SteeringAxisResponseCount;
                    SteeringAxisResponseData SteeringAxisResponse[MaximumSteeringAxisResponseCount];
                    struct ReverseAxisResponseData
                    {
                        HamJet::Types::HJTypes::Ratio SensorRatio;
                        HamJet::Types::HJTypes::Position Extension;
                        bool IsValid();
                    };
                    static const uint32_t MaximumReverseAxisResponseCount = 15;
                    static const uint32_t ReverseAxisResponseCountWidth = 4;
                    uint8_t ReverseAxisResponseCount;
                    ReverseAxisResponseData ReverseAxisResponse[MaximumReverseAxisResponseCount];
                    /// Packing/Unpacking functions for Data in Jet Characteristics Section:
                    /// Performance Characteristics
                    uint32_t PerformanceCharacteristicsDataBitCount() const;
                    void PackData( const PerformanceCharacteristicsData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( PerformanceCharacteristicsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Geometry
                    uint32_t GeometryDataBitCount() const;
                    void PackData( const GeometryData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( GeometryData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Iteration
                    uint32_t IterationDataBitCount() const;
                    void PackData( const IterationData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( IterationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Jet Setup
                    uint32_t JetSetupDataBitCount() const;
                    void PackData( const JetSetupData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( JetSetupData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Steering Axis Response
                    uint32_t SteeringAxisResponseDataBitCount() const;
                    void PackData( const SteeringAxisResponseData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( SteeringAxisResponseData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Reverse Axis Response
                    uint32_t ReverseAxisResponseDataBitCount() const;
                    void PackData( const ReverseAxisResponseData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ReverseAxisResponseData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Jet Characteristics Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                JetCharacteristicsSection JetCharacteristics;
                /// End of Jet Characteristics Section


                /// Jet Axis Controller Section
                struct JetAxisControllerSection
                {
                    /// Data for Jet Axis Controller Section
                    struct PositionSensingData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        bool PowerIs12V;
                        bool IsValid();
                    };
                    PositionSensingData PositionSensing;
                    struct SteeringPositionData
                    {
                        HamJet::Types::HJTypes::Gain Kp;
                        HamJet::Types::HJTypes::Gain Kd;
                        HamJet::Types::HJTypes::ValidatedUInt8 N;
                        HamJet::Types::HJTypes::Current IMax;
                        HamJet::Types::HJTypes::Current IThreshold;
                        HamJet::Types::HJTypes::Current ISlewLimit;
                        HamJet::Types::HJTypes::PercentageLowShort ErrorThreshold;
                        HamJet::Types::HJTypes::PercentageShort OpenLoopCurrent;
                        HamJet::Types::HJTypes::TimeInterval OpenLoopPulseTime;
                        HamJet::Types::HJTypes::TimeIntervalShort GiveUpOnUnachievedPositionTime;
                        HamJet::Types::HJTypes::Discrete SolenoidPolarityInversion = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                        HamJet::Types::HJTypes::Discrete PositionSensorPolarityInversion = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                        HamJet::Types::HJTypes::TimeIntervalLowShort StuckTimeout;
                        bool IsValid();
                    };
                    SteeringPositionData SteeringPosition;
                    struct ReversePositionData
                    {
                        HamJet::Types::HJTypes::Gain Kp;
                        HamJet::Types::HJTypes::Gain Kd;
                        HamJet::Types::HJTypes::ValidatedUInt8 N;
                        HamJet::Types::HJTypes::Current IMax;
                        HamJet::Types::HJTypes::Current IThreshold;
                        HamJet::Types::HJTypes::Current ISlewLimit;
                        HamJet::Types::HJTypes::PercentageLowShort ErrorThreshold;
                        HamJet::Types::HJTypes::PercentageShort OpenLoopCurrent;
                        HamJet::Types::HJTypes::TimeInterval OpenLoopPulseTime;
                        HamJet::Types::HJTypes::TimeIntervalShort GiveUpOnUnachievedPositionTime;
                        HamJet::Types::HJTypes::Discrete SolenoidPolarityInversion = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                        HamJet::Types::HJTypes::Discrete PositionSensorPolarityInversion = HamJet::Types::Default<HamJet::Types::HJTypes::Discrete>();
                        HamJet::Types::HJTypes::TimeIntervalLowShort StuckTimeout;
                        bool IsValid();
                    };
                    ReversePositionData ReversePosition;
                    struct SteeringCurrentData
                    {
                        HamJet::Types::HJTypes::ValidatedUInt16 Kp;
                        HamJet::Types::HJTypes::ValidatedUInt16 Ki;
                        HamJet::Types::HJTypes::Frequency PWMFrequency;
                        HamJet::Types::HJTypes::Frequency DitherFrequency;
                        HamJet::Types::HJTypes::Current DitherAmplitude;
                        bool IsValid();
                    };
                    SteeringCurrentData SteeringCurrent;
                    struct ReverseCurrentData
                    {
                        HamJet::Types::HJTypes::ValidatedUInt16 Kp;
                        HamJet::Types::HJTypes::ValidatedUInt16 Ki;
                        HamJet::Types::HJTypes::Frequency PWMFrequency;
                        HamJet::Types::HJTypes::Frequency DitherFrequency;
                        HamJet::Types::HJTypes::Current DitherAmplitude;
                        bool IsValid();
                    };
                    ReverseCurrentData ReverseCurrent;
                    /// Packing/Unpacking functions for Data in Jet Axis Controller Section:
                    /// Position Sensing
                    uint32_t PositionSensingDataBitCount() const;
                    void PackData( const PositionSensingData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( PositionSensingData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Steering Position
                    uint32_t SteeringPositionDataBitCount() const;
                    void PackData( const SteeringPositionData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( SteeringPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Reverse Position
                    uint32_t ReversePositionDataBitCount() const;
                    void PackData( const ReversePositionData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ReversePositionData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Steering Current
                    uint32_t SteeringCurrentDataBitCount() const;
                    void PackData( const SteeringCurrentData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( SteeringCurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Reverse Current
                    uint32_t ReverseCurrentDataBitCount() const;
                    void PackData( const ReverseCurrentData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ReverseCurrentData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Jet Axis Controller Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                JetAxisControllerSection JetAxisController;
                /// End of Jet Axis Controller Section


                /// Hybrid Propulsion Section
                struct HybridPropulsionSection
                {
                    /// Data for Hybrid Propulsion Section
                    struct RPMLimitsData
                    {
                        HamJet::Types::HJTypes::RPM IdleRPM;
                        HamJet::Types::HJTypes::RPM MaximumRPM;
                        HamJet::Types::HJTypes::RPM MaximumElectricOnlyRPM;
                        HamJet::Types::HJTypes::RPM MaximumDieselOnlyRPM;
                        HamJet::Types::HJTypes::RPM IdleElectricRPM;
                        HamJet::Types::HJTypes::PercentageUnipolar ThrottleForIdenticalDieselAndElectricRPM;
                        HamJet::Types::HJTypes::RPM MinimumAutomaticDieselRPM;
                        HamJet::Types::HJTypes::RPM MinimumGenerationEngageRPM;
                        HamJet::Types::HJTypes::RPM MaximumGenerationEngageRPM;
                        HamJet::Types::HJTypes::RPM GenerationEngageRPMTolerance;
                        HamJet::Types::HJTypes::RPM MinimumGenerationDisengageRPM;
                        HamJet::Types::HJTypes::RPM MaximumGenerationDisengageRPM;
                        HamJet::Types::HJTypes::RPM GenerationDisengageRPMTolerance;
                        bool IsValid();
                    };
                    RPMLimitsData RPMLimits;
                    struct EngineStartStopData
                    {
                        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartGiveUpTime;
                        HamJet::Types::HJTypes::TimeIntervalUltraHigh AutomaticEngineStopDelay;
                        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartStaggerDelay;
                        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartRampDelay;
                        HamJet::Types::HJTypes::TimeInterval AutomaticEngineStartRampTime;
                        bool RequireFirstEngineStartByOperator;
                        HamJet::Types::HJTypes::TimeInterval ZeroThrustElectricStopDelay;
                        HamJet::Types::HJTypes::TimeInterval AutomaticDieselToElectricDelay;
                        bool IsValid();
                    };
                    EngineStartStopData EngineStartStop;
                    struct ModeTransitionsData
                    {
                        HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime;
                        HamJet::Types::HJTypes::TimeInterval AuxiliaryClutchChangeWaitTime;
                        HamJet::Types::HJTypes::TimeInterval UpdateOutputsGiveUpTime;
                        HamJet::Types::HJTypes::PercentageUnipolar AtSpeedThrottleThreshold;
                        HamJet::Types::HJTypes::TorqueBipolar MatchedTorqueTolerance;
                        HamJet::Types::HJTypes::RPMBipolar ElectricMachineIsStoppedThreshold;
                        HamJet::Types::HJTypes::TorqueBipolar BoostIsDisengagedThreshold;
                        HamJet::Types::HJTypes::PowerUltraHighBipolar GenerationIsDisengagedThreshold;
                        bool IsValid();
                    };
                    ModeTransitionsData ModeTransitions;
                    struct GenerationPowerCurveData
                    {
                        HamJet::Types::HJTypes::RPMBipolar ShaftSpeed;
                        HamJet::Types::HJTypes::PowerUltraHigh Power;
                        bool IsValid();
                    };
                    static const uint32_t MaximumGenerationPowerCurveCount = 15;
                    static const uint32_t GenerationPowerCurveCountWidth = 4;
                    uint8_t GenerationPowerCurveCount;
                    GenerationPowerCurveData GenerationPowerCurve[MaximumGenerationPowerCurveCount];
                    struct HighSpeedBoostPowerCurveData
                    {
                        HamJet::Types::HJTypes::RPMBipolar ShaftSpeed;
                        HamJet::Types::HJTypes::PowerUltraHigh Power;
                        bool IsValid();
                    };
                    static const uint32_t MaximumHighSpeedBoostPowerCurveCount = 15;
                    static const uint32_t HighSpeedBoostPowerCurveCountWidth = 4;
                    uint8_t HighSpeedBoostPowerCurveCount;
                    HighSpeedBoostPowerCurveData HighSpeedBoostPowerCurve[MaximumHighSpeedBoostPowerCurveCount];
                    struct AllSpeedBoostPowerCurveData
                    {
                        HamJet::Types::HJTypes::RPMBipolar ShaftSpeed;
                        HamJet::Types::HJTypes::PowerUltraHigh Power;
                        bool IsValid();
                    };
                    static const uint32_t MaximumAllSpeedBoostPowerCurveCount = 15;
                    static const uint32_t AllSpeedBoostPowerCurveCountWidth = 4;
                    uint8_t AllSpeedBoostPowerCurveCount;
                    AllSpeedBoostPowerCurveData AllSpeedBoostPowerCurve[MaximumAllSpeedBoostPowerCurveCount];
                    /// Packing/Unpacking functions for Data in Hybrid Propulsion Section:
                    /// RPM Limits
                    uint32_t RPMLimitsDataBitCount() const;
                    void PackData( const RPMLimitsData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( RPMLimitsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Engine Start/Stop
                    uint32_t EngineStartStopDataBitCount() const;
                    void PackData( const EngineStartStopData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( EngineStartStopData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Mode Transitions
                    uint32_t ModeTransitionsDataBitCount() const;
                    void PackData( const ModeTransitionsData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ModeTransitionsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Generation Power Curve
                    uint32_t GenerationPowerCurveDataBitCount() const;
                    void PackData( const GenerationPowerCurveData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( GenerationPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// High-Speed Boost Power Curve
                    uint32_t HighSpeedBoostPowerCurveDataBitCount() const;
                    void PackData( const HighSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( HighSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// All-Speed Boost Power Curve
                    uint32_t AllSpeedBoostPowerCurveDataBitCount() const;
                    void PackData( const AllSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( AllSpeedBoostPowerCurveData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Hybrid Propulsion Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                HybridPropulsionSection HybridPropulsion;
                /// End of Hybrid Propulsion Section


                /// Jet Oil Status Section
                struct JetOilStatusSection
                {
                    /// Data for Jet Oil Status Section
                    struct HydraulicOilLevelData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool PowerIs12V;
                        bool EnablePullUp;
                        bool EnablePullDown;
                        HamJet::Types::HJTypes::Gain InputGain;
                        bool IsValid();
                    };
                    bool HydraulicOilLevelIsFitted;
                    HydraulicOilLevelData HydraulicOilLevel;
                    struct HydraulicOilTemperatureData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool PowerIs12V;
                        bool EnablePullUp;
                        bool EnablePullDown;
                        HamJet::Types::HJTypes::Gain InputGain;
                        HamJet::Types::HJTypes::GainSuperHighLong Gain;
                        HamJet::Types::HJTypes::TemperatureBipolar Offset;
                        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum;
                        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum;
                        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit;
                        bool IsValid();
                    };
                    bool HydraulicOilTemperatureIsFitted;
                    HydraulicOilTemperatureData HydraulicOilTemperature;
                    struct HydraulicOilPressureData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool PowerIs12V;
                        bool EnablePullUp;
                        bool EnablePullDown;
                        HamJet::Types::HJTypes::Gain InputGain;
                        HamJet::Types::HJTypes::GainSuperHighLong Gain;
                        HamJet::Types::HJTypes::PressureBipolar Offset;
                        HamJet::Types::HJTypes::PressureShort SensorMaximum;
                        HamJet::Types::HJTypes::PressureShort SensorMinimum;
                        HamJet::Types::HJTypes::PressureShort LowLimit;
                        HamJet::Types::HJTypes::PressureShort HighLimit;
                        bool IsValid();
                    };
                    bool HydraulicOilPressureIsFitted;
                    HydraulicOilPressureData HydraulicOilPressure;
                    struct BearingOilLevelData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool PowerIs12V;
                        bool EnablePullUp;
                        bool EnablePullDown;
                        HamJet::Types::HJTypes::Gain InputGain;
                        bool IsValid();
                    };
                    bool BearingOilLevelIsFitted;
                    BearingOilLevelData BearingOilLevel;
                    struct BearingOilTemperatureData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool PowerIs12V;
                        bool EnablePullUp;
                        bool EnablePullDown;
                        HamJet::Types::HJTypes::Gain InputGain;
                        HamJet::Types::HJTypes::GainSuperHighLong Gain;
                        HamJet::Types::HJTypes::TemperatureBipolar Offset;
                        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum;
                        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum;
                        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit;
                        bool IsValid();
                    };
                    bool BearingOilTemperatureIsFitted;
                    BearingOilTemperatureData BearingOilTemperature;
                    struct BearingOilPressureData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool PowerIs12V;
                        bool EnablePullUp;
                        bool EnablePullDown;
                        HamJet::Types::HJTypes::Gain InputGain;
                        bool IsValid();
                    };
                    bool BearingOilPressureIsFitted;
                    BearingOilPressureData BearingOilPressure;
                    /// Packing/Unpacking functions for Data in Jet Oil Status Section:
                    /// Hydraulic Oil Level
                    uint32_t HydraulicOilLevelDataBitCount() const;
                    void PackData( const HydraulicOilLevelData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( HydraulicOilLevelData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Hydraulic Oil Temperature
                    uint32_t HydraulicOilTemperatureDataBitCount() const;
                    void PackData( const HydraulicOilTemperatureData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( HydraulicOilTemperatureData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Hydraulic Oil Pressure
                    uint32_t HydraulicOilPressureDataBitCount() const;
                    void PackData( const HydraulicOilPressureData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( HydraulicOilPressureData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Bearing Oil Level
                    uint32_t BearingOilLevelDataBitCount() const;
                    void PackData( const BearingOilLevelData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BearingOilLevelData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Bearing Oil Temperature
                    uint32_t BearingOilTemperatureDataBitCount() const;
                    void PackData( const BearingOilTemperatureData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BearingOilTemperatureData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Bearing Oil Pressure
                    uint32_t BearingOilPressureDataBitCount() const;
                    void PackData( const BearingOilPressureData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( BearingOilPressureData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Jet Oil Status Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                JetOilStatusSection JetOilStatus;
                /// End of Jet Oil Status Section


                /// Jet Shaft Speed Section
                struct JetShaftSpeedSection
                {
                    /// Data for Jet Shaft Speed Section
                    struct ShaftSpeedInputData
                    {
                        HamJet::Types::HJTypes::ValidatedUInt8 FeatureCount;
                        bool PowerIs12V;
                        bool IsValid();
                    };
                    bool ShaftSpeedInputIsFitted;
                    ShaftSpeedInputData ShaftSpeedInput;
                    /// Packing/Unpacking functions for Data in Jet Shaft Speed Section:
                    /// Shaft Speed Input
                    uint32_t ShaftSpeedInputDataBitCount() const;
                    void PackData( const ShaftSpeedInputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ShaftSpeedInputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Jet Shaft Speed Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                JetShaftSpeedSection JetShaftSpeed;
                /// End of Jet Shaft Speed Section


                /// Packing/Unpacking functions for Propulsion Line Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            PropulsionLineSection PropulsionLine;
            /// End of Propulsion Line Section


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


        /// Expected Units Section
        struct ExpectedUnitsSection
        {
            /// Data for Expected Units Section
            struct UnitData
            {
                HamJet::Types::AVX3Types::UnitType UnitType = HamJet::Types::Default<HamJet::Types::AVX3Types::UnitType>();
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                HamJet::Types::AVX3Types::SystemContext SystemContext = HamJet::Types::Default<HamJet::Types::AVX3Types::SystemContext>();
                bool IsValid();
            };
            static const uint32_t MaximumUnitCount = 15;
            static const uint32_t UnitCountWidth = 4;
            uint8_t UnitCount;
            UnitData Unit[MaximumUnitCount];
            struct UnitExtendedData
            {
                HamJet::Types::AVX3Types::UnitType UnitType = HamJet::Types::Default<HamJet::Types::AVX3Types::UnitType>();
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                HamJet::Types::AVX3Types::SystemContext SystemContext = HamJet::Types::Default<HamJet::Types::AVX3Types::SystemContext>();
                bool IsValid();
            };
            static const uint32_t MaximumUnitExtendedCount = 13;
            static const uint32_t UnitExtendedCountWidth = 4;
            uint8_t UnitExtendedCount;
            UnitExtendedData UnitExtended[MaximumUnitExtendedCount];
            /// Packing/Unpacking functions for Data in Expected Units Section:
            /// Unit
            uint32_t UnitDataBitCount() const;
            void PackData( const UnitData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( UnitData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Unit Extended
            uint32_t UnitExtendedDataBitCount() const;
            void PackData( const UnitExtendedData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( UnitExtendedData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Packing/Unpacking functions for Expected Units Section:
            uint32_t SectionBitCount() const;
            void PackSection( HamJet::Data::Utilities::Packer& packer );
            bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
            bool IsValid();
        };
        ExpectedUnitsSection ExpectedUnits;
        /// End of Expected Units Section


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t CCUControlNodeRecordSize  = sizeof( CCUControlNodeRecord );
}
// namespace AVX3


