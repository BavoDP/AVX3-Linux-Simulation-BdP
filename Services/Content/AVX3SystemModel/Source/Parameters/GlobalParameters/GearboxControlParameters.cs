using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class GearboxControlParameters
    {
        private const bool _Trace = true;

        private static TimeInterval _defaultGearChangeWaitTime;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GearboxControlParameters()
        {
            SetDefaultValues();
            this.GearChangeWaitTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultGearChangeWaitTime );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "GearChangeWaitTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> GearChangeWaitTime { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.GearChangeWaitTime.IsNumericTypeDefault )
            {
                this.GearChangeWaitTime.AssignDefaultValue( _defaultGearChangeWaitTime );
            }
        }

        public List<SystemParameterPair> PairWith( GearboxControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Gear Change Wait Time", this.GearChangeWaitTime, parameters.GearChangeWaitTime, "Gearbox" ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultGearChangeWaitTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "GearboxControl", "GearChangeWaitTime" );
        }
    }
}