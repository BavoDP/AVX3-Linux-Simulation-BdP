using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class DelayParameters
    {
        private const bool _Trace = true;

        private TimeInterval _defaultRoll = new TimeInterval(TimeInterval.Values.Error);
        private TimeInterval _defaultPitch = new TimeInterval( TimeInterval.Values.Error );
        private TimeInterval _defaultYaw = new TimeInterval( TimeInterval.Values.Error );

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DelayParameters()
        {
            this.SetDefaultValues();
            this.Roll = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultRoll );
            this.Pitch = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultPitch );
            this.Yaw = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultYaw );
        }

        public DelayParameters( string delayType )
        {
            this.SetDefaultValues( delayType );
            this.Roll = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultRoll );
            this.Pitch = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultPitch );
            this.Yaw = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultYaw );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Roll" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> Roll { get; set; }

        [XmlElement( "Pitch" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> Pitch { get; set; }

        [XmlElement( "Yaw" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> Yaw { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters( string delayType )
        {
            this.SetDefaultValues( delayType );
            if ( this.Roll.IsNumericTypeDefault )
            {
                this.Roll.AssignDefaultValue( _defaultRoll );
            }
            if ( this.Pitch.IsNumericTypeDefault )
            {
                this.Pitch.AssignDefaultValue( _defaultPitch );
            }
            if ( this.Yaw.IsNumericTypeDefault )
            {
                this.Yaw.AssignDefaultValue( _defaultYaw );
            }
        }

        public void SetDefaultValues( string delayType="No delay type received" )
        {
            if ( delayType == "Delay" )
            {
                _defaultRoll = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "RollDelay" );

                _defaultPitch = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "PitchDelay" );

                _defaultYaw = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "YawDelay" );
            }
            else if ( delayType == "VelocityDelay" )
            {
                _defaultRoll = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "RollVelocityDelay" );

                _defaultPitch = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "PitchVelocityDelay" );

                _defaultYaw = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControllerInterface", "YawVelocityDelay" );
            }
            else
            {
                // Unknown delay type - This is an error - set defaults to error
                _defaultRoll = new TimeInterval( TimeInterval.Values.Error );
                _defaultPitch = new TimeInterval( TimeInterval.Values.Error );
                _defaultYaw = new TimeInterval( TimeInterval.Values.Error );
            }
        }
    }
}
