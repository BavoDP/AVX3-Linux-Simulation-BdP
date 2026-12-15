using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class PWMThrottleParameters
    {
        private const bool _Trace = true;

        private static Voltage _defaultMaximumVoltage;
        private static Frequency _defaultMaximumFrequency;
        private static PercentageUnipolar _defaultMinimumDutyCycle;
        private static PercentageUnipolar _defaultMaximumDutyCycle;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PWMThrottleParameters()
        {
            SetDefaultValues();
            // Note: MaximumVoltage is actually the operating Voltage of the PWM signal
            // and should be set to NotFitted for Open Drain behaviour.
            this.MaximumVoltage = new NumericDataValue<Voltage, Voltage.Values>( _defaultMaximumVoltage );
            // Note: Maximum Frequency is actually the operating frequency of the PWM
            this.MaximumFrequency = new NumericDataValue<Frequency, Frequency.Values>( _defaultMaximumFrequency );
            this.MinimumDutyCycle = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultMinimumDutyCycle );
            this.MaximumDutyCycle = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultMaximumDutyCycle );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumVoltage" )]
        public NumericDataValue<Voltage, Voltage.Values> MaximumVoltage { get; set; }

        [XmlElement( "MaximumFrequency" )]
        public NumericDataValue<Frequency, Frequency.Values> MaximumFrequency { get; set; }

        [XmlElement( "MinimumDutyCycle" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> MinimumDutyCycle { get; set; }

        [XmlElement( "MaximumDutyCycle" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> MaximumDutyCycle { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.MaximumVoltage.IsNumericTypeDefault )
            {
                this.MaximumVoltage.AssignDefaultValue( _defaultMaximumVoltage );
            }

            if ( this.MaximumFrequency.IsNumericTypeDefault )
            {
                this.MaximumFrequency.AssignDefaultValue( _defaultMaximumFrequency );
            }

            if ( this.MinimumDutyCycle.IsNumericTypeDefault )
            {
                this.MinimumDutyCycle.AssignDefaultValue( _defaultMinimumDutyCycle );
            }

            if ( this.MaximumDutyCycle.IsNumericTypeDefault )
            {
                this.MaximumDutyCycle.AssignDefaultValue( _defaultMaximumDutyCycle );
            }
        }

        public List<SystemParameterPair> PairWith( PWMThrottleParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Maximum Dutycycle", this.MaximumDutyCycle, parameters.MaximumDutyCycle, "PWM Controlled Throttle" ) );
            parameterPairs.Add( new SystemParameterPair( "Minimum Dutycycle", this.MinimumDutyCycle, parameters.MinimumDutyCycle ) );
            parameterPairs.Add( new SystemParameterPair( "Frequency", this.MaximumFrequency, parameters.MaximumFrequency ) );
            parameterPairs.Add( new SystemParameterPair( "Voltage", this.MaximumVoltage, parameters.MaximumVoltage ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultMaximumVoltage = (Voltage)ParameterDefaults.NumericDefault<Voltage, Voltage.Values>( "ThrottleInterface", "PWMVoltage" );

            _defaultMaximumFrequency = (Frequency)ParameterDefaults.NumericDefault<Frequency, Frequency.Values>( "ThrottleInterface", "PWMFrequency" );

            _defaultMinimumDutyCycle = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleInterface", "PWMMinimum" );

            _defaultMaximumDutyCycle = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleInterface", "PWMMaximum" );
        }
    }
}
