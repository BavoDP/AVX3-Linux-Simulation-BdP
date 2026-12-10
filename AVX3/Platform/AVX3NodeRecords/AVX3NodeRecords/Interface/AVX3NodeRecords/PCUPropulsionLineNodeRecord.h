/// Node Record for a PCUPropulsionLine Node
///
/// @file PCUPropulsionLineNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/PCUPropulsionLineNodeRecord.h Definitions/PCUPropulsionLineNodeRecord.xml
///
/// @file PCUPropulsionLineNodeRecord.h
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
    class PCUPropulsionLineNodeRecord : public HamJet::Data::Utilities::IPackable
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
            struct JetControllerData
            {
                HamJet::Types::AVX3Types::DesignReference SteeringBearingUnitDesignReference;
                HamJet::Types::AVX3Types::DesignReference ReverseHydraulicUnitDesignReference;
                bool IsValid();
            };
            bool JetControllerIsFitted;
            JetControllerData JetController;
            struct RemoteControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumRemoteControllerCount = 2;
            static const uint32_t RemoteControllerCountWidth = 4;
            uint8_t RemoteControllerCount;
            RemoteControllerData RemoteController[MaximumRemoteControllerCount];
            struct LocalControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool LocalControllerIsFitted;
            LocalControllerData LocalController;
            struct IOExpanderData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool IOExpanderIsFitted;
            IOExpanderData IOExpander;
            struct DirectPropulsionControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumDirectPropulsionControllerCount = 3;
            static const uint32_t DirectPropulsionControllerCountWidth = 4;
            uint8_t DirectPropulsionControllerCount;
            DirectPropulsionControllerData DirectPropulsionController[MaximumDirectPropulsionControllerCount];
            struct AdvancedControllerData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            static const uint32_t MaximumAdvancedControllerCount = 2;
            static const uint32_t AdvancedControllerCountWidth = 4;
            uint8_t AdvancedControllerCount;
            AdvancedControllerData AdvancedController[MaximumAdvancedControllerCount];
            struct ElectricMachineInterfaceData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsOnLocalPropulsionLineBus;
                bool IsValid();
            };
            bool ElectricMachineInterfaceIsFitted;
            ElectricMachineInterfaceData ElectricMachineInterface;
            struct ExternalHybridControlInterfaceData
            {
                HamJet::Types::AVX3Types::DesignReference UnitDesignReference;
                bool IsValid();
            };
            bool ExternalHybridControlInterfaceIsFitted;
            ExternalHybridControlInterfaceData ExternalHybridControlInterface;
            /// Packing/Unpacking functions for Data in Binding Section:
            /// Jet Controller
            uint32_t JetControllerDataBitCount() const;
            void PackData( const JetControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( JetControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Remote Controller
            uint32_t RemoteControllerDataBitCount() const;
            void PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Local Controller
            uint32_t LocalControllerDataBitCount() const;
            void PackData( const LocalControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( LocalControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// IO Expander
            uint32_t IOExpanderDataBitCount() const;
            void PackData( const IOExpanderData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( IOExpanderData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Direct Propulsion Controller
            uint32_t DirectPropulsionControllerDataBitCount() const;
            void PackData( const DirectPropulsionControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( DirectPropulsionControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Advanced Controller
            uint32_t AdvancedControllerDataBitCount() const;
            void PackData( const AdvancedControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( AdvancedControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Electric Machine Interface
            uint32_t ElectricMachineInterfaceDataBitCount() const;
            void PackData( const ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ElectricMachineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// External Hybrid Control Interface
            uint32_t ExternalHybridControlInterfaceDataBitCount() const;
            void PackData( const ExternalHybridControlInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( ExternalHybridControlInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
            struct OverrideInterfaceData
            {
                bool IsValid();
            };
            bool OverrideInterfaceIsFitted;
            OverrideInterfaceData OverrideInterface;
            struct GearboxInterfaceData
            {
                HamJet::Types::HJTypes::TimeInterval SimulatedFeedbackEngageTime;
                HamJet::Types::HJTypes::TimeInterval SimulatedFeedbackDisengageTime;
                HamJet::Types::HJTypes::OutputFunction DriveSolenoidOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState DriveSolenoidActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh DriveSolenoidPulseTime;
                HamJet::Types::HJTypes::InputFunction DriveFeedbackInputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState DriveFeedbackActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::OutputFunction NeutralSolenoidOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState NeutralSolenoidActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh NeutralSolenoidPulseTime;
                HamJet::Types::HJTypes::InputFunction NeutralFeedbackInputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState NeutralFeedbackActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::OutputFunction BackflushSolenoidOutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                HamJet::Types::HJTypes::SwitchState BackflushSolenoidActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::TimeIntervalVeryHigh BackflushSolenoidPulseTime;
                HamJet::Types::HJTypes::InputFunction BackflushFeedbackInputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState BackflushFeedbackActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::InputFunction ShiftInhibit1InputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState ShiftInhibit1ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                HamJet::Types::HJTypes::InputFunction ShiftInhibit2InputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                HamJet::Types::HJTypes::SwitchState ShiftInhibit2ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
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
            struct LocalData
            {
                HamJet::Types::HJTypes::HydraulicPowerDetectionMethod HydraulicPowerDetectionMethod = HamJet::Types::Default<HamJet::Types::HJTypes::HydraulicPowerDetectionMethod>();
                bool RolloverStateInputIsFitted;
                bool EngineDisengageInputIsFitted;
                bool ThrustVectorControlMethodIsEnabled;
                HamJet::Types::HJTypes::JetRole JetRole = HamJet::Types::Default<HamJet::Types::HJTypes::JetRole>();
                HamJet::Types::HJTypes::VesselPropulsionType PropulsionType = HamJet::Types::Default<HamJet::Types::HJTypes::VesselPropulsionType>();
                bool AllowHybridModeTransitionsAtSpeed;
                bool AllowShaftEngagementControlInGeneration;
                bool AllowTransitionsBetweenGenerationAndElectric;
                bool GenerationPowerControlIsFitted;
                bool EngineIsFitted;
                bool GearboxIsFitted;
                bool ShaftEngagementControlIsFitted;
                bool GearboxBackflushIsFitted;
                HamJet::Types::HJTypes::ElectricMachineCoupling ElectricMachineCoupling = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricMachineCoupling>();
                HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration = HamJet::Types::Default<HamJet::Types::HJTypes::ShaftBrakeConfiguration>();
                bool IsValid();
            };
            LocalData Local;
            /// Packing/Unpacking functions for Data in Configuration Section:
            /// Override Interface
            uint32_t OverrideInterfaceDataBitCount() const;
            void PackData( const OverrideInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( OverrideInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Gearbox Interface
            uint32_t GearboxInterfaceDataBitCount() const;
            void PackData( const GearboxInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( GearboxInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Engine Interface
            uint32_t EngineInterfaceDataBitCount() const;
            void PackData( const EngineInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( EngineInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Packing/Unpacking functions for Data in Parameters Section:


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
                    HamJet::Types::HJTypes::OutputFunction AuxiliaryRelay1OutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                    HamJet::Types::HJTypes::SwitchState AuxiliaryRelay1ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                    HamJet::Types::HJTypes::TimeIntervalVeryHigh AuxiliaryRelay1PulseTime;
                    HamJet::Types::HJTypes::OutputFunction AuxiliaryRelay2OutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                    HamJet::Types::HJTypes::SwitchState AuxiliaryRelay2ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                    HamJet::Types::HJTypes::TimeIntervalVeryHigh AuxiliaryRelay2PulseTime;
                    HamJet::Types::HJTypes::OutputFunction IdleSwitch1OutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                    HamJet::Types::HJTypes::SwitchState IdleSwitch1ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                    HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch1PulseTime;
                    HamJet::Types::HJTypes::OutputFunction IdleSwitch2OutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                    HamJet::Types::HJTypes::SwitchState IdleSwitch2ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                    HamJet::Types::HJTypes::TimeIntervalVeryHigh IdleSwitch2PulseTime;
                    bool IsValid();
                };
                RelayData Relay;
                struct ShaftBrakeData
                {
                    HamJet::Types::HJTypes::RPM ShaftSpeedThreshold;
                    HamJet::Types::HJTypes::TimeInterval EngagementDelay;
                    HamJet::Types::HJTypes::TimeInterval MonitorDelay;
                    HamJet::Types::HJTypes::TimeInterval NeutralDelay;
                    bool IsValid();
                };
                ShaftBrakeData ShaftBrake;
                struct FFSInterfaceData
                {
                    bool EngineIsShared;
                    HamJet::Types::HJTypes::PercentageShortish FixedThrottle;
                    HamJet::Types::HJTypes::PercentageShortish PumpStationThrottleMaximum;
                    HamJet::Types::HJTypes::TimeInterval ThrottleRampTime;
                    bool IsValid();
                };
                bool FFSInterfaceIsFitted;
                FFSInterfaceData FFSInterface;
                struct FFSControlData
                {
                    HamJet::Types::HJTypes::PercentageShortish FiFiControlSetThrottleMaximum;
                    bool IsValid();
                };
                FFSControlData FFSControl;
                struct DirectPropulsionControlData
                {
                    HamJet::Types::HJTypes::ThrustLong MagnitudeLimit;
                    HamJet::Types::HJTypes::Signal MagnitudeThresholdToFeedbackDemandedAzimuth;
                    HamJet::Types::HJTypes::PercentageUnipolar DPIIdleThrottleJack;
                    bool IsValid();
                };
                bool DirectPropulsionControlIsFitted;
                DirectPropulsionControlData DirectPropulsionControl;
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
                /// Shaft Brake
                uint32_t ShaftBrakeDataBitCount() const;
                void PackData( const ShaftBrakeData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( ShaftBrakeData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// FFS Interface
                uint32_t FFSInterfaceDataBitCount() const;
                void PackData( const FFSInterfaceData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( FFSInterfaceData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// FFS Control
                uint32_t FFSControlDataBitCount() const;
                void PackData( const FFSControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( FFSControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                /// Direct Propulsion Control
                uint32_t DirectPropulsionControlDataBitCount() const;
                void PackData( const DirectPropulsionControlData& data, HamJet::Data::Utilities::Packer& packer );
                bool UnpackData( DirectPropulsionControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                    struct GearboxControlData
                    {
                        HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelay;
                        bool IsValid();
                    };
                    GearboxControlData GearboxControl;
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
                    /// Gearbox Control
                    uint32_t GearboxControlDataBitCount() const;
                    void PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                    struct GearboxControlData
                    {
                        HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime;
                        bool IsValid();
                    };
                    GearboxControlData GearboxControl;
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
                        HamJet::Types::HJTypes::RatioHigh AuxiliaryClutchRatio;
                        HamJet::Types::HJTypes::RatioHigh DriveHighRatio;
                        bool IsValid();
                    };
                    RatiosData Ratios;
                    struct AuxiliaryClutchData
                    {
                        HamJet::Types::HJTypes::RPM MinimumPTIEngageRPM;
                        HamJet::Types::HJTypes::RPM MaximumPTIEngageRPM;
                        HamJet::Types::HJTypes::RPM PTIEngageRPMTolerance;
                        HamJet::Types::HJTypes::RPM MinimumPTIDisengageRPM;
                        HamJet::Types::HJTypes::RPM MaximumPTIDisengageRPM;
                        HamJet::Types::HJTypes::RPM PTIDisengageRPMTolerance;
                        HamJet::Types::HJTypes::TimeInterval InhibitDurationAfterMainClutchEngagement;
                        bool IsValid();
                    };
                    AuxiliaryClutchData AuxiliaryClutch;
                    /// Packing/Unpacking functions for Data in Gearbox Interface Section:
                    /// Gearbox Control
                    uint32_t GearboxControlDataBitCount() const;
                    void PackData( const GearboxControlData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( GearboxControlData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                    /// Auxiliary Clutch
                    uint32_t AuxiliaryClutchDataBitCount() const;
                    void PackData( const AuxiliaryClutchData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( AuxiliaryClutchData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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
                        HamJet::Types::HJTypes::TriggeringType RolloverStateInputSignalType = HamJet::Types::Default<HamJet::Types::HJTypes::TriggeringType>();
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


                /// IO Expander Section
                struct IOExpanderSection
                {
                    /// Data for IO Expander Section
                    struct DigitalIOData
                    {
                        uint8_t ID;
                        HamJet::Types::HJTypes::OutputFunction OutputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                        HamJet::Types::HJTypes::InputFunction InputFunction = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
                        HamJet::Types::HJTypes::SwitchState ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                        HamJet::Types::HJTypes::TimeIntervalVeryHigh PulseTime;
                        bool IsValid();
                    };
                    static const uint32_t MaximumDigitalIOCount = 10;
                    static const uint32_t DigitalIOCountWidth = 4;
                    uint8_t DigitalIOCount;
                    DigitalIOData DigitalIO[MaximumDigitalIOCount];
                    struct RelayOutputData
                    {
                        HamJet::Types::HJTypes::OutputFunction Function = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
                        HamJet::Types::HJTypes::SwitchState ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
                        HamJet::Types::HJTypes::TimeIntervalVeryHigh PulseTime;
                        uint8_t ID;
                        bool IsValid();
                    };
                    static const uint32_t MaximumRelayOutputCount = 2;
                    static const uint32_t RelayOutputCountWidth = 4;
                    uint8_t RelayOutputCount;
                    RelayOutputData RelayOutput[MaximumRelayOutputCount];
                    struct AnalogInputData
                    {
                        HamJet::Types::HJTypes::AnalogInputFunction Function = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogInputFunction>();
                        uint8_t ID;
                        bool IsValid();
                    };
                    static const uint32_t MaximumAnalogInputCount = 4;
                    static const uint32_t AnalogInputCountWidth = 4;
                    uint8_t AnalogInputCount;
                    AnalogInputData AnalogInput[MaximumAnalogInputCount];
                    struct AnalogOutputData
                    {
                        HamJet::Types::HJTypes::AnalogOutputFunction Function = HamJet::Types::Default<HamJet::Types::HJTypes::AnalogOutputFunction>();
                        uint8_t ID;
                        bool IsValid();
                    };
                    static const uint32_t MaximumAnalogOutputCount = 2;
                    static const uint32_t AnalogOutputCountWidth = 4;
                    uint8_t AnalogOutputCount;
                    AnalogOutputData AnalogOutput[MaximumAnalogOutputCount];
                    /// Packing/Unpacking functions for Data in IO Expander Section:
                    /// Digital IO
                    uint32_t DigitalIODataBitCount() const;
                    void PackData( const DigitalIOData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( DigitalIOData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Relay Output
                    uint32_t RelayOutputDataBitCount() const;
                    void PackData( const RelayOutputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( RelayOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Analog Input
                    uint32_t AnalogInputDataBitCount() const;
                    void PackData( const AnalogInputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( AnalogInputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Analog Output
                    uint32_t AnalogOutputDataBitCount() const;
                    void PackData( const AnalogOutputData& data, HamJet::Data::Utilities::Packer& packer );
                    bool UnpackData( AnalogOutputData& data, HamJet::Data::Utilities::Unpacker& unpacker );
                    /// Packing/Unpacking functions for IO Expander Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                bool IOExpanderIsFitted;
                IOExpanderSection IOExpander;
                /// End of IO Expander Section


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
                    /// Packing/Unpacking functions for Jet Characteristics Section:
                    uint32_t SectionBitCount() const;
                    void PackSection( HamJet::Data::Utilities::Packer& packer );
                    bool UnpackSection( HamJet::Data::Utilities::Unpacker& unpacker );
                    bool IsValid();
                };
                JetCharacteristicsSection JetCharacteristics;
                /// End of Jet Characteristics Section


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


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t PCUPropulsionLineNodeRecordSize  = sizeof( PCUPropulsionLineNodeRecord );
}
// namespace AVX3


