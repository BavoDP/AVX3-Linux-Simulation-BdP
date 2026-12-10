using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class ControlRampParameters
    {
        private const bool _Trace = true;

        private static TimeInterval _defaultSteeringRampTime;
        private static TimeInterval _defaultReverseRampTime;
        private static TimeInterval _defaultThrottleRampTime;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ControlRampParameters()
        {
            SetDefaultValues();
            this.SteeringRampTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSteeringRampTime );
            this.ReverseRampTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultReverseRampTime );
            this.ThrottleRampTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultThrottleRampTime );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "SteeringRampTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> SteeringRampTime { get; set; }

        [XmlElement( "ReverseRampTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> ReverseRampTime { get; set; }

        [XmlElement( "ThrottleRampTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> ThrottleRampTime { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.SteeringRampTime.IsNumericTypeDefault )
            {
                this.SteeringRampTime.AssignDefaultValue( _defaultSteeringRampTime );
            }

            if ( this.ReverseRampTime.IsNumericTypeDefault )
            {
                this.ReverseRampTime.AssignDefaultValue( _defaultReverseRampTime );
            }

            if ( this.ThrottleRampTime.IsNumericTypeDefault )
            {
                this.ThrottleRampTime.AssignDefaultValue( _defaultThrottleRampTime );
            }
        }

        public List<SystemParameterPair> PairWith( ControlRampParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Steering", this.SteeringRampTime, parameters.SteeringRampTime, "Ramp Time" ) );
            parameterPairs.Add( new SystemParameterPair( "Reverse", this.ReverseRampTime, parameters.ReverseRampTime ) );
            parameterPairs.Add( new SystemParameterPair( "Throttle", this.ThrottleRampTime, parameters.ThrottleRampTime ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultSteeringRampTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "JetAxisRamp", "SteeringRampTime" );

            _defaultReverseRampTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "JetAxisRamp", "ReverseRampTime" );

            _defaultThrottleRampTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "ThrottleRamp", "ThrottleRampTime" );
        }
    }
}