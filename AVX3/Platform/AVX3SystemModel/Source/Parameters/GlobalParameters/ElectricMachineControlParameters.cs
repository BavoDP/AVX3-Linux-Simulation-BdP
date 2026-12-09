using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Add to PG parameters
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class ElectricMachineControlParameters
    {
        private const bool _Trace = true;

        private static TimeIntervalUltraHigh _defaultModeChangeWaitTime;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ElectricMachineControlParameters()
        {
            SetDefaultValues();
            this.ModeChangeWaitTime = new NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( _defaultModeChangeWaitTime );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "ModeChangeWaitTime" )]
        public NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values> ModeChangeWaitTime { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.ModeChangeWaitTime.IsNumericTypeDefault )
            {
                this.ModeChangeWaitTime.AssignDefaultValue( _defaultModeChangeWaitTime );
            }
        }

        public List<SystemParameterPair> PairWith( ElectricMachineControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Mode Change Wait Time", this.ModeChangeWaitTime, parameters.ModeChangeWaitTime, "ElectricMachine" ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultModeChangeWaitTime = (TimeIntervalUltraHigh)ParameterDefaults.NumericDefault<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( "ElectricalSystemInterface", "ElectricMachineModeChangeWaitTime" );
        }
    }
}