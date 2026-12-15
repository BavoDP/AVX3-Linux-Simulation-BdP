using HamJet.Models.Support;
using System;
using System.Collections.Generic;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AHReferenceParameters
    {
        private const bool _Trace = true;

        private static FrequencyHigh _defaultBaudRate;
        private static TimeInterval _defaultLatitudeDelay;
        private static TimeInterval _defaultLongitudeDelay;
        private static TimeInterval _defaultNorthVelocityDelay;
        private static TimeInterval _defaultEastVelocityDelay;
        private static TimeInterval _defaultRollFilterTimeConstant;
        private static TimeInterval _defaultPitchFilterTimeConstant;
        private static TimeInterval _defaultRollVelocityFilterTimeConstant;
        private static TimeInterval _defaultPitchVelocityFilterTimeConstant;
        private static TimeInterval _defaultNorthVelocityFilterTimeConstant;
        private static TimeInterval _defaultEastVelocityFilterTimeConstant;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AHReferenceParameters( )
        {
            SetDefaultValues();
            this.Index = UInt32.MaxValue;
            this.AHReferenceOrientation = new AHReferenceOrientationParameters();
            this.GPSBaudRate = new NumericDataValue<FrequencyHigh, FrequencyHigh.Values>( _defaultBaudRate );
            this.LatitudeDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultLatitudeDelay );
            this.LongitudeDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultLongitudeDelay );
            this.Delay = new DelayParameters("Delay");
            this.VelocityDelay = new DelayParameters("VelocityDelay");
            this.NorthVelocityDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultNorthVelocityDelay );
            this.EastVelocityDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultEastVelocityDelay );
            this.RollFilterTimeConstant = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultRollFilterTimeConstant );
            this.PitchFilterTimeConstant = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultPitchFilterTimeConstant );
            this.RollVelocityFilterTimeConstant = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultRollVelocityFilterTimeConstant );
            this.PitchVelocityFilterTimeConstant = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultPitchVelocityFilterTimeConstant );
            this.NorthVelocityFilterTimeConstant = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultNorthVelocityFilterTimeConstant );
            this.EastVelocityFilterTimeConstant = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultEastVelocityFilterTimeConstant );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "AHReferenceOrientation" )]
        public AHReferenceOrientationParameters AHReferenceOrientation { get; set; }

        [XmlIgnore]
        public Quaternion Quaternion => ( new Quaternion( AHReferenceOrientation.Qw.Value,
                                                          AHReferenceOrientation.Qx.Value,
                                                          AHReferenceOrientation.Qy.Value,
                                                          AHReferenceOrientation.Qz.Value ) );

        [XmlElement( "GPSBaudRate" )]
        public NumericDataValue<FrequencyHigh, FrequencyHigh.Values> GPSBaudRate { get; set; }

        [XmlElement( "LatitudeDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> LatitudeDelay { get; set; }

        [XmlElement( "LongitudeDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> LongitudeDelay { get; set; }

        [XmlElement( "Delay" )]
        public DelayParameters Delay { get; set; }

        [XmlElement( "VelocityDelay" )]
        public DelayParameters VelocityDelay { get; set; }

        [XmlElement( "NorthVelocityDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> NorthVelocityDelay { get; set; }

        [XmlElement( "EastVelocityDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> EastVelocityDelay { get; set; }

        [XmlElement( "RollFilterTimeConstant" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> RollFilterTimeConstant { get; set; }

        [XmlElement( "PitchFilterTimeConstant" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> PitchFilterTimeConstant { get; set; }

        [XmlElement( "RollVelocityFilterTimeConstant" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> RollVelocityFilterTimeConstant { get; set; }

        [XmlElement( "PitchVelocityFilterTimeConstant" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> PitchVelocityFilterTimeConstant { get; set; }

        [XmlElement( "NorthVelocityFilterTimeConstant" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> NorthVelocityFilterTimeConstant { get; set; }

        [XmlElement( "EastVelocityFilterTimeConstant" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> EastVelocityFilterTimeConstant { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters( )
        {
            this.AHReferenceOrientation.UpdateDefaultedParameters();

            if ( this.GPSBaudRate.IsNumericTypeDefault )
            {
                this.GPSBaudRate.AssignDefaultValue( _defaultBaudRate );
            }
            if ( this.LatitudeDelay.IsNumericTypeDefault )
            {
                this.LatitudeDelay.AssignDefaultValue( _defaultLatitudeDelay );
            }
            if ( this.LongitudeDelay.IsNumericTypeDefault )
            {
                this.LongitudeDelay.AssignDefaultValue( _defaultLongitudeDelay );
            }

            this.Delay.UpdateDefaultedParameters( "Delay" );
            this.VelocityDelay.UpdateDefaultedParameters( "VelocityDelay" );

            if ( this.NorthVelocityDelay.IsNumericTypeDefault )
            {
                this.NorthVelocityDelay.AssignDefaultValue( _defaultNorthVelocityDelay );
            }
            if ( this.EastVelocityDelay.IsNumericTypeDefault )
            {
                this.EastVelocityDelay.AssignDefaultValue( _defaultEastVelocityDelay );
            }
            if ( this.RollFilterTimeConstant.IsNumericTypeDefault )
            {
                this.RollFilterTimeConstant.AssignDefaultValue( _defaultRollFilterTimeConstant );
            }
            if ( this.PitchFilterTimeConstant.IsNumericTypeDefault )
            {
                this.PitchFilterTimeConstant.AssignDefaultValue( _defaultPitchFilterTimeConstant );
            }
            if ( this.RollVelocityFilterTimeConstant.IsNumericTypeDefault )
            {
                this.RollVelocityFilterTimeConstant.AssignDefaultValue( _defaultRollVelocityFilterTimeConstant );
            }
            if ( this.PitchVelocityFilterTimeConstant.IsNumericTypeDefault )
            {
                this.PitchVelocityFilterTimeConstant.AssignDefaultValue( _defaultPitchVelocityFilterTimeConstant );
            }
            if ( this.NorthVelocityFilterTimeConstant.IsNumericTypeDefault )
            {
                this.NorthVelocityFilterTimeConstant.AssignDefaultValue( _defaultNorthVelocityFilterTimeConstant );
            }
            if ( this.EastVelocityFilterTimeConstant.IsNumericTypeDefault )
            {
                this.EastVelocityFilterTimeConstant.AssignDefaultValue( _defaultEastVelocityFilterTimeConstant );
            }
        }

        public List<SystemParameterPair> PairWith( AHReferenceParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.AddRange( this.AHReferenceOrientation.PairWith( parameters.AHReferenceOrientation ) );

            parameterPairs.Add( new SystemParameterPair( "GPS Baud Rate", this.GPSBaudRate, parameters.GPSBaudRate ) );
            parameterPairs.Add( new SystemParameterPair( "Latitude Delay", this.LatitudeDelay, parameters.LatitudeDelay ) );
            parameterPairs.Add( new SystemParameterPair( "Longitude Delay", this.LongitudeDelay, parameters.LongitudeDelay ) );
            parameterPairs.Add( new SystemParameterPair( "Roll", this.Delay.Roll, parameters.Delay.Roll, "Delay" ) );
            parameterPairs.Add( new SystemParameterPair( "Pitch", this.Delay.Pitch, parameters.Delay.Pitch ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw", this.Delay.Yaw, parameters.Delay.Yaw ) );
            parameterPairs.Add( new SystemParameterPair( "Roll", this.VelocityDelay.Roll, parameters.VelocityDelay.Roll, "Velocity Delay" ) );
            parameterPairs.Add( new SystemParameterPair( "Pitch", this.VelocityDelay.Pitch, parameters.VelocityDelay.Pitch ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw", this.VelocityDelay.Yaw, parameters.VelocityDelay.Yaw ) );
            parameterPairs.Add( new SystemParameterPair( "North Velocity Delay", this.NorthVelocityDelay, parameters.NorthVelocityDelay ) );
            parameterPairs.Add( new SystemParameterPair( "East Velocity Delay", this.EastVelocityDelay, parameters.EastVelocityDelay ) );
            parameterPairs.Add( new SystemParameterPair( "Roll Filter Time Constant", this.RollFilterTimeConstant, parameters.RollFilterTimeConstant ) );
            parameterPairs.Add( new SystemParameterPair( "Pitch Filter Time Constant", this.PitchFilterTimeConstant, parameters.PitchFilterTimeConstant ) );
            parameterPairs.Add( new SystemParameterPair( "Roll Velocity Filter Time Constant", this.RollVelocityFilterTimeConstant, parameters.RollVelocityFilterTimeConstant ) );
            parameterPairs.Add( new SystemParameterPair( "Pitch Velocity Filter Time Constant", this.PitchVelocityFilterTimeConstant, parameters.PitchVelocityFilterTimeConstant ) );
            parameterPairs.Add( new SystemParameterPair( "North Velocity Filter Time Constant", this.NorthVelocityFilterTimeConstant, parameters.NorthVelocityFilterTimeConstant ) );
            parameterPairs.Add( new SystemParameterPair( "East Velocity Filter Time Constant", this.EastVelocityFilterTimeConstant, parameters.EastVelocityFilterTimeConstant ) );
            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultBaudRate = (FrequencyHigh)ParameterDefaults.NumericDefault<FrequencyHigh, FrequencyHigh.Values>( "AdvancedControllerInterface", "GPSBaudRate" );

            _defaultLatitudeDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "LatitudeDelay" );

            _defaultLongitudeDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "LongitudeDelay" );

            _defaultNorthVelocityDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "NorthVelocityDelay" );

            _defaultEastVelocityDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "EastVelocityDelay" );

            _defaultRollFilterTimeConstant = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "RollFilterTimeConstant" );

            _defaultPitchFilterTimeConstant = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "PitchFilterTimeConstant" );

            _defaultRollVelocityFilterTimeConstant = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "RollVelocityFilterTimeConstant" );

            _defaultPitchVelocityFilterTimeConstant = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "PitchVelocityFilterTimeConstant" );

            _defaultNorthVelocityFilterTimeConstant = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "NorthVelocityFilterTimeConstant" );

            _defaultEastVelocityFilterTimeConstant = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "EastVelocityFilterTimeConstant" );
        }
    }
}
