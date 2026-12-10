using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class JetAxisPositionControlParameters
    {
        private const bool _Trace = true;

        private static Gain _defaultKp;
        private static Gain _defaultKd;
        private static ValidatedUInt8 _defaultN;
        private static Current _defaultIMax;
        private static Current _defaultIThreshold;
        private static Current _defaultISlewLimit;
        private static PercentageLowShort _defaultErrorThreshold;
        private static PercentageShort _defaultOpenLoopCurrent;
        private static TimeInterval _defaultOpenLoopPulseTime;
        private static TimeIntervalShort _defaultGiveUpOnUnachievedPositionTime;
        private static Discrete _defaultSolenoidPolarityInversion;
        private static Discrete _defaultPositionSensorPolarityInversion;
        private static TimeIntervalLowShort _defaultStuckTimeout;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetAxisPositionControlParameters()
        {
            SetDefaultValues();
            this.Kp = new NumericDataValue<Gain, Gain.Values>( _defaultKp );
            this.Kd = new NumericDataValue<Gain, Gain.Values>( _defaultKd );
            this.N = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _defaultN );
            this.IMax = new NumericDataValue<Current, Current.Values>( _defaultIMax );
            this.IThreshold = new NumericDataValue<Current, Current.Values>( _defaultIThreshold );
            this.ISlewLimit = new NumericDataValue<Current, Current.Values>( _defaultISlewLimit );
            this.ErrorThreshold = new NumericDataValue<PercentageLowShort, PercentageLowShort.Values>( _defaultErrorThreshold );
            this.OpenLoopCurrent = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultOpenLoopCurrent );
            this.OpenLoopPulseTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultOpenLoopPulseTime );
            this.GiveUpOnUnachievedPositionTime = new NumericDataValue<TimeIntervalShort, TimeIntervalShort.Values>( _defaultGiveUpOnUnachievedPositionTime );
            this.SolenoidPolarityInversion = new EnumDataValue<Discrete>( _defaultSolenoidPolarityInversion );
            this.PositionSensorPolarityInversion = new EnumDataValue<Discrete>( _defaultPositionSensorPolarityInversion );
            this.StuckTimeout = new NumericDataValue<TimeIntervalLowShort, TimeIntervalLowShort.Values>( _defaultStuckTimeout );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Kp" )]
        public NumericDataValue<Gain, Gain.Values> Kp { get; set; }

        [XmlElement( "Kd" )]
        public NumericDataValue<Gain, Gain.Values> Kd { get; set; }

        [XmlElement( "N" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> N { get; set; }

        [XmlElement( "IMax" )]
        public NumericDataValue<Current, Current.Values> IMax { get; set; }

        [XmlElement( "IThreshold" )]
        public NumericDataValue<Current, Current.Values> IThreshold { get; set; }

        [XmlElement( "ISlewLimit" )]
        public NumericDataValue<Current, Current.Values> ISlewLimit { get; set; }

        [XmlElement("ErrorThreshold")]
        public NumericDataValue<PercentageLowShort, PercentageLowShort.Values> ErrorThreshold { get; set; }

        [XmlElement( "OpenLoopCurrent" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> OpenLoopCurrent { get; set; }

        [XmlElement( "OpenLoopPulseTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> OpenLoopPulseTime { get; set; }

        [XmlElement( "GiveUpOnUnachievedPositionTime" )]
        public NumericDataValue<TimeIntervalShort, TimeIntervalShort.Values> GiveUpOnUnachievedPositionTime { get; set; }

        [XmlElement( "SolenoidPolarityInversion" )]
        public EnumDataValue<Discrete> SolenoidPolarityInversion { get; set; }

        [XmlElement( "PositionSensorPolarityInversion" )]
        public EnumDataValue<Discrete> PositionSensorPolarityInversion { get; set; }

        [XmlElement( "StuckTimeout" )]
        public NumericDataValue<TimeIntervalLowShort, TimeIntervalLowShort.Values> StuckTimeout { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Kp.IsNumericTypeDefault )
            {
                this.Kp.AssignDefaultValue( _defaultKp );
            }

            if ( this.Kd.IsNumericTypeDefault )
            {
                this.Kd.AssignDefaultValue( _defaultKd );
            }

            if ( this.N.IsNumericTypeDefault )
            {
                this.N.AssignDefaultValue( _defaultN );
            }

            if ( this.IMax.IsNumericTypeDefault )
            {
                this.IMax.AssignDefaultValue( _defaultIMax );
            }

            if ( this.IThreshold.IsNumericTypeDefault )
            {
                this.IThreshold.AssignDefaultValue( _defaultIThreshold );
            }

            if ( this.ISlewLimit.IsNumericTypeDefault )
            {
                this.ISlewLimit.AssignDefaultValue( _defaultISlewLimit );
            }

            if ( this.ErrorThreshold.IsNumericTypeDefault )
            {
                this.ErrorThreshold.AssignDefaultValue( _defaultErrorThreshold );
            }

            if ( this.OpenLoopCurrent.IsNumericTypeDefault )
            {
                this.OpenLoopCurrent.AssignDefaultValue( _defaultOpenLoopCurrent );
            }

            if ( this.OpenLoopPulseTime.IsNumericTypeDefault )
            {
                this.OpenLoopPulseTime.AssignDefaultValue( _defaultOpenLoopPulseTime );
            }

            if ( this.GiveUpOnUnachievedPositionTime.IsNumericTypeDefault )
            {
                this.GiveUpOnUnachievedPositionTime.AssignDefaultValue( _defaultGiveUpOnUnachievedPositionTime );
            }

            if ( this.SolenoidPolarityInversion.IsEnumDefault )
            {
                this.SolenoidPolarityInversion.AssignDefaultValue( _defaultSolenoidPolarityInversion );
            }

            if ( this.PositionSensorPolarityInversion.IsEnumDefault )
            {
                this.PositionSensorPolarityInversion.AssignDefaultValue( _defaultPositionSensorPolarityInversion );
            }

            if ( this.StuckTimeout.IsNumericTypeDefault )
            {
                this.StuckTimeout.AssignDefaultValue( _defaultStuckTimeout );
            }
        }

        public List<SystemParameterPair> PairWith( JetAxisPositionControlParameters parameters, string axis )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Kp", this.Kp, parameters.Kp, $"{axis} Position Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Kd", this.Kd, parameters.Kd ) );
            parameterPairs.Add( new SystemParameterPair( "N", this.N, parameters.N ) );
            parameterPairs.Add( new SystemParameterPair( "IMax", this.IMax, parameters.IMax ) );
            parameterPairs.Add( new SystemParameterPair( "IThreshold", this.IThreshold, parameters.IThreshold ) );
            parameterPairs.Add( new SystemParameterPair( "ISlewLimit", this.ISlewLimit, parameters.ISlewLimit ) );
            parameterPairs.Add( new SystemParameterPair( "Error Threshold", this.ErrorThreshold, parameters.ErrorThreshold ) );
            parameterPairs.Add( new SystemParameterPair( "Open Loop Current", this.OpenLoopCurrent, parameters.OpenLoopCurrent ) );
            parameterPairs.Add( new SystemParameterPair( "Open Loop Pulse Time", this.OpenLoopPulseTime, parameters.OpenLoopPulseTime ) );
            parameterPairs.Add( new SystemParameterPair( "Give Up On Unachieved Position Time", this.GiveUpOnUnachievedPositionTime, parameters.GiveUpOnUnachievedPositionTime ) );
            parameterPairs.Add( new SystemParameterPair( "Solenoid Polarity Inversion", this.SolenoidPolarityInversion, parameters.SolenoidPolarityInversion ) );
            parameterPairs.Add( new SystemParameterPair( "Position Sensor Polarity Inversion", this.PositionSensorPolarityInversion, parameters.PositionSensorPolarityInversion ) );
            parameterPairs.Add( new SystemParameterPair( "Stuck Timeout", this.StuckTimeout, parameters.StuckTimeout ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultKp = (Gain)ParameterDefaults.NumericDefault<Gain, Gain.Values>( "JetAxisPosition", "PositionKp" );

            _defaultKd = (Gain)ParameterDefaults.NumericDefault<Gain, Gain.Values>( "JetAxisPosition", "PositionKd" );

            _defaultN = (ValidatedUInt8)ParameterDefaults.NumericDefault<ValidatedUInt8, ValidatedUInt8.Values>( "JetAxisPosition", "PositionN" );

            _defaultIMax = (Current)ParameterDefaults.NumericDefault<Current, Current.Values>( "JetAxisPosition", "PositionIMax" );

            _defaultIThreshold = (Current)ParameterDefaults.NumericDefault<Current, Current.Values>( "JetAxisPosition", "PositionIThreshold" );

            _defaultISlewLimit = (Current)ParameterDefaults.NumericDefault<Current, Current.Values>( "JetAxisPosition", "PositionISlewLimit" );

            _defaultErrorThreshold = (PercentageLowShort)ParameterDefaults.NumericDefault<PercentageLowShort, PercentageLowShort.Values>( "JetAxisPosition", "PositionErrorThreshold" );

            _defaultOpenLoopCurrent = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "JetAxisPosition", "OpenLoopCurrent" );

            _defaultOpenLoopPulseTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "JetAxisPosition", "OpenLoopPulseTime" );

            _defaultGiveUpOnUnachievedPositionTime = (TimeIntervalShort)ParameterDefaults.NumericDefault<TimeIntervalShort, TimeIntervalShort.Values>( "JetAxisPosition", "GiveUpOnUnachievedPositionTime" );

            _defaultSolenoidPolarityInversion = ParameterDefaults.EnumDefault<Discrete>( "JetAxisPosition", "SolenoidPolarityInversion" );

            _defaultPositionSensorPolarityInversion = ParameterDefaults.EnumDefault<Discrete>( "JetAxisPosition", "PositionSensorPolarityInversion" );

            _defaultStuckTimeout = (TimeIntervalLowShort)ParameterDefaults.NumericDefault<TimeIntervalLowShort, TimeIntervalLowShort.Values>( "JetAxisPosition", "StuckTimeout" );
        }
    }
}
