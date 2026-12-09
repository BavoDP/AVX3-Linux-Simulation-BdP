/// Monitors the Oil Level, Pressure and Temperature on the Jet,
/// both for the Jet Hydraulic Power Unit and Thrust bearing.
/// Reports to the system using AVX3Protocol::JetOilStatus message
///
/// See "\\hamctl\Information Libraries\Activities Library\Asset Activities
///         \Control Systems\AVX3\Development\Implementation\2019-05 Jet Sensors\Jet Hydraulic & Bearing Sensors.xlsx"
///

// Includes
#include "JetOilMonitor.h"

#include "JetControlParameters.h"
#include "OperatingConditionManager.h"

#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJTypes/Types.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using HamJet::RTE::Utilities::MovingAverageFilter;


// Defines & Macros

// Local data
namespace AVX3
{
    bool JetOilMonitor::_initialised( false );
    bool JetOilMonitor::_nodeRecordParametersSupported( false );
    ErrorNo* JetOilMonitor::_ppopulationStatus( nullptr );
    ErrorNo* JetOilMonitor::_pcalibrationStatus( nullptr );

    JetOilMonitor::JetOilSensorBuilders JetOilMonitor::_jetOilSensorBuilders( nullptr, nullptr, nullptr, nullptr, nullptr, nullptr );

    MovingAverageFilter JetOilMonitor::_jhpuTempVoltageFilter( _JHPUTempVoltageFilterSampleCount  );

    JetOilMonitor::SensorConfigTemperature JetOilMonitor::_hydraulicOilTemperatureConfig;
    FaultDebouncer<TemperatureBipolarShortish> JetOilMonitor::_hydraulicOilTemperatureFaultDebouncer;

    JetOilMonitor::SensorConfigLevel JetOilMonitor::_hydraulicOilLevelConfig;
    DiscreteDebouncer JetOilMonitor::_hydraulicOilLevelDiscreteDebouncer;

    JetOilMonitor::SensorConfigPressure JetOilMonitor::_hydraulicOilPressureConfig;
    FaultDebouncer<PressureShort> JetOilMonitor::_hydraulicOilPressureFaultDebouncer;

    JetOilMonitor::SensorConfigTemperature JetOilMonitor::_bearingOilTemperatureConfig;
    FaultDebouncer<TemperatureBipolarShortish> JetOilMonitor::_bearingOilTemperatureFaultDebouncer;
    DiscreteDebouncer JetOilMonitor::_bearingOilTemperatureDiscreteDebouncer;

    JetOilMonitor::SensorConfigLevel JetOilMonitor::_bearingOilLevelConfig;
    DiscreteDebouncer JetOilMonitor::_bearingOilLevelDiscreteDebouncer;

    JetOilMonitor::SensorConfigPressure JetOilMonitor::_bearingOilPressureConfig;
    DiscreteDebouncer JetOilMonitor::_bearingOilPressureDiscreteDebouncer;

    HamJet::Protocols::AVX3Protocol::JetOilStatus JetOilMonitor::_jetOilStatus;
    RateLimitedSender JetOilMonitor::_jetOilStatusSender;

    LevelDiagnostic JetOilMonitor::_hydraulicOilLevelDiagnostic;
    LevelDiagnostic JetOilMonitor::_hydraulicOilPressureDiagnostic;
    LevelDiagnostic JetOilMonitor::_hydraulicOilTemperatureDiagnostic;
    LevelDiagnostic JetOilMonitor::_bearingOilLevelDiagnostic;
    LevelDiagnostic JetOilMonitor::_bearingOilPressureDiagnostic;
    LevelDiagnostic JetOilMonitor::_bearingOilTemperatureDiagnostic;

    ExpiryTimer JetOilMonitor::_initialGraceTimer;

    // Constant data

    // Local Functions

    // Class Implementation
    void JetOilMonitor::Init( ErrorNo& populationStatus, ErrorNo& calibrationStatus, JetOilSensorBuilders&& jetOilSensorBuilders )
    {
        _ppopulationStatus = &populationStatus;
        _pcalibrationStatus = &calibrationStatus;
        _jetOilSensorBuilders = jetOilSensorBuilders;

        static_assert( JetOilStatusCount == (uint32_t)JetOilFunctionID::Count,
                       " Jet oil status and sensor function counts aren't matched. " );
    }

    void JetOilMonitor::HandleNewParametersLoaded()
    {
        // We assume that the ModelManager will only call this handler when Stopped or Non-Functional.
        _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        if ( !_nodeRecordParametersSupported )
        {
            // Node record parameters not valid for our purposes.
            // Just invalidate everything
            InvalidHydraulicOilTemperatureConfig();
            InvalidHydraulicOilPressureConfig();
            InvalidHydraulicOilLevelConfig();
            InvalidBearingOilTemperatureConfig();
            InvalidBearingOilPressureConfig();
            InvalidBearingOilLevelConfig();
        }
        // If the Population or Calibration Status is 'OK', then ALL of the values have been successfully read
        // from the Table and none are defaulted.
        // If the Population or Calibration Status is 'Truncated', then ALL of the values have either been
        // successfully read from the Table OR have been defaulted to the correct values for
        // this hardware.
        else if ( ( _ppopulationStatus != nullptr && _pcalibrationStatus != nullptr ) &&
                  ( *_ppopulationStatus == ErrorOK || *_ppopulationStatus == ErrorTruncated ) &&
                  ( *_pcalibrationStatus == ErrorOK || *_pcalibrationStatus == ErrorTruncated ) )
        {
            // Initialise sensor channels
            InitSensorChannels();

            // Clear the old data.
            {
                // 'Not-Fitted' is 'OK'
                _jetOilStatus.HydraulicOilLevel = PercentageShort::NotFitted;
                _jetOilStatus.HydraulicOilLevelOK = true;
                _jetOilStatus.HydraulicOilPressure = PressureShort::NotFitted;
                _jetOilStatus.HydraulicOilPressureOK = true;
                _jetOilStatus.HydraulicOilTemperature = TemperatureBipolarShortish::NotFitted;
                _jetOilStatus.HydraulicOilTemperatureOK = true;
                _jetOilStatus.BearingOilLevel = PercentageShort::NotFitted;
                _jetOilStatus.BearingOilLevelOK = true;
                _jetOilStatus.BearingOilPressure = PressureShort::NotFitted;
                _jetOilStatus.BearingOilPressureOK = true;
                _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::NotFitted;
                _jetOilStatus.BearingOilTemperatureOK = true;

                // Do an Update of the diagnostics to set the CurrentValue to the
                // defaults set above (NotFitted), otherwise they are set to 0 which may be a valid value.
                // PENDING - Would be good to be able to set a default for Diagnostics in their constructor
                _hydraulicOilLevelDiagnostic.Update( _jetOilStatus.HydraulicOilLevel, IsInRange );
                _hydraulicOilTemperatureDiagnostic.Update( _jetOilStatus.HydraulicOilTemperature, IsInRange );
                _hydraulicOilPressureDiagnostic.Update( _jetOilStatus.HydraulicOilPressure, IsInRange );
                _bearingOilLevelDiagnostic.Update( _jetOilStatus.BearingOilLevel, IsInRange );
                _bearingOilTemperatureDiagnostic.Update( _jetOilStatus.BearingOilTemperature, IsInRange );
                _bearingOilPressureDiagnostic.Update( _jetOilStatus.BearingOilPressure, IsInRange );

                // Reset the JHPU_TEMP filter as this channels use may have changed
                _jhpuTempVoltageFilter.Reset();

                _initialised = true;
            }

            //
            // Hydraulic Oil Temperature
            //

            _hydraulicOilTemperatureConfig.SignalType = JetControlParameters::HydraulicOilTemperatureSignalType();
            _hydraulicOilTemperatureConfig.Input = JetControlParameters::HydraulicOilTemperatureInput();
            _hydraulicOilTemperatureConfig.Gain = JetControlParameters::HydraulicOilTemperatureGain();
            _hydraulicOilTemperatureConfig.Offset = JetControlParameters::HydraulicOilTemperatureOffset();

            switch ( _hydraulicOilTemperatureConfig.SignalType )
            {
            case SignalType::Voltage:
            case SignalType::ResistanceVeryLow:
            {
                bool debouncerValid = _hydraulicOilTemperatureFaultDebouncer.Init( _TemperatureFaultDebounce, _TemperatureFaultDebounce,
                                                                                   TemperatureBipolarShortish::Minimum,
                                                                                   JetControlParameters::HydraulicOilTemperatureHighLimit(),
                                                                                   JetControlParameters::HydraulicOilTemperatureSensorMinimum(),
                                                                                   JetControlParameters::HydraulicOilTemperatureSensorMaximum() );
                if ( !debouncerValid )
                {
                    InvalidHydraulicOilTemperatureConfig();
                }
                else if ( !BuildHydraulicOilTemperatureSensor( _hydraulicOilTemperatureConfig ) )
                {
                    InvalidHydraulicOilTemperatureConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case SignalType::NotFitted:
                // Sensor not fitted - no configuration needed
                break;
            default:
                // Invalid configuration!
                InvalidHydraulicOilTemperatureConfig();
                break;
            }

            //
            // Hydraulic Oil Level
            //

            _hydraulicOilLevelConfig.SignalType = JetControlParameters::HydraulicOilLevelSignalType();
            _hydraulicOilLevelConfig.Input = JetControlParameters::HydraulicOilLevelInput();
            // PENDING - The New Jets team want to use analogue oil level sensors in the future,
            //           in which case we will need to add parameters for the Hydraulic Oil Level
            //           Gain and Offset. For now we just set them to NotFitted.
            _hydraulicOilLevelConfig.Gain = Gain::NotFitted;
            _hydraulicOilLevelConfig.Offset = PercentageShort::NotFitted;

            switch ( _hydraulicOilLevelConfig.SignalType )
            {
            case SignalType::TTLSwitchNormallyLow:
            case SignalType::SwitchNormallyClosed:
            {
                bool debouncerValid = _hydraulicOilLevelDiscreteDebouncer.Init( _LevelFaultSetDebounce,
                                                                                _LevelFaultClearDebounce,
                                                                                _FaultyDiscreteSensorDebounce );
                if ( !debouncerValid )
                {
                    InvalidHydraulicOilLevelConfig();
                }
                else if ( !BuildHydraulicOilLevelSensor( _hydraulicOilLevelConfig ) )
                {
                    InvalidHydraulicOilLevelConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case SignalType::NotFitted:
                // Sensor not fitted - no configuration needed
                break;
            default:
                // Invalid configuration!
                InvalidHydraulicOilLevelConfig();
                break;
            }

            //
            // Hydraulic Oil Pressure
            //

            _hydraulicOilPressureConfig.SignalType = JetControlParameters::HydraulicOilPressureSignalType();
            _hydraulicOilPressureConfig.Input = JetControlParameters::HydraulicOilPressureInput();
            _hydraulicOilPressureConfig.Gain = JetControlParameters::HydraulicOilPressureGain();
            _hydraulicOilPressureConfig.Offset = JetControlParameters::HydraulicOilPressureOffset();

            switch ( _hydraulicOilPressureConfig.SignalType )
            {
            case SignalType::Current:
            {
                bool debouncerValid = _hydraulicOilPressureFaultDebouncer.Init( _PressureFaultSetDebounce, _PressureFaultClearDebounce,
                                                                                JetControlParameters::HydraulicOilPressureLowLimit(),
                                                                                JetControlParameters::HydraulicOilPressureHighLimit(),
                                                                                JetControlParameters::HydraulicOilPressureSensorMinimum(),
                                                                                JetControlParameters::HydraulicOilPressureSensorMaximum() );
                if ( !debouncerValid )
                {
                    InvalidHydraulicOilPressureConfig();
                }
                else if ( !BuildHydraulicOilPressureSensor( _hydraulicOilPressureConfig ) )
                {
                    InvalidHydraulicOilPressureConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case SignalType::NotFitted:
                // Sensor not fitted - no configuration needed
                break;
            default:
                InvalidHydraulicOilPressureConfig();
                break;
            }

            //
            // Bearing Oil Temperature
            //

            _bearingOilTemperatureConfig.SignalType = JetControlParameters::BearingOilTemperatureSignalType();
            _bearingOilTemperatureConfig.Input = JetControlParameters::BearingOilTemperatureInput();
            _bearingOilTemperatureConfig.Gain = JetControlParameters::BearingOilTemperatureGain();
            _bearingOilTemperatureConfig.Offset = JetControlParameters::BearingOilTemperatureOffset();

            switch ( _bearingOilTemperatureConfig.SignalType )
            {
            case SignalType::Voltage:
            case SignalType::ResistanceVeryLow:
            {
                bool debouncerValid = _bearingOilTemperatureFaultDebouncer.Init( _TemperatureFaultDebounce, _TemperatureFaultDebounce,
                                                                                 TemperatureBipolarShortish::Minimum,
                                                                                 JetControlParameters::BearingOilTemperatureHighLimit(),
                                                                                 JetControlParameters::BearingOilTemperatureSensorMinimum(),
                                                                                 JetControlParameters::BearingOilTemperatureSensorMaximum() );
                if ( !debouncerValid )
                {
                    InvalidBearingOilTemperatureConfig();
                }
                else if ( !BuildBearingOilTemperatureSensor( _bearingOilTemperatureConfig ) )
                {
                    InvalidBearingOilTemperatureConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case SignalType::SwitchNormallyClosed:
            case SignalType::SwitchNormallyOpen:
            {
                bool debouncerValid = _bearingOilTemperatureDiscreteDebouncer.Init( _TemperatureFaultDebounce,
                                                                                    _TemperatureFaultDebounce,
                                                                                    _FaultyDiscreteSensorDebounce );
                if ( !debouncerValid )
                {
                    InvalidBearingOilTemperatureConfig();
                }
                else if ( !BuildBearingOilTemperatureSensor( _bearingOilTemperatureConfig ) )
                {
                    InvalidBearingOilTemperatureConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case SignalType::NotFitted:
                // Sensor not fitted - no configuration needed
                break;
            default:
                // Invalid configuration!
                InvalidBearingOilTemperatureConfig();
                break;
            }

            //
            // Bearing Oil Level
            //

            _bearingOilLevelConfig.SignalType = JetControlParameters::BearingOilLevelSignalType();
            _bearingOilLevelConfig.Input = JetControlParameters::BearingOilLevelInput();

            switch ( _bearingOilLevelConfig.SignalType )
            {
            case SignalType::TTLSwitchNormallyLow:
            case SignalType::SwitchNormallyClosed:
            {
                bool debouncerValid = _bearingOilLevelDiscreteDebouncer.Init( _LevelFaultSetDebounce,
                                                                              _LevelFaultClearDebounce,
                                                                              _FaultyDiscreteSensorDebounce );
                if ( !debouncerValid )
                {
                    InvalidBearingOilLevelConfig();
                }
                else if ( !BuildBearingOilLevelSensor( _bearingOilLevelConfig ) )
                {
                    InvalidBearingOilLevelConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case SignalType::NotFitted:
                // Sensor not fitted - no configuration needed
                break;
            default:
                // Invalid configuration!
                InvalidBearingOilLevelConfig();
                break;
            }

            //
            // Bearing Oil Pressure
            //

            _bearingOilPressureConfig.SignalType = JetControlParameters::BearingOilPressureSignalType();
            _bearingOilPressureConfig.Input = JetControlParameters::BearingOilPressureInput();

            switch ( _bearingOilPressureConfig.Input )
            {
            case JetSensorInput::BRNG_LVL:
            case JetSensorInput::JHPU_LVL:
            case JetSensorInput::JHPU_TEMP:
            case JetSensorInput::FILT_A:
            case JetSensorInput::FILT_B:
            case JetSensorInput::FILT_C:
            case JetSensorInput::FILT_D:
            case JetSensorInput::PT100_A:
            case JetSensorInput::PT100_B:
            {
                bool debouncerValid = _bearingOilPressureDiscreteDebouncer.Init( _PressureFaultSetDebounce,
                                                                                 _PressureFaultClearDebounce,
                                                                                 _FaultyDiscreteSensorDebounce );
                if ( !debouncerValid )
                {
                    InvalidBearingOilPressureConfig();
                }
                else if ( !BuildBearingOilPressureSensor( _bearingOilPressureConfig ) )
                {
                    InvalidBearingOilPressureConfig();
                }
                else
                {
                    // All good!
                }
                break;
            }
            case JetSensorInput::NotFitted:
                // Sensor not fitted - no configuration needed
                break;
            default:
                // Invalid configuration!
                InvalidBearingOilPressureConfig();
                break;
            }
        }
        else
        {
            // H/W Table not valid for our purposes.
            // Just invalidate everything
            InvalidHydraulicOilTemperatureConfig();
            InvalidHydraulicOilPressureConfig();
            InvalidHydraulicOilLevelConfig();
            InvalidBearingOilTemperatureConfig();
            InvalidBearingOilPressureConfig();
            InvalidBearingOilLevelConfig();
        }
    }

    void JetOilMonitor::InvalidHydraulicOilTemperatureConfig()
    {
        _hydraulicOilTemperatureConfig.SignalType = SignalType::Invalid;
        _jetOilStatus.HydraulicOilTemperature = TemperatureBipolarShortish::Error;
        _jetOilStatus.HydraulicOilTemperatureOK = false;
    }

    void JetOilMonitor::InvalidHydraulicOilLevelConfig()
    {
        _hydraulicOilLevelConfig.SignalType = SignalType::Invalid;
        _jetOilStatus.HydraulicOilLevel = PercentageShort::Error;
        _jetOilStatus.HydraulicOilLevelOK = false;
    }

    void JetOilMonitor::InvalidHydraulicOilPressureConfig()
    {
        _hydraulicOilPressureConfig.SignalType = SignalType::Invalid;
        _jetOilStatus.HydraulicOilPressure = PressureShort::Error;
        _jetOilStatus.HydraulicOilPressureOK = false;
    }

    void JetOilMonitor::InvalidBearingOilTemperatureConfig()
    {
        _bearingOilTemperatureConfig.SignalType = SignalType::Invalid;
        _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::Error;
        _jetOilStatus.BearingOilTemperatureOK = false;
    }

    void JetOilMonitor::InvalidBearingOilLevelConfig()
    {
        _bearingOilLevelConfig.SignalType = SignalType::Invalid;
        _jetOilStatus.BearingOilLevel = PercentageShort::Error;
        _jetOilStatus.BearingOilLevelOK = false;
    }

    void JetOilMonitor::InvalidBearingOilPressureConfig()
    {
        _bearingOilPressureConfig.SignalType = SignalType::Invalid;
        _jetOilStatus.BearingOilPressure = PressureShort::Error;
        _jetOilStatus.BearingOilPressureOK = false;
    }

    void JetOilMonitor::Tick()
    {
        if ( _initialised )
        {
            UpdateJetStatus();
            SendJetStatus();
        }
    }

    void JetOilMonitor::UpdateJetStatus()
    {
        if ( _initialGraceTimer.IsActive() )
        {
            return;
        }

        UpdateHydraulicOilLevel();
        UpdateHydraulicOilTemperature();
        UpdateHydraulicOilPressure();

        UpdateBearingOilLevel();
        UpdateBearingOilTemperature();
        UpdateBearingOilPressure();

        _hydraulicOilTemperatureDiagnostic.Update( _jetOilStatus.HydraulicOilTemperature, IsInRange );
        _hydraulicOilLevelDiagnostic.Update( _jetOilStatus.HydraulicOilLevel, IsInRange );
        _hydraulicOilPressureDiagnostic.Update( _jetOilStatus.HydraulicOilPressure, IsInRange );

        _bearingOilTemperatureDiagnostic.Update( _jetOilStatus.BearingOilTemperature, IsInRange );
        _bearingOilLevelDiagnostic.Update( _jetOilStatus.BearingOilLevel, IsInRange );
        _bearingOilPressureDiagnostic.Update( _jetOilStatus.BearingOilPressure, IsInRange );
    }

    IAbsoluteSensor* JetOilMonitor::GetSensor( JetOilFunctionID functionID )
    {
        IAbsoluteSensor* psensor( nullptr );
        if ( _jetOilSensorBuilders[(uint32_t)functionID] != nullptr )
        {
            psensor = _jetOilSensorBuilders[(uint32_t)functionID]->GetAbsoluteSensor();
        }

        return psensor;
    }

    void JetOilMonitor::UpdateHydraulicOilTemperature()
    {
        IAbsoluteSensor* pjhpuOilTemperatureSensor = GetSensor( JetOilFunctionID::JHPUOilTemperature );
        switch ( _hydraulicOilTemperatureConfig.SignalType )
        {
        case SignalType::Voltage:
        {
            Voltage sensorVoltage( Voltage::Error );
            if ( pjhpuOilTemperatureSensor != nullptr )
            {
                sensorVoltage = pjhpuOilTemperatureSensor->ReadAsVoltageSensor();
            }
            TemperatureBipolarShortish temperature;
            bool temperatureOK;

            if ( !IsInRange( sensorVoltage ) )
            {
                // Either a sensor fault, or the sensor is unplugged
                temperature = TemperatureBipolarShortish::Error;
            }
            else
            {
                // Apply filtering to the voltage
                sensorVoltage = _jhpuTempVoltageFilter.Add( ( uint16_t ) sensorVoltage );
                // Convert to temperature
                TemperatureBipolar temperatureBipolar = Convert::ScaleToWithGainAndOffset( sensorVoltage,
                                                                                           _hydraulicOilTemperatureConfig.Gain,
                                                                                           _hydraulicOilTemperatureConfig.Offset );
                temperature = Convert::TypeTo<TemperatureBipolarShortish>( temperatureBipolar );
            }

            // De-bounce & check for faults
            _hydraulicOilTemperatureFaultDebouncer.Update( temperature );
            temperature = _hydraulicOilTemperatureFaultDebouncer.Value();
            temperatureOK = !_hydraulicOilTemperatureFaultDebouncer.FaultIsPresent();

            _jetOilStatus.HydraulicOilTemperature = temperature;
            _jetOilStatus.HydraulicOilTemperatureOK = temperatureOK;

            break;
        }

        case SignalType::ResistanceVeryLow:
        {
            ResistanceVeryLow sensorResistance( ResistanceVeryLow::Error );
            if ( pjhpuOilTemperatureSensor != nullptr )
            {
                sensorResistance = pjhpuOilTemperatureSensor->ReadAsResistanceSensor();
            }

            TemperatureBipolarShortish temperature;
            bool temperatureOK;

            if ( !IsInRange( sensorResistance  ) )
            {
                // Either a sensor fault, or the sensor is unplugged
                temperature = TemperatureBipolarShortish::Error;
            }
            else
            {
                // Convert to temperature
                TemperatureBipolar temperatureBipolar = Convert::ScaleToWithGainAndOffset( sensorResistance,
                                                                                           _hydraulicOilTemperatureConfig.Gain,
                                                                                           _hydraulicOilTemperatureConfig.Offset );
                temperature = Convert::TypeTo<TemperatureBipolarShortish>( temperatureBipolar );
            }

            // De-bounce & check for faults
            _hydraulicOilTemperatureFaultDebouncer.Update( temperature );
            temperature = _hydraulicOilTemperatureFaultDebouncer.Value();
            temperatureOK = !_hydraulicOilTemperatureFaultDebouncer.FaultIsPresent();

            _jetOilStatus.HydraulicOilTemperature = temperature;
            _jetOilStatus.HydraulicOilTemperatureOK = temperatureOK;

            break;
        }

        case SignalType::NotFitted:
            _jetOilStatus.HydraulicOilTemperature = TemperatureBipolarShortish::NotFitted;
            _jetOilStatus.HydraulicOilTemperatureOK = true;
            break;

        default:
            _jetOilStatus.HydraulicOilTemperature = TemperatureBipolarShortish::Error;
            _jetOilStatus.HydraulicOilTemperatureOK = false;
            break;
        }
    }

    void JetOilMonitor::UpdateHydraulicOilLevel()
    {
        IAbsoluteSensor* pjhpuOilLevelSensor = GetSensor( JetOilFunctionID::JHPUOilLevel );
        switch ( _hydraulicOilLevelConfig.SignalType )
        {
        case SignalType::TTLSwitchNormallyLow:
        case SignalType::SwitchNormallyClosed:
        {
            Discrete switchState( Discrete::Error );
            if ( pjhpuOilLevelSensor != nullptr )
            {
                switchState = pjhpuOilLevelSensor->ReadAsSwitchSensor();
            }

            Discrete oilLevelOK;
            bool inverted = ( _hydraulicOilLevelConfig.SignalType == SignalType::TTLSwitchNormallyLow );
            if ( switchState == Discrete::On )
            {
                // Switch ON = Oil Level OK ( Low if inverted )
                oilLevelOK = inverted ? Discrete::Off : Discrete::On;
            }
            else if ( switchState == Discrete::Off )
            {
                // Switch Off = Oil Level Low ( OK if inverted )
                oilLevelOK = inverted ? Discrete::On : Discrete::Off;
            }
            else
            {
                // Error or NotFitted
                oilLevelOK = switchState;
            }
            // Pass through the De-bouncer
            _hydraulicOilLevelDiscreteDebouncer.Update( oilLevelOK );
            oilLevelOK = _hydraulicOilLevelDiscreteDebouncer.Value();

            _jetOilStatus.HydraulicOilLevelOK = ( oilLevelOK == Discrete::On );
            switch ( oilLevelOK )
            {
            case Discrete::On:
                _jetOilStatus.HydraulicOilLevel = PercentageShort::OK;
                break;
            case Discrete::Off:
                _jetOilStatus.HydraulicOilLevel = PercentageShort::OutOfLimit;
                break;
            default:
                _jetOilStatus.HydraulicOilLevel = PercentageShort::Error;
                break;
            }

            break;
        }
        case SignalType::NotFitted:
            _jetOilStatus.HydraulicOilLevel = PercentageShort::NotFitted;
            _jetOilStatus.HydraulicOilLevelOK = true;
            break;

        default:
            _jetOilStatus.HydraulicOilLevel = PercentageShort::Error;
            _jetOilStatus.HydraulicOilLevelOK = false;
            break;
        }
    }

    void JetOilMonitor::UpdateHydraulicOilPressure()
    {
        IAbsoluteSensor* pjhpuOilPressureSensor = GetSensor( JetOilFunctionID::JHPUOilPressure );
        switch ( _hydraulicOilPressureConfig.SignalType )
        {
        case SignalType::Current:
        {
            CurrentUltraLow sensorCurrent( CurrentUltraLow::Error );
            if ( pjhpuOilPressureSensor != nullptr )
            {
                sensorCurrent = pjhpuOilPressureSensor->ReadAsCurrentSensor();
            }

            PressureShort pressure;
            bool pressureOK;

            if ( !IsInRange( sensorCurrent ) )
            {
                // Either a sensor fault, or the sensor is unplugged
                pressure = PressureShort::Error;
            }
            else
            {
                // Convert to pressure. Need to work in Pressure, Bipolar so we don't overflow
                PressureBipolar pressureBipolar = Convert::ScaleToWithGainAndOffset( sensorCurrent,
                                                                                     _hydraulicOilPressureConfig.Gain,
                                                                                     _hydraulicOilPressureConfig.Offset );
                pressure = Convert::TypeTo<PressureShort>( pressureBipolar, false );
            }

            // De-bounce & check for faults
            _hydraulicOilPressureFaultDebouncer.Update( pressure );
            pressure = _hydraulicOilPressureFaultDebouncer.Value();
            pressureOK = !_hydraulicOilPressureFaultDebouncer.FaultIsPresent();

            _jetOilStatus.HydraulicOilPressure = pressure;
            _jetOilStatus.HydraulicOilPressureOK = pressureOK;

            break;
        }

        case SignalType::NotFitted:
            _jetOilStatus.HydraulicOilPressure = PressureShort::NotFitted;
            _jetOilStatus.HydraulicOilPressureOK = true;
            break;

        default:
            _jetOilStatus.HydraulicOilPressure = PressureShort::Error;
            _jetOilStatus.HydraulicOilPressureOK = false;
            break;
        }
    }

    void JetOilMonitor::UpdateBearingOilTemperature()
    {
        IAbsoluteSensor* pbearingOilTemperatureSensor = GetSensor( JetOilFunctionID::BearingOilTemperature );
        switch ( _bearingOilTemperatureConfig.SignalType )
        {
        case SignalType::SwitchNormallyOpen:
        case SignalType::SwitchNormallyClosed:
        {
            Discrete switchState( Discrete::Error );
            if ( pbearingOilTemperatureSensor != nullptr )
            {
                switchState = pbearingOilTemperatureSensor->ReadAsSwitchSensor();
            }

            Discrete oilTemperatureOK;
            if ( switchState == Discrete::On )
            {
                oilTemperatureOK = ( _bearingOilTemperatureConfig.SignalType == SignalType::SwitchNormallyOpen ) ? Discrete::Off : Discrete::On;
            }
            else if ( switchState == Discrete::Off )
            {
                oilTemperatureOK = ( _bearingOilTemperatureConfig.SignalType == SignalType::SwitchNormallyOpen ) ? Discrete::On : Discrete::Off;
            }
            else
            {
                // Error or NotFitted
                oilTemperatureOK = switchState;
            }
            // Pass through the De-bouncer
            _bearingOilTemperatureDiscreteDebouncer.Update( oilTemperatureOK );
            oilTemperatureOK = _bearingOilTemperatureDiscreteDebouncer.Value();

            // Set OK = false if the temperature is out of range or in Error
            // We should never get NotFitted here as if the sensor is NotFitted we
            // won't be in this code block.
            _jetOilStatus.BearingOilTemperatureOK = ( oilTemperatureOK == Discrete::On );
            switch ( oilTemperatureOK )
            {
            case Discrete::On:
                _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::OK;
                break;
            case Discrete::Off:
                _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::OutOfLimit;
                break;
            default:
                _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::Error;
                break;
            }

            break;
        }

        case SignalType::Voltage:
        {
            Voltage sensorVoltage( Voltage::Error );
            if ( pbearingOilTemperatureSensor != nullptr )
            {
                sensorVoltage = pbearingOilTemperatureSensor->ReadAsVoltageSensor();
            }

            TemperatureBipolarShortish temperature;
            bool temperatureOK;

            if ( !IsInRange( sensorVoltage ) )
            {
                // Either a sensor fault, or the sensor is unplugged
                temperature = TemperatureBipolarShortish::Error;
            }
            else
            {
                // Apply filtering to the voltage
                sensorVoltage = _jhpuTempVoltageFilter.Add( ( uint16_t ) sensorVoltage );
                // Convert to temperature
                TemperatureBipolar temperatureBipolar = Convert::ScaleToWithGainAndOffset( sensorVoltage,
                                                                                           _bearingOilTemperatureConfig.Gain,
                                                                                           _bearingOilTemperatureConfig.Offset );
                temperature = Convert::TypeTo<TemperatureBipolarShortish>( temperatureBipolar );
            }

            // De-bounce & check for faults
            _bearingOilTemperatureFaultDebouncer.Update( temperature );
            temperature = _bearingOilTemperatureFaultDebouncer.Value();
            temperatureOK = !_bearingOilTemperatureFaultDebouncer.FaultIsPresent();

            _jetOilStatus.BearingOilTemperature = temperature;
            _jetOilStatus.BearingOilTemperatureOK = temperatureOK;

            break;
        }

        case SignalType::ResistanceVeryLow:
        {
            ResistanceVeryLow sensorResistance( ResistanceVeryLow::Error );
            if ( pbearingOilTemperatureSensor != nullptr )
            {
                sensorResistance = pbearingOilTemperatureSensor->ReadAsResistanceSensor();
            }

            TemperatureBipolarShortish temperature;
            bool temperatureOK;

            if ( !IsInRange( sensorResistance  ) )
            {
                // Either a sensor fault, or the sensor is unplugged
                temperature = TemperatureBipolarShortish::Error;
            }
            else
            {
                // Convert to temperature
                TemperatureBipolar temperatureBipolar = Convert::ScaleToWithGainAndOffset( sensorResistance,
                                                                                           _bearingOilTemperatureConfig.Gain,
                                                                                           _bearingOilTemperatureConfig.Offset );
                temperature = Convert::TypeTo<TemperatureBipolarShortish>( temperatureBipolar );
            }

            // De-bounce & check for faults
            _bearingOilTemperatureFaultDebouncer.Update( temperature );
            temperature = _bearingOilTemperatureFaultDebouncer.Value();
            temperatureOK = !_bearingOilTemperatureFaultDebouncer.FaultIsPresent();

            _jetOilStatus.BearingOilTemperature = temperature;
            _jetOilStatus.BearingOilTemperatureOK = temperatureOK;

            break;
        }

        case SignalType::NotFitted:
            _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::NotFitted;
            _jetOilStatus.BearingOilTemperatureOK = true;
            break;

        default:
            _jetOilStatus.BearingOilTemperature = TemperatureBipolarShortish::Error;
            _jetOilStatus.BearingOilTemperatureOK = false;
            break;
        }
    }

    void JetOilMonitor::UpdateBearingOilLevel()
    {
        IAbsoluteSensor* pbearingOilLevelSensor = GetSensor( JetOilFunctionID::BearingOilLevel );
        switch ( _bearingOilLevelConfig.SignalType )
        {
        case SignalType::SwitchNormallyClosed:
        case SignalType::SwitchNormallyOpen:
        case SignalType::TTLSwitchNormallyHigh:
        case SignalType::TTLSwitchNormallyLow:
        {
            Discrete switchState( Discrete::Error );
            if ( pbearingOilLevelSensor != nullptr )
            {
                switchState = pbearingOilLevelSensor->ReadAsSwitchSensor();
            }

            Discrete levelOK;
            bool inverted = ( (_bearingOilLevelConfig.SignalType == SignalType::SwitchNormallyOpen) ||
                              ( _bearingOilLevelConfig.SignalType == SignalType::TTLSwitchNormallyLow ) );
            if ( switchState == Discrete::On )
            {
                // Switch ON = Oil Level OK ( Low if inverted )
                levelOK = inverted ? Discrete::Off : Discrete::On;
            }
            else if ( switchState == Discrete::Off )
            {
                // Switch Off = Oil Level Low ( OK if inverted )
                levelOK = inverted ? Discrete::On : Discrete::Off;
            }
            else
            {
                // Error or NotFitted
                levelOK = switchState;
            }

            // Pass through the De-bouncer
            _bearingOilLevelDiscreteDebouncer.Update( levelOK );
            levelOK = _bearingOilLevelDiscreteDebouncer.Value();

            // Set OK = false if the level is out of range or in Error
            // We should never get NotFitted here as if the sensor is NotFitted we
            // won't be in this code block.
            _jetOilStatus.BearingOilLevelOK = ( levelOK == Discrete::On );
            switch ( levelOK )
            {
            case Discrete::On:
                _jetOilStatus.BearingOilLevel = PercentageShort::OK;
                break;
            case Discrete::Off:
                _jetOilStatus.BearingOilLevel = PercentageShort::OutOfLimit;
                break;
            default:
                _jetOilStatus.BearingOilLevel = PercentageShort::Error;
                break;
            }

            break;
        }

        case SignalType::NotFitted:
            _jetOilStatus.BearingOilLevel = PercentageShort::NotFitted;
            _jetOilStatus.BearingOilLevelOK = true;
            break;

        default:
            _jetOilStatus.BearingOilLevel = PercentageShort::Error;
            _jetOilStatus.BearingOilLevelOK = false;
            break;
        }
    }

    void JetOilMonitor::UpdateBearingOilPressure()
    {
        IAbsoluteSensor* pbearingOilPressureSensor = GetSensor( JetOilFunctionID::BearingOilPressure );
        switch ( _bearingOilPressureConfig.SignalType )
        {
        case SignalType::SwitchNormallyClosed:
        case SignalType::SwitchNormallyOpen:
        {
            Discrete switchState( Discrete::Error );
            if ( pbearingOilPressureSensor != nullptr )
            {
                switchState = pbearingOilPressureSensor->ReadAsSwitchSensor();
            }

            Discrete oilPressureOK;
            bool inverted = ( _bearingOilPressureConfig.SignalType == SignalType::SwitchNormallyOpen );
            if ( switchState == Discrete::On )
            {
                // Switch ON = Oil Pressure OK ( Low if inverted )
                oilPressureOK = inverted ? Discrete::Off : Discrete::On;
            }
            else if ( switchState == Discrete::Off )
            {
                // Switch Off = Oil Pressure Low ( OK if inverted )
                oilPressureOK = inverted ? Discrete::On : Discrete::Off;
            }
            else
            {
                // Error or NotFitted
                oilPressureOK = switchState;
            }
            // Pass through the De-bouncer
            _bearingOilPressureDiscreteDebouncer.Update( oilPressureOK );
            oilPressureOK = _bearingOilPressureDiscreteDebouncer.Value();

            // Set OK = false if the pressure is out of range or in Error
            // We should never get NotFitted here as if the sensor is NotFitted we
            // won't be in this code block.
            _jetOilStatus.BearingOilPressureOK = ( oilPressureOK == Discrete::On );
            switch ( oilPressureOK )
            {
            case Discrete::On:
                _jetOilStatus.BearingOilPressure = PressureShort::OK;
                break;
            case Discrete::Off:
                _jetOilStatus.BearingOilPressure = PressureShort::OutOfLimit;
                break;
            default:
                _jetOilStatus.BearingOilPressure = PressureShort::Error;
                break;
            }

            break;
        }

        case SignalType::NotFitted:
            _jetOilStatus.BearingOilPressure = PressureShort::NotFitted;
            _jetOilStatus.BearingOilPressureOK = true;
            break;

        default:
            _jetOilStatus.BearingOilPressure = PressureShort::Error;
            _jetOilStatus.BearingOilPressureOK = false;
            break;
        }
    }

    void JetOilMonitor::SendJetStatus()
    {
        // ONLY send the Jet Oil Status message if we are Operational
        // If we aren't, all values will be 'Error' anyway so there's no point...
        if ( OperatingConditionManager::IsOperational() )
        {
            // Only send once every second, even if it has changed
            _jetOilStatusSender.Send( &_jetOilStatus, false );
        }
    }

}
