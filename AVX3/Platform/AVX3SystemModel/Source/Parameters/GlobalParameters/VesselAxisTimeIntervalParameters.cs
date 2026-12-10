using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselAxisTimeIntervalParameters
    {
        private const bool _Trace = true;

        private TimeInterval _defaultSurge = new TimeInterval( TimeInterval.Values.NotFitted );
        private TimeInterval _defaultSway = new TimeInterval( TimeInterval.Values.NotFitted );
        private TimeInterval _defaultYaw = new TimeInterval( TimeInterval.Values.NotFitted );

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselAxisTimeIntervalParameters()
        {
            SetDefaultValues();
            this.Surge = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSurge );
            this.Sway = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSway );
            this.Yaw = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultYaw );
        }

        public VesselAxisTimeIntervalParameters( string parameterType )
        {
            SetDefaultValues( parameterType );
            this.Surge = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSurge );
            this.Sway = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSway );
            this.Yaw = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultYaw );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Surge" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> Surge { get; set; }

        [XmlElement( "Sway" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> Sway { get; set; }

        [XmlElement( "Yaw" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> Yaw { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Surge.IsNumericTypeDefault )
            {
                this.Surge.AssignDefaultValue( _defaultSurge );
            }
            if ( this.Sway.IsNumericTypeDefault )
            {
                this.Sway.AssignDefaultValue( _defaultSway );
            }
            if ( this.Yaw.IsNumericTypeDefault )
            {
                this.Yaw.AssignDefaultValue( _defaultYaw );
            }
        }

        public void SetDefaultValues( string parameterType="No parameter type received" )
        {
            if ( parameterType == "VesselSetPoint" )
            {
                _defaultSurge = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "VesselSetPointSurgeFilterTimeConstant" );

                _defaultSway = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "VesselSetPointSwayFilterTimeConstant" );

                _defaultYaw = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "VesselSetPointYawFilterTimeConstant" );
            }
            else if ( parameterType == "VesselVelocity" )
            {
                _defaultSurge = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "VesselVelocitySurgeFilterTimeConstant" );

                _defaultSway = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "VesselVelocitySwayFilterTimeConstant" );

                _defaultYaw = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "VesselVelocityYawFilterTimeConstant" );
            }
            else if ( parameterType == "ThreeAxisInput" )
            {
                _defaultSurge = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "ThreeAxisInputSurgeFilterTimeConstant" );

                _defaultSway = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "ThreeAxisInputSwayFilterTimeConstant" );

                _defaultYaw = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "ThreeAxisInputYawFilterTimeConstant" );
            }
            else if ( parameterType == "StandardInput" )
            {
                _defaultSurge = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "StandardInputSurgeFilterTimeConstant" );

                _defaultSway = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "StandardInputSwayFilterTimeConstant" );

                _defaultYaw = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", "StandardInputYawFilterTimeConstant" );
            }
            else
            {
                // Unknown parameter type - This is an error - set defaults to error
                _defaultSurge = new TimeInterval( TimeInterval.Values.NotFitted );
                _defaultSway = new TimeInterval( TimeInterval.Values.NotFitted );
                _defaultYaw = new TimeInterval( TimeInterval.Values.NotFitted );
            }
        }
    }
}

