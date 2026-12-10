/// Node Record for a ACUControl Node
///
/// @file ACUControlNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/ACUControlNodeRecord.h Definitions/ACUControlNodeRecord.xml
///
/// @file ACUControlNodeRecord.h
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
    class ACUControlNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 13;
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
                /// Packing/Unpacking functions for Data in Control Station Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                /// Packing/Unpacking functions for Data in Operating Position Section:
                /// Context
                uint32_t ContextDataBitCount() const;
                void PackData( const ContextData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ContextData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                bool RTCMIsFitted;
                HamJet::Types::HJTypes::GPSType GPSType = HamJet::Types::Default<HamJet::Types::HJTypes::GPSType>();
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


        /// Parameters Section
        struct ParametersSection
        {
            /// Data for Parameters Section
            struct AHReferenceData
            {
                HamJet::Types::HJTypes::UnityScalarBipolarLong Qw;
                HamJet::Types::HJTypes::UnityScalarBipolarLong Qx;
                HamJet::Types::HJTypes::UnityScalarBipolarLong Qy;
                HamJet::Types::HJTypes::UnityScalarBipolarLong Qz;
                bool IsValid();
            };
            AHReferenceData AHReference;
            struct GPSAntennaLocationData
            {
                HamJet::Types::HJTypes::LengthBipolar OffsetX;
                HamJet::Types::HJTypes::LengthBipolar OffsetY;
                HamJet::Types::HJTypes::LengthBipolar OffsetZ;
                bool IsValid();
            };
            GPSAntennaLocationData GPSAntennaLocation;
            struct GPSBaudData
            {
                HamJet::Types::HJTypes::FrequencyHigh GPSBaudRate;
                bool IsValid();
            };
            GPSBaudData GPSBaud;
            struct MaximumVelocityData
            {
                HamJet::Types::HJTypes::Velocity MaximumSurgeVelocity;
                HamJet::Types::HJTypes::Velocity InitialMaximumSwayVelocity;
                HamJet::Types::HJTypes::AngularVelocity InitialMaximumYawVelocity;
                bool IsValid();
            };
            MaximumVelocityData MaximumVelocity;
            struct VesselCharacteristicsData
            {
                HamJet::Types::HJTypes::LengthHigh WaterlineLength;
                bool IsValid();
            };
            VesselCharacteristicsData VesselCharacteristics;
            struct AdvancedControlsData
            {
                HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband;
                HamJet::Types::HJTypes::DistanceSuperHighBipolarLong PositionJumpLimit;
                HamJet::Types::HJTypes::AngleDegrees HeadingJumpLimit;
                HamJet::Types::HJTypes::AngularVelocityCoarse NetRotationalVelocityLimit;
                HamJet::Types::HJTypes::PercentageLowShort HDOPLimit;
                HamJet::Types::HJTypes::TimeIntervalUltraHigh GPSMajorEventRecoveryTime;
                HamJet::Types::HJTypes::TimeIntervalUltraHigh GPSMinorEventRecoveryTime;
                bool SendExtendedVesselDynamicsMessages;
                HamJet::Types::HJTypes::Ratio ControllerEnvelopeProportion;
                HamJet::Types::HJTypes::Ratio FullThrustSteeringAllocationLimiterMargin;
                HamJet::Types::HJTypes::Velocity LowSpeedModeMaximumVelocity;
                HamJet::Types::HJTypes::Velocity HighSpeedModeMinimumVelocity;
                bool IsValid();
            };
            AdvancedControlsData AdvancedControls;
            struct InitialSurgeGainsData
            {
                HamJet::Types::HJTypes::GainSuperHighLong PositionKp;
                HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKp;
                HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKi;
                HamJet::Types::HJTypes::GainSuperHighLong RateKaw;
                bool IsValid();
            };
            InitialSurgeGainsData InitialSurgeGains;
            struct InitialSwayGainsData
            {
                HamJet::Types::HJTypes::GainSuperHighLong PositionKp;
                HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKp;
                HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKi;
                HamJet::Types::HJTypes::GainSuperHighLong RateKaw;
                bool IsValid();
            };
            InitialSwayGainsData InitialSwayGains;
            struct InitialYawGainsData
            {
                HamJet::Types::HJTypes::GainSuperHighLong PositionKp;
                HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKp;
                HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKi;
                HamJet::Types::HJTypes::GainSuperHighLong RateKaw;
                bool IsValid();
            };
            InitialYawGainsData InitialYawGains;
            struct AntiSwayData
            {
                HamJet::Types::HJTypes::GainSuperHighLong PositionKp;
                bool IsValid();
            };
            AntiSwayData AntiSway;
            struct VesselSetPointFilterTimeConstantsData
            {
                HamJet::Types::HJTypes::TimeInterval Surge;
                HamJet::Types::HJTypes::TimeInterval Sway;
                HamJet::Types::HJTypes::TimeInterval Yaw;
                bool IsValid();
            };
            VesselSetPointFilterTimeConstantsData VesselSetPointFilterTimeConstants;
            struct VesselVelocityFilterTimeConstantsData
            {
                HamJet::Types::HJTypes::TimeInterval Surge;
                HamJet::Types::HJTypes::TimeInterval Sway;
                HamJet::Types::HJTypes::TimeInterval Yaw;
                bool IsValid();
            };
            VesselVelocityFilterTimeConstantsData VesselVelocityFilterTimeConstants;
            struct ThreeAxisInputFilterTimeConstantsData
            {
                HamJet::Types::HJTypes::TimeInterval Surge;
                HamJet::Types::HJTypes::TimeInterval Sway;
                HamJet::Types::HJTypes::TimeInterval Yaw;
                bool IsValid();
            };
            ThreeAxisInputFilterTimeConstantsData ThreeAxisInputFilterTimeConstants;
            struct StandardInputFilterTimeConstantsData
            {
                HamJet::Types::HJTypes::TimeInterval Surge;
                HamJet::Types::HJTypes::TimeInterval Sway;
                HamJet::Types::HJTypes::TimeInterval Yaw;
                bool IsValid();
            };
            StandardInputFilterTimeConstantsData StandardInputFilterTimeConstants;
            /// Packing/Unpacking functions for Data in Parameters Section:
            /// AH Reference
            uint32_t AHReferenceDataBitCount() const;
            void PackData( const AHReferenceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AHReferenceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// GPS Antenna Location
            uint32_t GPSAntennaLocationDataBitCount() const;
            void PackData( const GPSAntennaLocationData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GPSAntennaLocationData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// GPS Baud
            uint32_t GPSBaudDataBitCount() const;
            void PackData( const GPSBaudData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GPSBaudData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Maximum Velocity
            uint32_t MaximumVelocityDataBitCount() const;
            void PackData( const MaximumVelocityData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( MaximumVelocityData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Vessel Characteristics
            uint32_t VesselCharacteristicsDataBitCount() const;
            void PackData( const VesselCharacteristicsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselCharacteristicsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Advanced Controls
            uint32_t AdvancedControlsDataBitCount() const;
            void PackData( const AdvancedControlsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AdvancedControlsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Initial Surge Gains
            uint32_t InitialSurgeGainsDataBitCount() const;
            void PackData( const InitialSurgeGainsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( InitialSurgeGainsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Initial Sway Gains
            uint32_t InitialSwayGainsDataBitCount() const;
            void PackData( const InitialSwayGainsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( InitialSwayGainsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Initial Yaw Gains
            uint32_t InitialYawGainsDataBitCount() const;
            void PackData( const InitialYawGainsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( InitialYawGainsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Anti Sway
            uint32_t AntiSwayDataBitCount() const;
            void PackData( const AntiSwayData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AntiSwayData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Vessel Set Point Filter Time Constants
            uint32_t VesselSetPointFilterTimeConstantsDataBitCount() const;
            void PackData( const VesselSetPointFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselSetPointFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Vessel Velocity Filter Time Constants
            uint32_t VesselVelocityFilterTimeConstantsDataBitCount() const;
            void PackData( const VesselVelocityFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( VesselVelocityFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Three Axis Input Filter Time Constants
            uint32_t ThreeAxisInputFilterTimeConstantsDataBitCount() const;
            void PackData( const ThreeAxisInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ThreeAxisInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Standard Input Filter Time Constants
            uint32_t StandardInputFilterTimeConstantsDataBitCount() const;
            void PackData( const StandardInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( StandardInputFilterTimeConstantsData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
            struct TimeServerData
            {
                HamJet::Types::HJTypes::TimeSourceOrder SourceOrder;
                bool IsValid();
            };
            TimeServerData TimeServer;
            /// Packing/Unpacking functions for Data in Context Section:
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
    static constexpr uint32_t ACUControlNodeRecordSize  = sizeof( ACUControlNodeRecord );
}
// namespace AVX3


