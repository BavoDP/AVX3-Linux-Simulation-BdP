using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;
using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JetInterfaceParameters
    {
        private const bool _Trace = true;

        private static PercentageUnipolar _defaultReverseDuctClearThrottleLimit;
        private static RPM _defaultIdleJetShaftRPM;
        private static RPM _defaultMaximumJetShaftRPM;

        private static PercentageUnipolar _defaultMaximumThrottleWithReverseInStream;
        private static bool _defaultReverseDuctThrottleInhibitIsEnabled;

        private static TemperatureBipolarShortish _defaultHydraulicOilMaximumTemperatureThreshold;
        private static PressureShort _defaultHydraulicOilMinimumPressureThreshold;
        private static PressureShort _defaultHydraulicOilMaximumPressureThreshold;
        private static TemperatureBipolarShortish _defaultBearingOilMaximumTemperatureThreshold;

        private static PositionSensorType _defaultPositionSensor;
        private static ShaftSpeedSensorType _defaultShaftSpeedSensor;
        private static ulong _defaultJetShaftFeatureCount;
        private static TemperatureSensorType _defaultTemperatureSensor;
        private static LevelSensorType _defaultLevelSensor;
        private static PressureSensorType _defaultPressureSensor;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetInterfaceParameters()
        {
            SetDefaultValues();

            this.ReverseDuctClearThrottleLimit = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultReverseDuctClearThrottleLimit );
            // PENDING - workaround for http://hamctl/trac/ticket/9048 : Some Parameters not holding their default value
            //           of NotFitted assigned in the usual way - instead stay as Error
            this.ReverseDuctClearTimeout = new NumericDataValue<TimeInterval, TimeInterval.Values>( TimeInterval.Values.NotFitted );
            this.ReverseDuctClearTimeout.AssignDefaultValue( TimeInterval.Values.NotFitted );

            this.IdleJetShaftRPM = new NumericDataValue<RPM, RPM.Values>( _defaultIdleJetShaftRPM );
            this.MaximumJetShaftRPM = new NumericDataValue<RPM, RPM.Values>( _defaultMaximumJetShaftRPM );

            this.MaximumThrottleWithReverseInStream = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultMaximumThrottleWithReverseInStream );
            this.ReverseDuctThrottleInhibitIsEnabled = new BooleanDataValue( _defaultReverseDuctThrottleInhibitIsEnabled );

            this.SteeringPositionControlParameters = new JetAxisPositionControlParameters();
            this.SteeringCurrentControlParameters = new JetAxisCurrentControlParameters();

            this.ReversePositionControlParameters = new JetAxisPositionControlParameters();
            this.ReverseCurrentControlParameters = new JetAxisCurrentControlParameters();

            this.HydraulicOilMaximumTemperatureThreshold = new NumericDataValue<TemperatureBipolarShortish, TemperatureBipolarShortish.Values>( _defaultHydraulicOilMaximumTemperatureThreshold );
            this.HydraulicOilMinimumPressureThreshold = new NumericDataValue<PressureShort, PressureShort.Values>( _defaultHydraulicOilMinimumPressureThreshold );
            this.HydraulicOilMaximumPressureThreshold = new NumericDataValue<PressureShort, PressureShort.Values>( _defaultHydraulicOilMaximumPressureThreshold );
            this.BearingOilMaximumTemperatureThreshold = new NumericDataValue<TemperatureBipolarShortish, TemperatureBipolarShortish.Values>( _defaultBearingOilMaximumTemperatureThreshold );

            this.SteeringPositionSensor = new EnumDataValue<PositionSensorType>( _defaultPositionSensor );
            this.ReversePositionSensor = new EnumDataValue<PositionSensorType>( _defaultPositionSensor );
            this.ShaftSpeedSensor = new EnumDataValue<ShaftSpeedSensorType>( _defaultShaftSpeedSensor );
            this.JetShaftFeatureCount = new UnsignedIntegerDataValue( _defaultJetShaftFeatureCount );
            this.HydraulicOilTemperatureSensor = new EnumDataValue<TemperatureSensorType>( _defaultTemperatureSensor );
            this.HydraulicOilLevelSensor = new EnumDataValue<LevelSensorType>( _defaultLevelSensor );
            this.HydraulicOilPressureSensor = new EnumDataValue<PressureSensorType>( _defaultPressureSensor );
            this.BearingTemperatureSensor = new EnumDataValue<TemperatureSensorType>( _defaultTemperatureSensor );
            this.BearingOilLevelSensor = new EnumDataValue<LevelSensorType>( _defaultLevelSensor );
            this.BearingOilPressureSensor = new EnumDataValue<PressureSensorType>( _defaultPressureSensor );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "ReverseDuctClearThrottleLimit" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> ReverseDuctClearThrottleLimit { get; set; }

        [XmlElement( "ReverseDuctClearTimeout" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> ReverseDuctClearTimeout { get; set; }

        [XmlElement( "IdleJetShaftRPM" )]
        public NumericDataValue<RPM, RPM.Values> IdleJetShaftRPM { get; set; }

        [XmlElement( "MaximumJetShaftRPM" )]
        public NumericDataValue<RPM, RPM.Values> MaximumJetShaftRPM { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "MaximumThrottleWithReverseInStream" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> MaximumThrottleWithReverseInStream { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "ReverseDuctThrottleInhibitIsEnabled" )]
        public BooleanDataValue ReverseDuctThrottleInhibitIsEnabled { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "SteeringPositionControlParameters" )]
        public JetAxisPositionControlParameters SteeringPositionControlParameters { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "SteeringCurrentControlParameters" )]
        public JetAxisCurrentControlParameters SteeringCurrentControlParameters { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "ReversePositionControlParameters" )]
        public JetAxisPositionControlParameters ReversePositionControlParameters { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "ReverseCurrentControlParameters" )]
        public JetAxisCurrentControlParameters ReverseCurrentControlParameters { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HydraulicOilMaximumTemperatureThreshold" )]
        public NumericDataValue<TemperatureBipolarShortish, TemperatureBipolarShortish.Values> HydraulicOilMaximumTemperatureThreshold { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HydraulicOilMinimumPressureThreshold" )]
        public NumericDataValue<PressureShort, PressureShort.Values> HydraulicOilMinimumPressureThreshold { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HydraulicOilMaximumPressureThreshold" )]
        public NumericDataValue<PressureShort, PressureShort.Values> HydraulicOilMaximumPressureThreshold { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "BearingOilMaximumTemperatureThreshold" )]
        public NumericDataValue<TemperatureBipolarShortish, TemperatureBipolarShortish.Values> BearingOilMaximumTemperatureThreshold { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "SteeringPositionSensor" )]
        public EnumDataValue<PositionSensorType> SteeringPositionSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "ReversePositionSensor" )]
        public EnumDataValue<PositionSensorType> ReversePositionSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "ShaftSpeedSensor" )]
        public EnumDataValue<ShaftSpeedSensorType> ShaftSpeedSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "JetShaftFeatureCount" )]
        public UnsignedIntegerDataValue JetShaftFeatureCount { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HydraulicOilTemperatureSensor" )]
        public EnumDataValue<TemperatureSensorType> HydraulicOilTemperatureSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HydraulicOilLevelSensor" )]
        public EnumDataValue<LevelSensorType> HydraulicOilLevelSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HydraulicOilPressureSensor" )]
        public EnumDataValue<PressureSensorType> HydraulicOilPressureSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "BearingOilTemperatureSensor" )]
        public EnumDataValue<TemperatureSensorType> BearingTemperatureSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "BearingOilLevelSensor" )]
        public EnumDataValue<LevelSensorType> BearingOilLevelSensor { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "BearingOilPressureSensor" )]
        public EnumDataValue<PressureSensorType> BearingOilPressureSensor { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.ReverseDuctClearThrottleLimit.IsNumericTypeDefault )
            {
                this.ReverseDuctClearThrottleLimit.AssignDefaultValue( _defaultReverseDuctClearThrottleLimit );
            }
            if ( this.ReverseDuctClearTimeout.IsNumericTypeDefault )
            {
                this.ReverseDuctClearTimeout.AssignDefaultValue( TimeInterval.Values.NotFitted );
            }
            if ( this.IdleJetShaftRPM.IsNumericTypeDefault )
            {
                this.IdleJetShaftRPM.AssignDefaultValue( _defaultIdleJetShaftRPM );
            }
            if ( this.MaximumJetShaftRPM.IsNumericTypeDefault )
            {
                this.MaximumJetShaftRPM.AssignDefaultValue( _defaultMaximumJetShaftRPM );
            }

            if ( this.MaximumThrottleWithReverseInStream.IsNumericTypeDefault )
            {
                this.MaximumThrottleWithReverseInStream.AssignDefaultValue( _defaultMaximumThrottleWithReverseInStream );
            }

            if ( this.ReverseDuctThrottleInhibitIsEnabled.IsBooleanDefault )
            {
                this.ReverseDuctThrottleInhibitIsEnabled.AssignDefaultValue( _defaultReverseDuctThrottleInhibitIsEnabled );
            }

            this.SteeringPositionControlParameters.UpdateDefaultedParameters();

            this.SteeringCurrentControlParameters.UpdateDefaultedParameters();

            this.ReversePositionControlParameters.UpdateDefaultedParameters();

            this.ReverseCurrentControlParameters.UpdateDefaultedParameters();

            if ( this.HydraulicOilMaximumTemperatureThreshold.IsNumericTypeDefault )
            {
                this.HydraulicOilMaximumTemperatureThreshold.AssignDefaultValue( _defaultHydraulicOilMaximumTemperatureThreshold );
            }

            if ( this.HydraulicOilMinimumPressureThreshold.IsNumericTypeDefault )
            {
                this.HydraulicOilMinimumPressureThreshold.AssignDefaultValue( _defaultHydraulicOilMinimumPressureThreshold );
            }

            if ( this.HydraulicOilMaximumPressureThreshold.IsNumericTypeDefault )
            {
                this.HydraulicOilMaximumPressureThreshold.AssignDefaultValue( _defaultHydraulicOilMaximumPressureThreshold );
            }

            if ( this.BearingOilMaximumTemperatureThreshold.IsNumericTypeDefault )
            {
                this.BearingOilMaximumTemperatureThreshold.AssignDefaultValue( _defaultBearingOilMaximumTemperatureThreshold );
            }

            if ( this.SteeringPositionSensor.IsEnumDefault )
            {
                this.SteeringPositionSensor.AssignDefaultValue( _defaultPositionSensor );
            }

            if ( this.ReversePositionSensor.IsEnumDefault )
            {
                this.ReversePositionSensor.AssignDefaultValue( _defaultPositionSensor );
            }

            if ( this.ShaftSpeedSensor.IsEnumDefault )
            {
                this.ShaftSpeedSensor.AssignDefaultValue( _defaultShaftSpeedSensor );
            }

            // JetShaftFeatureCount is an UnsignedIntegerDataValue with no IsNumericTypeDefault or IsEnumDefault for use in this check
            // Code commented out to unblock AVX Project Designer testing
            // PENDING: Implement a new method of checking whether JetShaftFeatureCount should be reset to the default value

            //if (this.JetShaftFeatureCount.IsDefault)
            //{
            //    this.JetShaftFeatureCount.AssignDefaultValue( _defaultJetShaftFeatureCount );
            //}

            if ( this.HydraulicOilTemperatureSensor.IsEnumDefault )
            {
                this.HydraulicOilTemperatureSensor.AssignDefaultValue( _defaultTemperatureSensor );
            }

            if ( this.HydraulicOilLevelSensor.IsEnumDefault )
            {
                this.HydraulicOilLevelSensor.AssignDefaultValue( _defaultLevelSensor );
            }

            if ( this.HydraulicOilPressureSensor.IsEnumDefault )
            {
                this.HydraulicOilPressureSensor.AssignDefaultValue( _defaultPressureSensor );
            }

            if ( this.BearingTemperatureSensor.IsEnumDefault )
            {
                this.BearingTemperatureSensor.AssignDefaultValue( _defaultTemperatureSensor );
            }

            if ( this.BearingOilLevelSensor.IsEnumDefault )
            {
                this.BearingOilLevelSensor.AssignDefaultValue( _defaultLevelSensor );
            }

            if ( this.BearingOilPressureSensor.IsEnumDefault )
            {
                this.BearingOilPressureSensor.AssignDefaultValue( _defaultPressureSensor );
            }
        }

        public List<SystemParameterPair> PairWith( JetInterfaceParameters parameters, bool advancedControlIsFitted, bool electricSystemIsFitted )
        {
            var parameterPairs = new List<SystemParameterPair>();

            string heading = "Jet Properties";

            if ( advancedControlIsFitted || electricSystemIsFitted )
            {
                parameterPairs.Add( new SystemParameterPair( "Idle Jet Shaft RPM",
                                                             this.IdleJetShaftRPM,
                                                             parameters.IdleJetShaftRPM,
                                                             heading ) );
                parameterPairs.Add( new SystemParameterPair( "Maximum Jet Shaft RPM",
                                                             this.MaximumJetShaftRPM,
                                                             parameters.MaximumJetShaftRPM ) );
                parameterPairs.Add( new SystemParameterPair( "Reverse Duct Clear Throttle Limit",
                                                             this.ReverseDuctClearThrottleLimit,
                                                             parameters.ReverseDuctClearThrottleLimit ) );
                parameterPairs.Add( new SystemParameterPair( "Reverse Duct Clear Timeout",
                                                             this.ReverseDuctClearTimeout,
                                                             parameters.ReverseDuctClearTimeout ) );
                heading = "";
            }

            parameterPairs.Add( new SystemParameterPair( "MaximumThrottleWithReverseInStream",
                                                         this.MaximumThrottleWithReverseInStream,
                                                         parameters.MaximumThrottleWithReverseInStream,
                                                         heading ) );

            parameterPairs.Add( new SystemParameterPair( "ReverseDuctThrottleInhibitIsEnabled",
                                                         this.ReverseDuctThrottleInhibitIsEnabled,
                                                         parameters.ReverseDuctThrottleInhibitIsEnabled ) );

            parameterPairs.AddRange( this.SteeringPositionControlParameters.PairWith( parameters.SteeringPositionControlParameters, "Steering" ) );
            parameterPairs.AddRange( this.SteeringCurrentControlParameters.PairWith( parameters.SteeringCurrentControlParameters, "Steering" ) );
            parameterPairs.AddRange( this.ReversePositionControlParameters.PairWith( parameters.ReversePositionControlParameters, "Reverse" ) );
            parameterPairs.AddRange( this.ReverseCurrentControlParameters.PairWith( parameters.ReverseCurrentControlParameters, "Reverse" ) );

            parameterPairs.Add( new SystemParameterPair( "Max Hydraulic Oil Temperature",
                                                         this.HydraulicOilMaximumTemperatureThreshold,
                                                         parameters.HydraulicOilMaximumTemperatureThreshold,
                                                         "Hydraulic Oil Monitoring" ) );
            parameterPairs.Add( new SystemParameterPair( "Min Hydraulic Oil Pressure",
                                                         this.HydraulicOilMinimumPressureThreshold,
                                                         parameters.HydraulicOilMinimumPressureThreshold ) );
            parameterPairs.Add( new SystemParameterPair( "Max Hydraulic Oil Pressure",
                                                         this.HydraulicOilMaximumPressureThreshold,
                                                         parameters.HydraulicOilMaximumPressureThreshold ) );
            parameterPairs.Add( new SystemParameterPair( "Max Bearing Temperature",
                                                         this.BearingOilMaximumTemperatureThreshold,
                                                         parameters.BearingOilMaximumTemperatureThreshold,
                                                         "Bearing Monitoring" ) );

            parameterPairs.Add( new SystemParameterPair( "SteeringPositionSensor",
                                                         this.SteeringPositionSensor,
                                                         parameters.SteeringPositionSensor,
                                                         "Sensors" ) );
            parameterPairs.Add( new SystemParameterPair( "ReversePositionSensor",
                                                         this.ReversePositionSensor,
                                                         parameters.ReversePositionSensor ) );
            parameterPairs.Add( new SystemParameterPair( "ShaftSpeedSensor",
                                                         this.ShaftSpeedSensor,
                                                         parameters.ShaftSpeedSensor ) );
            parameterPairs.Add( new SystemParameterPair( "JetShaftFeatureCount",
                                                         this.JetShaftFeatureCount,
                                                         parameters.JetShaftFeatureCount ) );

            parameterPairs.Add( new SystemParameterPair( "HydraulicOilTemperatureSensor",
                                                         this.HydraulicOilTemperatureSensor,
                                                         parameters.HydraulicOilTemperatureSensor ) );

            parameterPairs.Add( new SystemParameterPair( "HydraulicOilLevelSensor",
                                                         this.HydraulicOilLevelSensor,
                                                         parameters.HydraulicOilLevelSensor ) );

            parameterPairs.Add( new SystemParameterPair( "HydraulicOilPressureSensor",
                                                         this.HydraulicOilPressureSensor,
                                                         parameters.HydraulicOilPressureSensor ) );

            parameterPairs.Add( new SystemParameterPair( "BearingTemperatureSensor",
                                                         this.BearingTemperatureSensor,
                                                         parameters.BearingTemperatureSensor ) );

            parameterPairs.Add( new SystemParameterPair( "BearingOilLevelSensor",
                                                         this.BearingOilLevelSensor,
                                                         parameters.BearingOilLevelSensor ) );

            parameterPairs.Add( new SystemParameterPair( "BearingOilPressureSensor",
                                                         this.BearingOilPressureSensor,
                                                         parameters.BearingOilPressureSensor ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultReverseDuctClearThrottleLimit = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "PropulsionLineControl", "ReverseDuctClearThrottleLimit" );

            _defaultIdleJetShaftRPM = (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "PropulsionLineControl", "IdleJetShaftRPM" );

            _defaultMaximumJetShaftRPM = (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "PropulsionLineControl", "MaximumJetShaftRPM" );

            _defaultMaximumThrottleWithReverseInStream = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "StandardControl", "CombinedLeverMaximumAsternThrottle" );

            _defaultReverseDuctThrottleInhibitIsEnabled = ParameterDefaults.BooleanDefault( "ThrottleControl", "ReverseDuctThrottleInhibitIsEnabled" );

            _defaultHydraulicOilMaximumTemperatureThreshold = (TemperatureBipolarShortish)ParameterDefaults.NumericDefault<TemperatureBipolarShortish, TemperatureBipolarShortish.Values>( "HydraulicOilTemperature", "HighLimit" );

            _defaultHydraulicOilMinimumPressureThreshold = (PressureShort)ParameterDefaults.NumericDefault<PressureShort, PressureShort.Values>( "HydraulicOilPressure", "LowLimit" );

            _defaultHydraulicOilMaximumPressureThreshold = (PressureShort)ParameterDefaults.NumericDefault<PressureShort, PressureShort.Values>( "HydraulicOilPressure", "HighLimit" );

            _defaultBearingOilMaximumTemperatureThreshold = (TemperatureBipolarShortish)ParameterDefaults.NumericDefault<TemperatureBipolarShortish, TemperatureBipolarShortish.Values>( "BearingOilTemperature", "HighLimit" );

            // There are multiple position sensor defaults - which should all match - but we only use one here
            _defaultPositionSensor = ParameterDefaults.SetterPropertyDefault<PositionSensorType>( "SteeringPositionSensor" );
            if ( !_defaultPositionSensor.Equals( ParameterDefaults.SetterPropertyDefault<PositionSensorType>( "ReversePositionSensor" ) ) )
            {
                _defaultPositionSensor = PositionSensorType.NotFitted;
            }

            _defaultShaftSpeedSensor = ParameterDefaults.SetterPropertyDefault<ShaftSpeedSensorType>( "ShaftSpeedSensor" );

            // There are temperature position sensor defaults - which should all match - but we only use one here
            _defaultTemperatureSensor = ParameterDefaults.SetterPropertyDefault<TemperatureSensorType>( "BearingOilTemperatureSensor" );
            if ( !_defaultTemperatureSensor.Equals( ParameterDefaults.SetterPropertyDefault<TemperatureSensorType>( "HydraulicOilTemperatureSensor" ) ) )
            {
                _defaultTemperatureSensor = TemperatureSensorType.NotFitted;
            }

            // There are multiple level sensor defaults - which should all match - but we only use one here
            _defaultLevelSensor = ParameterDefaults.SetterPropertyDefault<LevelSensorType>( "BearingOilLevelSensor" );
            if ( !_defaultLevelSensor.Equals( ParameterDefaults.SetterPropertyDefault<LevelSensorType>( "HydraulicOilLevelSensor" ) ) )
            {
                _defaultLevelSensor = LevelSensorType.NotFitted;
            }

            // There are multiple pressure sensor defaults - which should all match - but we only use one here
            _defaultPressureSensor = ParameterDefaults.SetterPropertyDefault<PressureSensorType>( "BearingOilPressureSensor" );
            if ( !_defaultPressureSensor.Equals( ParameterDefaults.SetterPropertyDefault<PressureSensorType>( "HydraulicOilPressureSensor" ) ) )
            {
                _defaultPressureSensor = PressureSensorType.NotFitted;
            }

            _defaultJetShaftFeatureCount = ParameterDefaults.UnsignedNumericDefault( "EngineInterface", "ShaftFeatureCount" );
        }
    }
}
