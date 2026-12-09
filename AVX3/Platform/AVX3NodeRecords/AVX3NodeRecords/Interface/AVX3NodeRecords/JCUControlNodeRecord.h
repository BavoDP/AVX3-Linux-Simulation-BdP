/// Node Record for a JCUControl Node
///
/// @file JCUControlNodeRecord.h
/// @generated
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordGen.py
/// XML Model:
///     BuildTools/CodeGen/NodeRecordGen/Source/NodeRecordModel.py
/// Generator Command Line:
///     -t Templates/NodeRecord.h.tmpl -d ../../../Platform/AVX3Types/Definitions/Types.xml,../../../Platform/HJTypes/Definitions/Types.xml,../../../Platform/NMEA0183Types/Definitions/Types.xml,../../../Platform/XCTypes/Definitions/Types.xml,../../../Platform/CorvusESSTypes/Definitions/Types.xml,../../../Platform/DanfossECSTypes/Definitions/Types.xml -o Interface/AVX3NodeRecords/JCUControlNodeRecord.h Definitions/JCUControlNodeRecord.xml
///
/// @file JCUControlNodeRecord.h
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
    class JCUControlNodeRecord : public HamJet::Data::Utilities::IPackable
    {
public:
        static const uint8_t Version = 14;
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
            /// Propulsion Line
            uint32_t PropulsionLineDataBitCount() const;
            void PackData( const PropulsionLineData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( PropulsionLineData& data, HamJet::Data::Utilities::Unpacker& unpacker );
            /// Remote Controller
            uint32_t RemoteControllerDataBitCount() const;
            void PackData( const RemoteControllerData& data, HamJet::Data::Utilities::Packer& packer );
            bool UnpackData( RemoteControllerData& data, HamJet::Data::Utilities::Unpacker& unpacker );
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


            /// Packing/Unpacking functions for Data in Parameters Section:


            /// Propulsion Line Section
            struct PropulsionLineSection
            {
                /// Data for Propulsion Line Section


                /// Packing/Unpacking functions for Data in Propulsion Line Section:


                /// Jet Axis Controller Section
                struct JetAxisControllerSection
                {
                    /// Data for Jet Axis Controller Section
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
                    bool SteeringPositionIsFitted;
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
                    bool ReversePositionIsFitted;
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
                    bool SteeringCurrentIsFitted;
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
                    bool ReverseCurrentIsFitted;
                    ReverseCurrentData ReverseCurrent;
                    /// Packing/Unpacking functions for Data in Jet Axis Controller Section:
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


                /// Jet Oil Status Section
                struct JetOilStatusSection
                {
                    /// Data for Jet Oil Status Section
                    struct HydraulicOilLevelData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
                        bool IsValid();
                    };
                    bool HydraulicOilLevelIsFitted;
                    HydraulicOilLevelData HydraulicOilLevel;
                    struct HydraulicOilTemperatureData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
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
                        bool IsValid();
                    };
                    bool BearingOilLevelIsFitted;
                    BearingOilLevelData BearingOilLevel;
                    struct BearingOilTemperatureData
                    {
                        HamJet::Types::HJTypes::SignalType SignalType = HamJet::Types::Default<HamJet::Types::HJTypes::SignalType>();
                        HamJet::Types::AVX3Types::JetSensorInput Input = HamJet::Types::Default<HamJet::Types::AVX3Types::JetSensorInput>();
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


                /// Jet Characteristics Section
                struct JetCharacteristicsSection
                {
                    /// Data for Jet Characteristics Section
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


        /// Configuration Section
        struct ConfigurationSection
        {
            /// Data for Configuration Section
            struct LocalData
            {
                bool BearingOilPumpOutputIsFitted;
                bool AuxiliaryHydraulicPumpInputIsFitted;
                bool AuxiliaryHydraulicPumpOutputIsFitted;
                bool ForcedWaterLubricationPumpInputIsFitted;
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


private:
        static constexpr uint32_t _OptionMetadataBitCount = 1;
    };
    // PENDING: Remove once no longer useful
    static constexpr uint32_t JCUControlNodeRecordSize  = sizeof( JCUControlNodeRecord );
}
// namespace AVX3


