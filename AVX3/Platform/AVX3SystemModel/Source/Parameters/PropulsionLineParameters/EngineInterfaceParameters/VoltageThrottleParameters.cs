using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class VoltageThrottleParameters
    {
        private const bool _Trace = true;

        private static Voltage _defaultMinimumVoltage;
        private static Voltage _defaultMaximumVoltage;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VoltageThrottleParameters()
        {
            SetDefaultValues();
            this.MinimumVoltage = new NumericDataValue<Voltage, Voltage.Values>( _defaultMinimumVoltage );
            this.MaximumVoltage = new NumericDataValue<Voltage, Voltage.Values>( _defaultMaximumVoltage );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MinimumVoltage" )]
        public NumericDataValue<Voltage, Voltage.Values> MinimumVoltage { get; set; }

        [XmlElement( "MaximumVoltage" )]
        public NumericDataValue<Voltage, Voltage.Values> MaximumVoltage { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.MinimumVoltage.IsNumericTypeDefault )
            {
                this.MinimumVoltage.AssignDefaultValue( _defaultMinimumVoltage );
            }

            if ( this.MaximumVoltage.IsNumericTypeDefault )
            {
                this.MaximumVoltage.AssignDefaultValue( _defaultMaximumVoltage );
            }
        }

        public List<SystemParameterPair> PairWith( VoltageThrottleParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Maximum", this.MaximumVoltage, parameters.MaximumVoltage, "Voltage Controlled Throttle" ) );
            parameterPairs.Add( new SystemParameterPair( "Minimum", this.MinimumVoltage, parameters.MinimumVoltage ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultMinimumVoltage = (Voltage)ParameterDefaults.NumericDefault<Voltage, Voltage.Values>( "ThrottleInterface", "VoltageMinimum" );

            _defaultMaximumVoltage = (Voltage)ParameterDefaults.NumericDefault<Voltage, Voltage.Values>( "ThrottleInterface", "VoltageMaximum" );
        }
    }
}
