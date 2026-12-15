using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class MaximumSurgeVelocityParameters
    {
        private const bool _Trace = true;

        private static Velocity _defaultAhead;
        private static Velocity _defaultAstern;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public MaximumSurgeVelocityParameters( )
        {
            SetDefaultValues();
            this.Ahead = new NumericDataValue<Velocity, Velocity.Values>( _defaultAhead );
            this.Astern = new NumericDataValue<Velocity, Velocity.Values>( _defaultAstern );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Ahead" )]
        public NumericDataValue<Velocity, Velocity.Values> Ahead { get; set; }

        [XmlElement( "Astern" )]
        public NumericDataValue<Velocity, Velocity.Values> Astern { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters( )
        {
            if ( this.Ahead.IsNumericTypeDefault )
            {
                this.Ahead.AssignDefaultValue( _defaultAhead );
            }
            if ( this.Astern.IsNumericTypeDefault )
            {
                this.Astern.AssignDefaultValue( _defaultAstern );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultAhead = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "AdvancedControl", "MaximumSurgeAheadVelocity" );

            _defaultAstern = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "AdvancedControl", "MaximumSurgeAsternVelocity" );
        }
    }
}
