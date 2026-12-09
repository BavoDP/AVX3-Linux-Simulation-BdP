using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class StationaryLimitParameters
    {
        private const bool _Trace = true;

        private static Velocity _defaultSurge;
        private static Velocity _defaultSway;
        private static AngularVelocity _defaultYaw;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public StationaryLimitParameters( )
        {
            SetDefaultValues();
            this.Surge = new NumericDataValue<Velocity, Velocity.Values>( _defaultSurge );
            this.Sway = new NumericDataValue<Velocity, Velocity.Values>( _defaultSway );
            this.Yaw = new NumericDataValue<AngularVelocity, AngularVelocity.Values>( _defaultYaw );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Surge" )]
        public NumericDataValue<Velocity, Velocity.Values> Surge { get; set; }

        [XmlElement( "Sway" )]
        public NumericDataValue<Velocity, Velocity.Values> Sway { get; set; }

        [XmlElement( "Yaw" )]
        public NumericDataValue<AngularVelocity, AngularVelocity.Values> Yaw { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters( )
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

        private static void SetDefaultValues()
        {
            _defaultSurge = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "VesselControl", "SurgeStationaryLimit" );

            _defaultSway = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "VesselControl", "SwayStationaryLimit" );

            _defaultYaw = (AngularVelocity)ParameterDefaults.NumericDefault<AngularVelocity, AngularVelocity.Values>( "VesselControl", "YawStationaryLimit" );
        }
    }
}
