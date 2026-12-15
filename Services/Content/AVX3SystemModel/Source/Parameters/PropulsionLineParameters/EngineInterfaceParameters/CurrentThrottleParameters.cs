using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class CurrentThrottleParameters
    {
        private const bool _Trace = true;

        private static CurrentUltraLow _defaultMinimumCurrent;
        private static CurrentUltraLow _defaultMaximumCurrent;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public CurrentThrottleParameters()
        {
            SetDefaultValues();
            this.MinimumCurrent = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultMinimumCurrent );
            this.MaximumCurrent = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultMaximumCurrent );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MinimumCurrent" )]
        public NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values> MinimumCurrent { get; set; }

        [XmlElement( "MaximumCurrent" )]
        public NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values> MaximumCurrent { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.MinimumCurrent.IsNumericTypeDefault )
            {
                this.MinimumCurrent.AssignDefaultValue( _defaultMinimumCurrent );
            }

            if ( this.MaximumCurrent.IsNumericTypeDefault )
            {
                this.MaximumCurrent.AssignDefaultValue( _defaultMaximumCurrent );
            }
        }

        public List<SystemParameterPair> PairWith( CurrentThrottleParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Maximum", this.MaximumCurrent, parameters.MaximumCurrent, "Current Controlled Throttle" ) );
            parameterPairs.Add( new SystemParameterPair( "Minimum", this.MinimumCurrent, parameters.MinimumCurrent ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultMinimumCurrent = (CurrentUltraLow)ParameterDefaults.NumericDefault<CurrentUltraLow, CurrentUltraLow.Values>( "ThrottleInterface", "CurrentMinimum" );

            _defaultMaximumCurrent = (CurrentUltraLow)ParameterDefaults.NumericDefault<CurrentUltraLow, CurrentUltraLow.Values>( "ThrottleInterface", "CurrentMaximum" );
        }
    }
}
