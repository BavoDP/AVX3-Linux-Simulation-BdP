using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class EmergencyDisengageParameters
    {
        private const bool _Trace = true;

        private static TimeInterval _defaultNeutralDelay;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EmergencyDisengageParameters()
        {
            SetDefaultValues();
            this.NeutralDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultNeutralDelay );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "NeutralDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> NeutralDelay { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.NeutralDelay.IsNumericTypeDefault )
            {
                this.NeutralDelay.AssignDefaultValue( _defaultNeutralDelay );
            }
        }

        public List<SystemParameterPair> PairWith( EmergencyDisengageParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Neutral Delay", this.NeutralDelay, parameters.NeutralDelay, "Emergency Disengage" ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultNeutralDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "EmergencyDisengage", "NeutralDelay" );
        }
    }
}
