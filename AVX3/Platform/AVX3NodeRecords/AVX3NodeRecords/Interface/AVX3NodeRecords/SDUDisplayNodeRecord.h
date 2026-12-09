/// Node Record for a SDUDisplay Node
///
/// @file SDUDisplayNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/SDUDisplayNodeRecord.h Definitions/SDUDisplayNodeRecord.xml
///
/// @file SDUDisplayNodeRecord.h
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
    class SDUDisplayNodeRecord : public HamJet::Data::Utilities::IPackable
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
            struct AdvancedControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumAdvancedControllerCount = 2;
            static const uint32_t AdvancedControllerCountWidth = 4;
            uint8_t AdvancedControllerCount;
            AdvancedControllerData AdvancedController[MaximumAdvancedControllerCount];
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Remote Controller
            uint32_t RemoteControllerDataBitCount() const;
            void PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Advanced Controller
            uint32_t AdvancedControllerDataBitCount() const;
            void PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Propulsion Line Section
            struct PropulsionLineSection
            {
                /// Data for Propulsion Line Section
                struct PropulsionControllerData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    HamJet::Types::HJTypes::PropulsionLineLocation Location = HamJet::Types::Default<HamJet::Types::HJTypes::PropulsionLineLocation>();
                    HamJet::Types::HJTypes::JetRole JetRole = HamJet::Types::Default<HamJet::Types::HJTypes::JetRole>();
                    bool ShaftEngagementControlIsFitted;
                    HamJet::Types::AVX3Types::SoftkeyInstance ShaftEngagementSoftkey;
                    bool FFSIsFitted;
                    bool IsValid();
                };
                PropulsionControllerData PropulsionController;
                struct JetControllerData
                {
                    HamJet::Types::AVX3Types::DesignReference SteeringBearingUnitDesignReference;
                    HamJet::Types::AVX3Types::DesignReference ReverseHydraulicUnitDesignReference;
                    bool IsValid();
                };
                JetControllerData JetController;
                struct ElectricMachineInterfaceData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                bool ElectricMachineInterfaceIsFitted;
                ElectricMachineInterfaceData ElectricMachineInterface;
                struct SensorsData
                {
                    bool HydraulicOilTemperatureSensorIsFitted;
                    bool HydraulicOilPressureSensorIsFitted;
                    bool HydraulicOilLevelSensorIsFitted;
                    bool BearingOilTemperatureSensorIsFitted;
                    bool BearingOilPressureSensorIsFitted;
                    bool BearingOilLevelSensorIsFitted;
                    bool IsValid();
                };
                SensorsData Sensors;
                /// Packing/Unpacking functions for Data in Propulsion Line Section:
                /// Propulsion Controller
                uint32_t PropulsionControllerDataBitCount() const;
                void PackData( const PropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( PropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Jet Controller
                uint32_t JetControllerDataBitCount() const;
                void PackData( const JetControllerData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( JetControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Electric Machine Interface
                uint32_t ElectricMachineInterfaceDataBitCount() const;
                void PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Sensors
                uint32_t SensorsDataBitCount() const;
                void PackData( const SensorsData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( SensorsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                /// Engineer Support Interface Section
                struct EngineerSupportInterfaceSection
                {
                    /// Data for Engineer Support Interface Section
                    struct ProviderData
                    {
                        HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                        bool IsValid();
                    };
                    ProviderData Provider;
                    /// Packing/Unpacking functions for Data in Engineer Support Interface Section:
                    /// Provider
                    uint32_t ProviderDataBitCount() const;
                    void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for Engineer Support Interface Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                EngineerSupportInterfaceSection EngineerSupportInterface;
                /// End of Engineer Support Interface Section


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
                /// Packing/Unpacking functions for Data in Operating Position Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Configuration
                uint32_t ConfigurationDataBitCount() const;
                void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Operator Support Interface Section
            struct OperatorSupportInterfaceSection
            {
                /// Data for Operator Support Interface Section
                struct ContextData
                {
                    HamJet::Types::HJTypes::AreaIndex AreaIndex;
                    HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
                    bool IsValid();
                };
                ContextData Context;
                struct ProviderData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                ProviderData Provider;
                /// Packing/Unpacking functions for Data in Operator Support Interface Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Operator Support Interface Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            static const uint32_t MaximumOperatorSupportInterfaceCount = 15;
            static const uint32_t OperatorSupportInterfaceCountWidth = 4;
            uint8_t OperatorSupportInterfaceCount;
            OperatorSupportInterfaceSection OperatorSupportInterface[MaximumOperatorSupportInterfaceCount];
            /// End of Operator Support Interface Section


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


            /// Associated Alarm Ack Or Silence HMI Section
            struct AssociatedAlarmAckOrSilenceHMISection
            {
                /// Data for Associated Alarm Ack Or Silence HMI Section
                struct ProviderData
                {
                    HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                    bool IsValid();
                };
                ProviderData Provider;
                /// Packing/Unpacking functions for Data in Associated Alarm Ack Or Silence HMI Section:
                /// Provider
                uint32_t ProviderDataBitCount() const;
                void PackData( const ProviderData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ProviderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Packing/Unpacking functions for Associated Alarm Ack Or Silence HMI Section:
                uint32_t SectionBitCount() const;
                void PackSection( HamJet::Data::Utilities::Packer& packer );
                bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                bool IsValid();
            };
            bool AssociatedAlarmAckOrSilenceHMIIsFitted;
            AssociatedAlarmAckOrSilenceHMISection AssociatedAlarmAckOrSilenceHMI;
            /// End of Associated Alarm Ack Or Silence HMI Section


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
                        bool EnergyStorageSystemIsFitted;
                        bool ShoreChargingIsFitted;
                        bool IsValid();
                    };
                    ConfigurationData Configuration;
                    /// Packing/Unpacking functions for Data in Electrical System Section:
                    /// Context
                    uint32_t ContextDataBitCount() const;
                    void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Configuration
                    uint32_t ConfigurationDataBitCount() const;
                    void PackData( const ConfigurationData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( ConfigurationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


        /// Parameters Section
        struct ParametersSection
        {
            /// Data for Parameters Section
            struct HMIData
            {
                HamJet::Types::HJTypes::LanguageCode Language = HamJet::Types::Default<HamJet::Types::HJTypes::LanguageCode>();
                bool AdjustmentsMenuIsEnabled;
                bool RPMDisplayIsEnabled;
                bool IsValid();
            };
            HMIData HMI;
            struct OperatingPositionData
            {
                bool ReverseAndThrottleAreSwapped;
                bool IsValid();
            };
            bool OperatingPositionIsFitted;
            OperatingPositionData OperatingPosition;
            struct SecurityData
            {
                HamJet::Types::HJTypes::FourDigitPIN SupportPIN;
                bool IsValid();
            };
            SecurityData Security;
            struct GearboxRatiosData
            {
                HamJet::Types::HJTypes::RatioHigh DriveRatio;
                HamJet::Types::HJTypes::RatioHigh BackflushRatio;
                HamJet::Types::HJTypes::RatioHigh DriveHighRatio;
                bool IsValid();
            };
            static const uint32_t MaximumGearboxRatiosCount = 6;
            static const uint32_t GearboxRatiosCountWidth = 4;
            uint8_t GearboxRatiosCount;
            GearboxRatiosData GearboxRatios[MaximumGearboxRatiosCount];
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// HMI
            uint32_t HMIDataBitCount() const;
            void PackData( const HMIData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( HMIData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Operating Position
            uint32_t OperatingPositionDataBitCount() const;
            void PackData( const OperatingPositionData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( OperatingPositionData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Security
            uint32_t SecurityDataBitCount() const;
            void PackData( const SecurityData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( SecurityData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Gearbox Ratios
            uint32_t GearboxRatiosDataBitCount() const;
            void PackData( const GearboxRatiosData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GearboxRatiosData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                bool VesselDisplayOrientationIsInverted;
                bool ReverseIsInverted;
                bool IsValid();
            };
            LocalData Local;
            struct VesselData
            {
                bool IsLockable;
                bool SDUBackupIsFitted;
                HamJet::Types::HJTypes::VesselPropulsionType PropulsionType = HamJet::Types::Default<HamJet::Types::HJTypes::VesselPropulsionType>();
                bool HybridBoostModeIsFitted;
                bool HybridGenerationModeIsFitted;
                bool HybridAutomaticModeIsFitted;
                bool IsValid();
            };
            VesselData Vessel;
            struct ElectricalSystemData
            {
                bool FaultClearingIsFitted;
                bool SwitchboardStartIsFitted;
                bool GensetStartIsFitted;
                bool StopIsFitted;
                bool GensetWarmUpIsFitted;
                bool IsValid();
            };
            ElectricalSystemData ElectricalSystem;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Local
            uint32_t LocalDataBitCount() const;
            void PackData( const LocalData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Vessel
            uint32_t VesselDataBitCount() const;
            void PackData( const VesselData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electrical System
            uint32_t ElectricalSystemDataBitCount() const;
            void PackData( const ElectricalSystemData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ElectricalSystemData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
            struct TimeServerData
            {
                HamJet::Types::HJTypes::TimeSourceOrder SourceOrder;
                bool IsValid();
            };
            TimeServerData TimeServer;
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
            /// Time Server
            uint32_t TimeServerDataBitCount() const;
            void PackData( const TimeServerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( TimeServerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
    static constexpr uint32_t SDUDisplayNodeRecordSize  = sizeof( SDUDisplayNodeRecord );
}
// namespace AVX3


