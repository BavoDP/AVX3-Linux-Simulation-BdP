/// Monitors the Oil Level, Pressure and Temperature on the Jet,
/// both for the Jet Hydraulic Power Unit and Thrust bearing.
/// Reports to the system using AVX3Protocol::JetOilStatus message
///
/// See "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation\2019-05 Jet Sensors\Jet Hydraulic & Bearing Sensors.xlsx"
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"

#include "RateLimitedSender.h"
#include "AbsoluteSensor.h"
#include "AbsoluteSensorBuilder.h"
#include "FaultDebouncer.h"
#include "DiscreteDebouncer.h"
#include "HamRTime/Utilities/MovingAverageFilter.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "HamRTime/Collections/Array.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class JetOilMonitor
    {
    public:
        static constexpr uint32_t JetOilStatusCount = 6;
        using JetOilSensorBuilders = HamJet::RTE::Collections::FixedSizeArray< AbsoluteSensorBuilder*, JetOilStatusCount>;

        static void Init( ErrorNo& populationStatus, ErrorNo& calibrationStatus, JetOilSensorBuilders&& jetOilSensorBuilders );

        /// Update the status message every 50ms and send
        /// every 1s
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Tick();
        static const uint32_t TickPeriod = 50;

        /// Return true if power to jet sensors is enabled.
        ///
        static bool PowerIsEnabled();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Check the status of the hydraulic oil temperature.
        /// NOTE:- This returns 'false' if the temperature sensor is bung. Use HydraulicOilTemperatureSensorIsOK()
        /// to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK and temperature is below the threshold, false otherwise.
        ///
        static bool HydraulicOilTemperatureIsOK() { return _jetOilStatus.HydraulicOilTemperatureOK; }

        /// Check the status of the hydraulic oil temperature sensor.
        ///
        /// Returns true if the sensor has NO error and is correctly configured (or Not-Fitted), false otherwise
        ///
        static bool HydraulicOilTemperatureSensorIsOK()
        {
            return ( ( _hydraulicOilTemperatureConfig.SignalType == HamJet::Types::HJTypes::SignalType::NotFitted ) ||
                     ( ( _hydraulicOilTemperatureConfig.SignalType != HamJet::Types::HJTypes::SignalType::Invalid ) &&
                         !_hydraulicOilTemperatureFaultDebouncer.SensorFaultIsPresent() ) );
        }

        /// Check the status of the hydraulic oil level.
        /// NOTE:- This returns 'false' if the level sensor is bung. Use HydraulicOilLevelSensorIsOK()
        /// to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK and level is above the threshold, false otherwise.
        ///
        static bool HydraulicOilLevelIsOK() { return _jetOilStatus.HydraulicOilLevelOK; }

        /// Check the status of the hydraulic oil level sensor.
        ///
        /// Returns true if the sensor has NO error and is correctly configured (or Not-Fitted), false otherwise
        ///
        static bool HydraulicOilLevelSensorIsOK()
        {
            return ( HamJet::Types::IsValid( _jetOilStatus.HydraulicOilLevel ) ||
                    ( _jetOilStatus.HydraulicOilLevel == HamJet::Types::HJTypes::PercentageShort::NotFitted ) );
        }

        /// Check the status of the hydraulic oil pressure.
        /// NOTE:- This returns 'false' if the pressure sensor is bung or badly configured.
        /// Use HydraulicOilPressureSensorIsOK() to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK and the pressure is within the thresholds, false otherwise.
        ///
        static bool HydraulicOilPressureIsOK() { return _jetOilStatus.HydraulicOilPressureOK; }

        /// Check the whether the hydraulic oil pressure is too high
        /// NOTE:- This returns 'false' if the pressure sensor is bung or badly configured.
        /// Use HydraulicOilPressureSensorIsOK() to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK but the pressure is too high, false otherwise.
        ///
        static bool HydraulicOilPressureIsTooHigh() { return _hydraulicOilPressureFaultDebouncer.HighFaultIsPresent(); }

        /// Check the whether the hydraulic oil pressure is too low
        /// NOTE:- This returns 'false' if the pressure sensor is bung or badly configured.
        /// Use HydraulicOilPressureSensorIsOK() to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK but the pressure is too low, false otherwise.
        ///
        static bool HydraulicOilPressureIsTooLow() { return _hydraulicOilPressureFaultDebouncer.LowFaultIsPresent(); }

        /// Check the status of the hydraulic oil pressure sensor.
        ///
        /// Returns true if the sensor has NO error and is correctly configured (or Not-Fitted), false otherwise
        ///
        static bool HydraulicOilPressureSensorIsOK()
        {
            return ( ( _hydraulicOilPressureConfig.SignalType == HamJet::Types::HJTypes::SignalType::NotFitted ) ||
                     ( ( _hydraulicOilPressureConfig.SignalType != HamJet::Types::HJTypes::SignalType::Invalid ) &&
                         !_hydraulicOilPressureFaultDebouncer.SensorFaultIsPresent() ) );
        }

        /// Check the status of the bearing oil temperature.
        /// NOTE:- This returns 'false' if the temperature sensor is bung or badly configured.
        /// Use BearingOilTemperatureSensorIsOK() to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK and temperature is below the threshold, false otherwise.
        ///
        static bool BearingOilTemperatureIsOK() { return _jetOilStatus.BearingOilTemperatureOK; }

        /// Check the status of the bearing oil temperature sensor.
        ///
        /// Returns true if the sensor has NO error and is correctly configured (or Not-Fitted), false otherwise
        ///
        static bool BearingOilTemperatureSensorIsOK()
        {
            if ( _bearingOilTemperatureConfig.SignalType == HamJet::Types::HJTypes::SignalType::Invalid )
            {
                return false;
            }
            else if ( _bearingOilTemperatureConfig.SignalType == HamJet::Types::HJTypes::SignalType::NotFitted )
            {
                return true;
            }
            else if ( ( _bearingOilTemperatureConfig.SignalType == HamJet::Types::HJTypes::SignalType::SwitchNormallyClosed ) ||
                      ( _bearingOilTemperatureConfig.SignalType == HamJet::Types::HJTypes::SignalType::SwitchNormallyOpen ) )
            {
                return HamJet::Types::IsValid( _jetOilStatus.BearingOilTemperature );
            }
            else
            {
                return !_bearingOilTemperatureFaultDebouncer.SensorFaultIsPresent();
            }
        }

        /// Check the status of the bearing oil level.
        /// NOTE:- This returns 'false' if the level sensor is bung or badly configured.
        /// Use BearingOilLevelSensorIsOK() to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK and the level is above the threshold, false otherwise.
        ///
        static bool BearingOilLevelIsOK() { return _jetOilStatus.BearingOilLevelOK; }

        /// Check the status of the bearing oil level sensor.
        ///
        /// Returns true if the sensor has NO error and is correctly configured (or Not-Fitted), false otherwise
        ///
        static bool BearingOilLevelSensorIsOK()
        {
            return ( HamJet::Types::IsValid( _jetOilStatus.BearingOilLevel ) ||
                    ( _jetOilStatus.BearingOilLevel == HamJet::Types::HJTypes::PercentageShort::NotFitted ) );
        }

        /// Check the status of the bearing oil pressure.
        /// NOTE:- This returns 'false' if the pressure sensor is bung or misconfigured.
        /// Use BearingOilPressureSensorIsOK() to detect a broken sensor.
        ///
        /// Returns true if the sensor is OK and the pressure is within the thresholds, false otherwise.
        ///
        static bool BearingOilPressureIsOK() { return _jetOilStatus.BearingOilPressureOK; }

        /// Check the status of the bearing oil pressure sensor.
        ///
        /// Returns true if the sensor has NO error and is correctly configured (or Not-Fitted), false otherwise
        ///
        static bool BearingOilPressureSensorIsOK()
        {
            return ( HamJet::Types::IsValid( _jetOilStatus.BearingOilPressure ) ||
                    ( _jetOilStatus.BearingOilPressure == HamJet::Types::HJTypes::PressureShort::NotFitted ) );
        }

        template< typename JetOilStatusParametersT>
        static bool HardwareDependentParametersAreSupported( JetOilStatusParametersT& jetOilStatusParameters );

        /// Are the currently loaded parameters & configuration supported
        ///
        template< typename JetOilStatusParametersT>
        static bool ParametersAreSupported( JetOilStatusParametersT& jetOilStatusParameters )
        {
            // This method will be called by the Node class when a new node record is loaded.
            // We return whether or not the parameters are supported by this class, but we also want
            // to keep track of that because HandleNewParametersLoaded will be called whether or not
            // the node record is valid.

             // Check overlaps
            _nodeRecordParametersSupported = AllSensorsAreOnDifferentInputs( jetOilStatusParameters );

            if ( _nodeRecordParametersSupported && jetOilStatusParameters.HydraulicOilTemperatureIsFitted )
            {
                switch ( jetOilStatusParameters.HydraulicOilTemperature.SignalType )
                {
                case HamJet::Types::HJTypes::SignalType::Voltage:
                    _nodeRecordParametersSupported &= HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilTemperature.HighLimit ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.HydraulicOilTemperature.SensorMinimum ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.HydraulicOilTemperature.SensorMaximum ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilTemperature.Gain ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilTemperature.Offset );
                    break;
                case HamJet::Types::HJTypes::SignalType::ResistanceVeryLow:
                    _nodeRecordParametersSupported &= HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilTemperature.HighLimit ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.HydraulicOilTemperature.SensorMinimum ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.HydraulicOilTemperature.SensorMaximum ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilTemperature.Gain ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilTemperature.Offset );
                    break;
                case HamJet::Types::HJTypes::SignalType::NotFitted:
                    // Sensor not fitted - perfectly valid. No need to check the Gain / Offset / Limits
                    break;
                default:
                    // Invalid configuration!
                    _nodeRecordParametersSupported = false;
                    break;
                }
            }

            if ( _nodeRecordParametersSupported && jetOilStatusParameters.HydraulicOilPressureIsFitted )
            {
                switch ( jetOilStatusParameters.HydraulicOilPressure.SignalType )
                {
                case HamJet::Types::HJTypes::SignalType::Current:
                    _nodeRecordParametersSupported &= HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilPressure.LowLimit ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilPressure.HighLimit ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.HydraulicOilPressure.SensorMinimum ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.HydraulicOilPressure.SensorMaximum ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilPressure.Gain ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.HydraulicOilPressure.Offset );
                    break;
                case HamJet::Types::HJTypes::SignalType::NotFitted:
                    // Sensor not fitted - perfectly valid. No need to check the Gain / Offset / Limits
                    break;
                default:
                    _nodeRecordParametersSupported = false;
                    break;
                }
            }

            if ( _nodeRecordParametersSupported && jetOilStatusParameters.BearingOilTemperatureIsFitted )
            {
                switch ( jetOilStatusParameters.BearingOilTemperature.SignalType )
                {
                case HamJet::Types::HJTypes::SignalType::Voltage:
                    _nodeRecordParametersSupported &= HamJet::Types::IsInRange( jetOilStatusParameters.BearingOilTemperature.HighLimit ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.BearingOilTemperature.SensorMinimum ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.BearingOilTemperature.SensorMaximum ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.BearingOilTemperature.Gain ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.BearingOilTemperature.Offset );
                    break;
                case HamJet::Types::HJTypes::SignalType::ResistanceVeryLow:
                    _nodeRecordParametersSupported &= HamJet::Types::IsInRange( jetOilStatusParameters.BearingOilTemperature.HighLimit ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.BearingOilTemperature.SensorMinimum ) &&
                                                      HamJet::Types::IsValid( jetOilStatusParameters.BearingOilTemperature.SensorMaximum ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.BearingOilTemperature.Gain ) &&
                                                      HamJet::Types::IsInRange( jetOilStatusParameters.BearingOilTemperature.Offset );
                    break;
                case HamJet::Types::HJTypes::SignalType::SwitchNormallyClosed:
                case HamJet::Types::HJTypes::SignalType::SwitchNormallyOpen:
                case HamJet::Types::HJTypes::SignalType::NotFitted:
                    // Valid
                    break;
                default:
                    _nodeRecordParametersSupported = false;
                    break;
                }
            }

            _nodeRecordParametersSupported &= HardwareDependentParametersAreSupported( jetOilStatusParameters );

            return _nodeRecordParametersSupported;
        }

        /// Diagnostics
        ///
        static HamJet::RTE::Diagnostics::LevelDiagnostic& HydraulicOilLevelDiagnostic() { return _hydraulicOilLevelDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& HydraulicOilPressureDiagnostic() { return _hydraulicOilPressureDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& HydraulicOilTemperatureDiagnostic() { return _hydraulicOilTemperatureDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& BearingOilLevelDiagnostic() { return _bearingOilLevelDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& BearingOilPressureDiagnostic() { return _bearingOilPressureDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& BearingOilTemperatureDiagnostic() { return _bearingOilTemperatureDiagnostic; }

    private:

        enum class JetOilFunctionID : uint32_t
        {
            JHPUOilLevel,
            JHPUOilPressure,
            JHPUOilTemperature,
            BearingOilLevel,
            BearingOilPressure,
            BearingOilTemperature,
            Count
        };

        template< typename ValueT >
        struct SensorConfig
        {
            HamJet::Types::HJTypes::SignalType SignalType;
            HamJet::Types::AVX3Types::JetSensorInput Input;
            HamJet::Types::HJTypes::GainSuperHighLong Gain;
            ValueT Offset;
        };

        using SensorConfigTemperature = SensorConfig<HamJet::Types::HJTypes::TemperatureBipolar>;
        using SensorConfigLevel = SensorConfig<HamJet::Types::HJTypes::PercentageBipolar>;
        using SensorConfigPressure = SensorConfig<HamJet::Types::HJTypes::PressureBipolar>;

        /// Debounce parameters
        /// PENDING - Should these be parameters? They are specified per-jet on the
        /// drawings, but all the ones I looked at were the same
        ///
        // 5 seconds - same as bA2, and as specified in "CT5211400_a JET SPECIFIC AVX3 CONTROLS HM521"
        static const uint_fast16_t _LevelFaultSetDebounce = 5000 / TickPeriod;
        // 10 seconds - same as bA2
        static const uint_fast16_t _LevelFaultClearDebounce = 10000 / TickPeriod;
        // 5 seconds - as specified in "CT5211400_a JET SPECIFIC AVX3 CONTROLS HM521"
        static const uint_fast16_t _FaultyDiscreteSensorDebounce = 5000 / TickPeriod;
        // 5 seconds - as specified in "CT5211400_a JET SPECIFIC AVX3 CONTROLS HM521"
        static const uint_fast16_t _TemperatureFaultDebounce = 5000 / TickPeriod;
        // 5 seconds - as specified in "CT5211400_a JET SPECIFIC AVX3 CONTROLS HM521"
        static const uint_fast16_t _PressureFaultSetDebounce = 5000 / TickPeriod;
        // 1 second. This MUST be shorter than the time to detect hydraulic pressure present
        // otherwise a fault will be reported after engaging gear because the pressure won't have
        // finished debouncing.
        static const uint_fast16_t _PressureFaultClearDebounce = 1000 / TickPeriod;

        /// Private constructor as this is a static class
        JetOilMonitor() = default;
        ~JetOilMonitor() = default;

        /// Initialise sensor channels
        /// To be implemented in individual hardware target.
        ///
        static void InitSensorChannels();

        static IAbsoluteSensor* GetSensor( JetOilFunctionID status );

        // Attempt to Build hydraulic oil sensors (returns 'false' on failure - maybe Sensor Config is somehow invalid)
        static bool BuildHydraulicOilTemperatureSensor( const SensorConfigTemperature& sensorConfig );
        static bool BuildHydraulicOilLevelSensor( const SensorConfigLevel& sensorConfig );
        static bool BuildHydraulicOilPressureSensor( const SensorConfigPressure& sensorConfig );

        // Attempt to Build bearing oil sensors (returns 'false' on failure - maybe Sensor Config is somehow invalid)
        static bool BuildBearingOilTemperatureSensor( const SensorConfigTemperature& sensorConfig );
        static bool BuildBearingOilLevelSensor( const SensorConfigLevel& sensorConfige );
        static bool BuildBearingOilPressureSensor( const SensorConfigPressure& sensorConfig );

        /// Handle invalid configurations
        static void InvalidHydraulicOilTemperatureConfig();
        static void InvalidHydraulicOilLevelConfig();
        static void InvalidHydraulicOilPressureConfig();

        static void InvalidBearingOilTemperatureConfig();
        static void InvalidBearingOilLevelConfig();
        static void InvalidBearingOilPressureConfig();

        /// Check all sensors are on different inputs
        template< typename JetOilStatusParametersT>
        static bool AllSensorsAreOnDifferentInputs( JetOilStatusParametersT& jetOilStatusParameters )
        {
            bool overlaps = false;
            constexpr uint32_t SensorCount = (uint32_t)JetOilFunctionID::Count;
            const HamJet::Types::AVX3Types::JetSensorInput allInputs[SensorCount] =
            {
                jetOilStatusParameters.HydraulicOilLevelIsFitted ? jetOilStatusParameters.HydraulicOilLevel.Input : HamJet::Types::AVX3Types::JetSensorInput::NotFitted,
                jetOilStatusParameters.HydraulicOilPressureIsFitted ? jetOilStatusParameters.HydraulicOilPressure.Input : HamJet::Types::AVX3Types::JetSensorInput::NotFitted,
                jetOilStatusParameters.HydraulicOilTemperatureIsFitted ? jetOilStatusParameters.HydraulicOilTemperature.Input : HamJet::Types::AVX3Types::JetSensorInput::NotFitted,
                jetOilStatusParameters.BearingOilLevelIsFitted ? jetOilStatusParameters.BearingOilLevel.Input : HamJet::Types::AVX3Types::JetSensorInput::NotFitted,
                jetOilStatusParameters.BearingOilPressureIsFitted ? jetOilStatusParameters.BearingOilPressure.Input : HamJet::Types::AVX3Types::JetSensorInput::NotFitted,
                jetOilStatusParameters.BearingOilTemperatureIsFitted ? jetOilStatusParameters.BearingOilTemperature.Input : HamJet::Types::AVX3Types::JetSensorInput::NotFitted,
            };

            // Check all pairs
            for ( uint32_t i = 0; i < SensorCount - 1 && !overlaps; i++ )
            {
                for ( uint32_t j = i + 1; j < SensorCount && !overlaps; j++ )
                {
                    if ( ( allInputs[i] != HamJet::Types::AVX3Types::JetSensorInput::NotFitted ) &&
                         ( allInputs[i] != HamJet::Types::AVX3Types::JetSensorInput::Invalid ) )
                    {
                        overlaps |= ( allInputs[i] == allInputs[j] );
                    }
                }

            }
            return !overlaps;
        }

        /// Update the status message
        ///
        static void UpdateJetStatus();

        /// Send the status message
        ///
        static void SendJetStatus();

        /// Update the individual measurements
        ///
        static void UpdateHydraulicOilTemperature();
        static void UpdateHydraulicOilLevel();
        static void UpdateHydraulicOilPressure();

        static void UpdateBearingOilTemperature();
        static void UpdateBearingOilLevel();
        static void UpdateBearingOilPressure();

        static bool _initialised;
        static bool _nodeRecordParametersSupported;
        static ErrorNo* _ppopulationStatus;
        static ErrorNo* _pcalibrationStatus;

        /// Input sensors - these correspond to the input channels defined by hardware,
        /// and the variable names match the schematic names.
        /// Configuration parameters for the sensors all come from the hardware table
        ///
        static JetOilSensorBuilders _jetOilSensorBuilders;

        /// Input filtering for the analogue voltage-based JHPU_TEMP input.
        /// This is applied to protect against sensitivitiy to EMC
        /// - see http://hamctl/trac/ticket/4997
        /// 10 second averaging period with 20 samples per second (every 50ms) = 10 * 20 averaging period
        /// Decision from Systems team is that this does NOT need to be tuneable
        /// http://hamctl/trac/ticket/4997#comment:11
        ///
        static const uint16_t _JHPUTempVoltageFilterSampleCount = 10 * 1000 / JetOilMonitor::TickPeriod;
        static HamJet::RTE::Utilities::MovingAverageFilter _jhpuTempVoltageFilter;
        ///
        /// PENDING: Guidance from Gordon is that there is no need to apply filtering
        /// to the current and resistance based sensors are not as susceptible to EMC.
        /// For the discrete sensors, debouncing should be sufficient to deal with any EMC issues.

        /// Configuration for the different sensors
        ///
        static SensorConfig<HamJet::Types::HJTypes::TemperatureBipolar> _hydraulicOilTemperatureConfig;
        static SensorConfig<HamJet::Types::HJTypes::PercentageBipolar> _hydraulicOilLevelConfig;
        static SensorConfig<HamJet::Types::HJTypes::PressureBipolar> _hydraulicOilPressureConfig;
        static SensorConfig<HamJet::Types::HJTypes::TemperatureBipolar> _bearingOilTemperatureConfig;
        static SensorConfig<HamJet::Types::HJTypes::PercentageBipolar> _bearingOilLevelConfig;
        static SensorConfig<HamJet::Types::HJTypes::PressureBipolar> _bearingOilPressureConfig;

        /// Debouncers
        ///
        static FaultDebouncer<HamJet::Types::HJTypes::TemperatureBipolarShortish> _hydraulicOilTemperatureFaultDebouncer;
        static FaultDebouncer<HamJet::Types::HJTypes::PressureShort> _hydraulicOilPressureFaultDebouncer;
        static DiscreteDebouncer _hydraulicOilLevelDiscreteDebouncer;
        static DiscreteDebouncer _bearingOilTemperatureDiscreteDebouncer;
        static FaultDebouncer<HamJet::Types::HJTypes::TemperatureBipolarShortish> _bearingOilTemperatureFaultDebouncer;
        static DiscreteDebouncer _bearingOilPressureDiscreteDebouncer;
        static DiscreteDebouncer _bearingOilLevelDiscreteDebouncer;

        /// Initial grace time
        ///
        static const uint32_t _InitialGraceTime = 100;
        static HamJet::RTE::Timing::ExpiryTimer _initialGraceTimer;

        /// Message & sender
        ///
        static HamJet::Protocols::AVX3Protocol::JetOilStatus _jetOilStatus;
        static RateLimitedSender _jetOilStatusSender;

        /// Diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic _hydraulicOilTemperatureDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _hydraulicOilLevelDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _hydraulicOilPressureDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _bearingOilTemperatureDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _bearingOilLevelDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _bearingOilPressureDiagnostic;

    };

}
// namespace AVX3
