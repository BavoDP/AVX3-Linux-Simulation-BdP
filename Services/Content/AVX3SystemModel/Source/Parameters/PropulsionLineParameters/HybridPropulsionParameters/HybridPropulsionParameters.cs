using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class HybridPropulsionParameters
    {
        private const bool _Trace = true;

        private static RPM _defaultRPM;
        private static PercentageUnipolar _defaultThrottle;
        private static TimeInterval _defaultAutomaticEngineStartGiveUpTime;
        private static TimeIntervalUltraHigh _defaultAutomaticEngineStopDelay;
        private static TimeInterval _defaultAutomaticEngineStartStaggerDelay;
        private static TimeInterval _defaultAutomaticEngineStartRampDelay;
        private static TimeInterval _defaultAutomaticEngineStartRampTime;
        private static bool _defaultRequireFirstEngineStartByOperator;
        private static TimeInterval _defaultDelay;
        private static bool _DefaultGenerationPowerControlIsFitted = false;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HybridPropulsionParameters()
        {
            SetDefaultValues();
            this.MaximumRPM = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );
            this.IdleRPM = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );
            this.MaximumElectricOnlyRPM = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );
            this.MaximumDieselOnlyRPM = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );
            this.IdleElectricRPM = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );
            this.ThrottleForIdenticalDieselAndElectricRPM = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultThrottle );
            this.MinimumAutomaticDieselRPM = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );

            this.AutomaticEngineStartGiveUpTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultAutomaticEngineStartGiveUpTime );
            this.AutomaticEngineStopDelay = new NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( _defaultAutomaticEngineStopDelay );
            this.AutomaticEngineStartStaggerDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultAutomaticEngineStartStaggerDelay );
            this.AutomaticEngineStartRampDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultAutomaticEngineStartRampDelay );
            this.AutomaticEngineStartRampTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultAutomaticEngineStartRampTime );
            this.RequireFirstEngineStartByOperator = new BooleanDataValue( _defaultRequireFirstEngineStartByOperator );
            this.ZeroThrustElectricStopDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultDelay );
            this.AutomaticDieselToElectricDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultDelay );
            this.UpdateOutputsGiveUpTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultDelay );
            this.AtSpeedThrottleThreshold = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultThrottle );
            this.AtSpeedJetShaftRPMThreshold = new NumericDataValue<RPM, RPM.Values>( _defaultRPM );

            this.GenerationPowerControlIsFitted = new BooleanDataValue( _DefaultGenerationPowerControlIsFitted );

            this.GenerationPowerCurve = new PowerCurve();
            this.HighSpeedBoostPowerCurve = new PowerCurve();
            this.AllSpeedBoostPowerCurve = new PowerCurve();
            this.EnginePowerLimitCurve = new PowerCurve();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumRPM" )]
        public NumericDataValue<RPM, RPM.Values> MaximumRPM { get; set; }

        [XmlElement( "IdleRPM" )]
        public NumericDataValue<RPM, RPM.Values> IdleRPM { get; set; }

        [XmlElement( "MaximumElectricOnlyRPM" )]
        public NumericDataValue<RPM, RPM.Values> MaximumElectricOnlyRPM { get; set; }

        [XmlElement( "MaximumDieselOnlyRPM" )]
        public NumericDataValue<RPM, RPM.Values> MaximumDieselOnlyRPM { get; set; }

        [XmlElement( "IdleElectricRPM" )]
        public NumericDataValue<RPM, RPM.Values> IdleElectricRPM { get; set; }

        [XmlElement( "MinimumAutomaticDieselRPM" )]
        public NumericDataValue<RPM, RPM.Values> MinimumAutomaticDieselRPM { get; set; }

        [XmlElement( "ThrottleForIdenticalDieselAndElectricRPM" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> ThrottleForIdenticalDieselAndElectricRPM { get; set; }

        [XmlElement( "AutomaticEngineStartGiveUpTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> AutomaticEngineStartGiveUpTime { get; set; }

        [XmlElement( "AutomaticEngineStopDelay" )]
        public NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values> AutomaticEngineStopDelay { get; set; }

        [XmlElement( "AutomaticEngineStartStaggerDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> AutomaticEngineStartStaggerDelay { get; set; }

        [XmlElement( "AutomaticEngineStartRampDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> AutomaticEngineStartRampDelay { get; set; }

        [XmlElement( "AutomaticEngineStartRampTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> AutomaticEngineStartRampTime { get; set; }

        [XmlElement( "RequireFirstEngineStartByOperator" )]
        public BooleanDataValue RequireFirstEngineStartByOperator { get; set; }

        [XmlElement( "ZeroThrustElectricStopDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> ZeroThrustElectricStopDelay { get; set; }

        [XmlElement( "AutomaticDieselToElectricDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> AutomaticDieselToElectricDelay { get; set; }

        [XmlElement( "UpdateOutputsGiveUpTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> UpdateOutputsGiveUpTime { get; set; }

        [XmlElement( "AtSpeedJetShaftRPMThreshold" )]
        public NumericDataValue<RPM, RPM.Values> AtSpeedJetShaftRPMThreshold { get; set; }

        [XmlElement( "AtSpeedThrottleThreshold" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> AtSpeedThrottleThreshold { get; set; }

        [XmlElement( "GenerationPowerControlIsFitted" )]
        public BooleanDataValue GenerationPowerControlIsFitted { get; set; }

        [XmlArray( "GenerationPowerCurve" )]
        [XmlArrayItem( "PowerCurvePoint" )]
        public PowerCurve GenerationPowerCurve { get; set; }

        [XmlArray( "HighSpeedBoostPowerCurve" )]
        [XmlArrayItem( "PowerCurvePoint" )]
        public PowerCurve HighSpeedBoostPowerCurve { get; set; }

        [XmlArray( "AllSpeedBoostPowerCurve" )]
        [XmlArrayItem( "PowerCurvePoint" )]
        public PowerCurve AllSpeedBoostPowerCurve { get; set; }

        [XmlArray( "EnginePowerLimitCurve" )]
        [XmlArrayItem( "PowerCurvePoint" )]
        public PowerCurve EnginePowerLimitCurve { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.MaximumRPM.IsNumericTypeDefault )
            {
                this.MaximumRPM.AssignDefaultValue( _defaultRPM );
            }
            if ( this.IdleRPM.IsNumericTypeDefault )
            {
                this.IdleRPM.AssignDefaultValue( _defaultRPM );
            }
            if ( this.MaximumElectricOnlyRPM.IsNumericTypeDefault )
            {
                this.MaximumElectricOnlyRPM.AssignDefaultValue( _defaultRPM );
            }
            if ( this.MaximumDieselOnlyRPM.IsNumericTypeDefault )
            {
                this.MaximumDieselOnlyRPM.AssignDefaultValue( _defaultRPM );
            }
            if ( this.IdleElectricRPM.IsNumericTypeDefault )
            {
                this.IdleElectricRPM.AssignDefaultValue( _defaultRPM );
            }
            if ( this.ThrottleForIdenticalDieselAndElectricRPM.IsNumericTypeDefault )
            {
                this.ThrottleForIdenticalDieselAndElectricRPM.AssignDefaultValue( _defaultThrottle );
            }
            if ( this.AutomaticEngineStartGiveUpTime.IsNumericTypeDefault )
            {
                this.AutomaticEngineStartGiveUpTime.AssignDefaultValue( _defaultAutomaticEngineStartGiveUpTime );
            }
            if ( this.AutomaticEngineStopDelay.IsNumericTypeDefault )
            {
                this.AutomaticEngineStopDelay.AssignDefaultValue( _defaultAutomaticEngineStopDelay );
            }
            if ( this.AutomaticEngineStartStaggerDelay.IsNumericTypeDefault )
            {
                this.AutomaticEngineStartStaggerDelay.AssignDefaultValue( _defaultAutomaticEngineStartStaggerDelay );
            }
            if ( this.AutomaticEngineStartRampDelay.IsNumericTypeDefault )
            {
                this.AutomaticEngineStartRampDelay.AssignDefaultValue( _defaultAutomaticEngineStartRampDelay );
            }
            if ( this.AutomaticEngineStartRampTime.IsNumericTypeDefault )
            {
                this.AutomaticEngineStartRampTime.AssignDefaultValue( _defaultAutomaticEngineStartRampTime );
            }
            if ( this.RequireFirstEngineStartByOperator.IsBooleanDefault )
            {
                this.RequireFirstEngineStartByOperator.AssignDefaultValue( _defaultRequireFirstEngineStartByOperator );
            }
            if ( this.ZeroThrustElectricStopDelay.IsNumericTypeDefault )
            {
                this.ZeroThrustElectricStopDelay.AssignDefaultValue( _defaultDelay );
            }
            if ( this.AutomaticDieselToElectricDelay.IsNumericTypeDefault )
            {
                this.AutomaticDieselToElectricDelay.AssignDefaultValue( _defaultDelay );
            }
            if ( this.UpdateOutputsGiveUpTime.IsNumericTypeDefault )
            {
                this.UpdateOutputsGiveUpTime.AssignDefaultValue( _defaultDelay );
            }
            if ( this.AtSpeedJetShaftRPMThreshold.IsNumericTypeDefault )
            {
                this.AtSpeedJetShaftRPMThreshold.AssignDefaultValue( _defaultRPM );
            }
            if ( this.AtSpeedThrottleThreshold.IsNumericTypeDefault )
            {
                this.AtSpeedThrottleThreshold.AssignDefaultValue( _defaultThrottle );
            }
            if ( this.GenerationPowerControlIsFitted.IsBooleanDefault )
            {
                this.GenerationPowerControlIsFitted.AssignDefaultValue( _DefaultGenerationPowerControlIsFitted );
            }

            // PENDING - Pair Power curves?
        }

        public List<SystemParameterPair> PairWith( HybridPropulsionParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Maximum RPM", this.MaximumRPM, parameters.MaximumRPM, "Hybrid Propulsion" ) );
            parameterPairs.Add( new SystemParameterPair( "Idle RPM", this.IdleRPM, parameters.IdleRPM ) );
            parameterPairs.Add( new SystemParameterPair( "Maximum RPM", this.MaximumElectricOnlyRPM, parameters.MaximumElectricOnlyRPM ) );
            parameterPairs.Add( new SystemParameterPair( "Maximum RPM", this.MaximumDieselOnlyRPM, parameters.MaximumDieselOnlyRPM ) );
            parameterPairs.Add( new SystemParameterPair( "Idle Electric RPM", this.IdleElectricRPM, parameters.IdleElectricRPM ) );

            parameterPairs.Add( new SystemParameterPair( "Throttle For Identical Diesel And Electric RPM",
                this.ThrottleForIdenticalDieselAndElectricRPM, parameters.ThrottleForIdenticalDieselAndElectricRPM ) );

            parameterPairs.Add( new SystemParameterPair( "Minimum Automatic Diesel RPM",
                this.MinimumAutomaticDieselRPM, parameters.MinimumAutomaticDieselRPM ) );

            parameterPairs.Add( new SystemParameterPair( "Automatic Engine Start Give Up Time",
                this.AutomaticEngineStartGiveUpTime, parameters.AutomaticEngineStartGiveUpTime ) );

            parameterPairs.Add( new SystemParameterPair( "Automatic Engine Stop Delay",
                this.AutomaticEngineStopDelay, parameters.AutomaticEngineStopDelay ) );

            parameterPairs.Add( new SystemParameterPair( "Automatic Engine Start Stagger Delay",
                this.AutomaticEngineStartStaggerDelay, parameters.AutomaticEngineStartStaggerDelay ) );

            parameterPairs.Add( new SystemParameterPair( "Automatic Engine Start Ramp Delay",
                this.AutomaticEngineStartRampDelay, parameters.AutomaticEngineStartRampDelay ) );

            parameterPairs.Add( new SystemParameterPair( "Automatic Engine Start Ramp Time",
                this.AutomaticEngineStartRampTime, parameters.AutomaticEngineStartRampTime ) );

            parameterPairs.Add( new SystemParameterPair( "Require First Engine Start by Operator",
                this.RequireFirstEngineStartByOperator, parameters.RequireFirstEngineStartByOperator ) );

            parameterPairs.Add( new SystemParameterPair( "Zero Thrust Electric Stop Delay",
                this.ZeroThrustElectricStopDelay, parameters.ZeroThrustElectricStopDelay ) );

            parameterPairs.Add( new SystemParameterPair( "Automatic Diesel To Electric Delay",
                this.AutomaticDieselToElectricDelay, parameters.AutomaticDieselToElectricDelay ) );

            parameterPairs.Add( new SystemParameterPair( "Update Outputs Give Up Time",
                this.UpdateOutputsGiveUpTime, parameters.UpdateOutputsGiveUpTime ) );

            parameterPairs.Add( new SystemParameterPair( "At Speed Jet Shaft RPM Threshold",
                this.AtSpeedJetShaftRPMThreshold, parameters.AtSpeedJetShaftRPMThreshold ) );

            parameterPairs.Add( new SystemParameterPair( "At Speed Throttle Threshold",
                this.AtSpeedThrottleThreshold, parameters.AtSpeedThrottleThreshold ) );

            parameterPairs.Add( new SystemParameterPair( "Generation Power Control Is Fitted", this.GenerationPowerControlIsFitted, parameters.GenerationPowerControlIsFitted ) );

            // PENDING - Pair Power curves?

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            // There are multiple RPM defaults - which should all match - but we only use one here
            _defaultRPM = (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "HybridPropulsion", "MaximumElectricOnlyRPM" );
            if ( !_defaultRPM.Equals( (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "HybridPropulsion", "MaximumDieselOnlyRPM" ) ) ||
                !_defaultRPM.Equals( (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "HybridPropulsion", "IdleElectricRPM" ) ) ||
                !_defaultRPM.Equals( (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "HybridPropulsion", "MinimumAutomaticDieselRPM" ) ) )
            {
                _defaultRPM = new RPM(RPM.Values.Error);
            }

            // There are multiple throttle defaults - which should all match - but we only use one here
            _defaultThrottle = ( PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "HybridPropulsion", "ThrottleForIdenticalDieselAndElectricRPM" );
            if ( !_defaultThrottle.Equals( (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "HybridPropulsion", "TransitionAtSpeedThrottleThreshold" ) ) )
            {
                _defaultThrottle = new PercentageUnipolar(PercentageUnipolar.Values.Error);
            }

            _defaultAutomaticEngineStartGiveUpTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "EngineStartStop", "AutomaticEngineStartGiveUpTime" );

            _defaultAutomaticEngineStopDelay = (TimeIntervalUltraHigh)ParameterDefaults.NumericDefault<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( "EngineStartStop", "AutomaticEngineStopDelay" );

            _defaultAutomaticEngineStartStaggerDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "EngineStartStop", "AutomaticEngineStartStaggerDelay" );

            _defaultAutomaticEngineStartRampDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "EngineStartStop", "AutomaticEngineStartRampDelay" );

            _defaultAutomaticEngineStartRampTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "EngineStartStop", "AutomaticEngineStartRampTime" );

            _defaultRequireFirstEngineStartByOperator = ParameterDefaults.BooleanDefault( "EngineStartStop", "RequireFirstEngineStartByOperator" );

            // There are multiple delay defaults - which should all match - but we only use one here
            _defaultDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "PropulsionLineControl", "ZeroThrustElectricStopDelay" );
            if ( !_defaultDelay.Equals( (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "HybridPropulsion", "AutomaticDieselToElectricDelay" ) ) ||
                !_defaultDelay.Equals( (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "HybridPropulsion", "TransitionUpdateOutputsGiveUpTime" ) ) )
            {
                _defaultDelay = new TimeInterval( TimeInterval.Values.Error );
            }
        }
    }
}
