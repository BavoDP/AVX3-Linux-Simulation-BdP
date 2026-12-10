using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class ThreeAxisControlParameters
    {
        private const bool _Trace = true;

        private static PercentageShort _defaultInitialMaximumSwayThrottle;
        private static PercentageShort _defaultInitialMaximumAheadThrottle;
        private static PercentageShort _defaultInitialMaximumAsternThrottle;
        private static PercentageShort _defaultInitialMaximumYawThrottle;
        private static AngleDegrees _defaultInitialSwayHeadingCompensation;
        private static PercentageShort _defaultInitialSwaySurgeCompensation;
        private static PercentageShort _defaultFullAheadDemand;
        private static SignalBipolar _defaultZeroInputDeadband;
        private static PercentageShort _defaultInitialMaximumThrottle;
        private static PercentageShort _defaultIdleThrottleMaximum;
        private static PercentageShort _defaultFullThrottleMinimum;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ThreeAxisControlParameters()
        {
            SetDefaultValues();
            this.InitialMaximumAheadThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultInitialMaximumAheadThrottle );
            this.InitialMaximumAsternThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultInitialMaximumAsternThrottle );
            this.InitialMaximumSwayThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultInitialMaximumSwayThrottle );
            this.InitialMaximumYawThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultInitialMaximumYawThrottle );
            this.InitialSwayHeadingCompensation = new NumericDataValue<AngleDegrees, AngleDegrees.Values>( _defaultInitialSwayHeadingCompensation );
            this.InitialSwaySurgeCompensation = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultInitialSwaySurgeCompensation );
            this.FullAheadDemand = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultFullAheadDemand );
            this.ZeroInputDeadband = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( _defaultZeroInputDeadband );
            this.InitialMaximumThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultInitialMaximumThrottle );
            this.IdleThrottleMaximum = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultIdleThrottleMaximum );
            this.FullThrottleMinimum = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultFullThrottleMinimum );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "InitialMaximumSwayThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> InitialMaximumSwayThrottle { get; set; }

        [XmlElement( "InitialMaximumAheadThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> InitialMaximumAheadThrottle { get; set; }

        [XmlElement( "InitialMaximumAsternThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> InitialMaximumAsternThrottle { get; set; }

        [XmlElement( "InitialMaximumYawThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> InitialMaximumYawThrottle { get; set; }

        [XmlElement( "InitialSwayHeadingCompensation" )]
        public NumericDataValue<AngleDegrees, AngleDegrees.Values> InitialSwayHeadingCompensation { get; set; }

        [XmlElement( "InitialSwaySurgeCompensation" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> InitialSwaySurgeCompensation { get; set; }

        [XmlElement( "FullAheadDemand" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> FullAheadDemand { get; set; }

        [XmlElement( "ZeroInputDeadband" )]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> ZeroInputDeadband { get; set; }

        [XmlElement( "InitialMaximumThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> InitialMaximumThrottle { get; set; }

        [XmlElement( "IdleThrottleMaximum" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> IdleThrottleMaximum { get; set; }

        [XmlElement( "FullThrottleMinimum" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> FullThrottleMinimum { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.InitialMaximumSwayThrottle.IsNumericTypeDefault )
            {
                this.InitialMaximumSwayThrottle.AssignDefaultValue( _defaultInitialMaximumSwayThrottle );
            }

            if ( this.InitialMaximumAheadThrottle.IsNumericTypeDefault )
            {
                this.InitialMaximumAheadThrottle.AssignDefaultValue( _defaultInitialMaximumAheadThrottle );
            }

            if ( this.InitialMaximumAsternThrottle.IsNumericTypeDefault )
            {
                this.InitialMaximumAsternThrottle.AssignDefaultValue( _defaultInitialMaximumAsternThrottle );
            }

            if ( this.InitialMaximumYawThrottle.IsNumericTypeDefault )
            {
                this.InitialMaximumYawThrottle.AssignDefaultValue( _defaultInitialMaximumYawThrottle );
            }

            if ( this.InitialSwayHeadingCompensation.IsNumericTypeDefault )
            {
                this.InitialSwayHeadingCompensation.AssignDefaultValue( _defaultInitialSwayHeadingCompensation );
            }

            if ( this.InitialSwaySurgeCompensation.IsNumericTypeDefault )
            {
                this.InitialSwaySurgeCompensation.AssignDefaultValue( _defaultInitialSwaySurgeCompensation );
            }

            if ( this.FullAheadDemand.IsNumericTypeDefault )
            {
                this.FullAheadDemand.AssignDefaultValue( _defaultFullAheadDemand );
            }

            if ( this.ZeroInputDeadband.IsNumericTypeDefault )
            {
                this.ZeroInputDeadband.AssignDefaultValue( _defaultZeroInputDeadband );
            }

            if ( this.InitialMaximumThrottle.IsNumericTypeDefault )
            {
                this.InitialMaximumThrottle.AssignDefaultValue( _defaultInitialMaximumThrottle );
            }

            if ( this.IdleThrottleMaximum.IsNumericTypeDefault )
            {
                this.IdleThrottleMaximum.AssignDefaultValue( _defaultIdleThrottleMaximum );
            }

            if ( this.FullThrottleMinimum.IsNumericTypeDefault )
            {
                this.FullThrottleMinimum.AssignDefaultValue( _defaultFullThrottleMinimum );
            }
        }

        public List<SystemParameterPair> PairWith( ThreeAxisControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Max Ahead Throttle", this.InitialMaximumAheadThrottle, parameters.InitialMaximumAheadThrottle, "3-Axis Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Max Astern Throttle", this.InitialMaximumAsternThrottle, parameters.InitialMaximumAsternThrottle ) );
            parameterPairs.Add( new SystemParameterPair( "Max Sway Throttle", this.InitialMaximumSwayThrottle, parameters.InitialMaximumSwayThrottle ) );
            parameterPairs.Add( new SystemParameterPair( "Max Yaw Throttle", this.InitialMaximumYawThrottle, parameters.InitialMaximumYawThrottle ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Heading Compensation", this.InitialSwayHeadingCompensation, parameters.InitialSwayHeadingCompensation ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Surge Compenstation", this.InitialSwaySurgeCompensation, parameters.InitialSwaySurgeCompensation ) );
            parameterPairs.Add( new SystemParameterPair( "Full Ahead Demand", this.FullAheadDemand, parameters.FullAheadDemand ) );
            parameterPairs.Add( new SystemParameterPair( "Zero Input Deadband", this.ZeroInputDeadband, parameters.ZeroInputDeadband ) );
            parameterPairs.Add( new SystemParameterPair( "Max Throttle", this.InitialMaximumThrottle, parameters.InitialMaximumThrottle ) );
            parameterPairs.Add( new SystemParameterPair( "Idle Throttle Max", this.IdleThrottleMaximum, parameters.IdleThrottleMaximum ) );
            parameterPairs.Add( new SystemParameterPair( "Full Throttle Min", this.FullThrottleMinimum, parameters.FullThrottleMinimum ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultInitialMaximumSwayThrottle = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "MaximumSwayThrottle" );

            _defaultInitialMaximumAheadThrottle = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "MaximumAheadThrottle" );

            _defaultInitialMaximumAsternThrottle = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "MaximumAsternThrottle" );

            _defaultInitialMaximumYawThrottle = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "MaximumYawThrottle" );

            _defaultInitialSwayHeadingCompensation = (AngleDegrees)ParameterDefaults.NumericDefault<AngleDegrees, AngleDegrees.Values>( "ThreeAxisControl", "SwayHeadingCompensation" );

            _defaultInitialSwaySurgeCompensation = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "SwaySurgeCompensation" );

            _defaultFullAheadDemand = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "FullAheadDemand" );

            _defaultZeroInputDeadband = (SignalBipolar)ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "ThreeAxisInput", "ZeroInputDeadband" );

            _defaultInitialMaximumThrottle = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "MaximumThrottle" );

            _defaultIdleThrottleMaximum = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "IdleThrottleMaximum" );

            _defaultFullThrottleMinimum = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "ThreeAxisControl", "FullThrottleMinimum" );
        }
    }
}