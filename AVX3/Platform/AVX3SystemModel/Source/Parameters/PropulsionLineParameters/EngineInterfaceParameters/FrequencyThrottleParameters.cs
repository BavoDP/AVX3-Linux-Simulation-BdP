using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class FrequencyThrottleParameters
    {
        private const bool _Trace = true;

        private static Voltage _defaultMaximumVoltage;
        private static Frequency _defaultMinimumFrequency;
        private static Frequency _defaultMaximumFrequency;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FrequencyThrottleParameters()
        {
            SetDefaultValues();
            // Note: MaximumVoltage is actually the operating Voltage of the Frequency signal
            // and should be set to NotFitted for Open Drain behaviour.
            this.MaximumVoltage = new NumericDataValue<Voltage, Voltage.Values>( _defaultMaximumVoltage );
            this.MinimumFrequency = new NumericDataValue<Frequency, Frequency.Values>( _defaultMinimumFrequency );
            this.MaximumFrequency = new NumericDataValue<Frequency, Frequency.Values>( _defaultMaximumFrequency );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumVoltage" )]
        public NumericDataValue<Voltage, Voltage.Values> MaximumVoltage { get; set; }

        [XmlElement( "MinimumFrequency" )]
        public NumericDataValue<Frequency, Frequency.Values> MinimumFrequency { get; set; }

        [XmlElement( "MaximumFrequency" )]
        public NumericDataValue<Frequency, Frequency.Values> MaximumFrequency { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.MaximumVoltage.IsNumericTypeDefault )
            {
                this.MaximumVoltage.AssignDefaultValue( _defaultMaximumVoltage );
            }

            if ( this.MinimumFrequency.IsNumericTypeDefault )
            {
                this.MinimumFrequency.AssignDefaultValue( _defaultMinimumFrequency );
            }

            if ( this.MaximumFrequency.IsNumericTypeDefault )
            {
                this.MaximumFrequency.AssignDefaultValue( _defaultMaximumFrequency );
            }
        }

        public List<SystemParameterPair> PairWith( FrequencyThrottleParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Maximum", this.MaximumFrequency, parameters.MaximumFrequency, "Frequency Controlled Throttle" ) );
            parameterPairs.Add( new SystemParameterPair( "Minimum", this.MinimumFrequency, parameters.MinimumFrequency ) );
            parameterPairs.Add( new SystemParameterPair( "Voltage", this.MaximumVoltage, parameters.MaximumVoltage ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultMaximumVoltage = (Voltage)ParameterDefaults.NumericDefault<Voltage, Voltage.Values>( "ThrottleInterface", "FrequencyVoltage" );

            _defaultMinimumFrequency = (Frequency)ParameterDefaults.NumericDefault<Frequency, Frequency.Values>( "ThrottleInterface", "FrequencyMinimum" );

            _defaultMaximumFrequency = (Frequency)ParameterDefaults.NumericDefault<Frequency, Frequency.Values>( "ThrottleInterface", "FrequencyMaximum" );
        }
    }
}

