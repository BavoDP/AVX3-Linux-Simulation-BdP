using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class ThrottleParameters
    {
        private const bool _Trace = true;

        private static ThrottleType _defaultThrottleOutputType;
        private static Voltage _defaultBiasVoltage;
        private static CurrentUltraLow _defaultBiasCurrent;
        private static ResistanceHigh _defaultBiasThrottleInputImpedance;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ThrottleParameters()
        {
            SetDefaultValues();
            this.ThrottleOutputType = new EnumDataValue<ThrottleType>( _defaultThrottleOutputType );
            this.BiasVoltage = new NumericDataValue<Voltage, Voltage.Values>( _defaultBiasVoltage );
            this.BiasCurrent = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultBiasCurrent );
            this.ThrottleInputImpedance = new NumericDataValue<ResistanceHigh, ResistanceHigh.Values>( _defaultBiasThrottleInputImpedance );
            this.VoltageThrottleParameters = new VoltageThrottleParameters();
            this.CurrentThrottleParameters = new CurrentThrottleParameters();
            this.FrequencyThrottleParameters = new FrequencyThrottleParameters();
            this.PWMThrottleParameters = new PWMThrottleParameters();
        }

        public ThrottleParameters( string throttleType )
        {
            SetDefaultValues( throttleType );
            this.ThrottleOutputType = new EnumDataValue<ThrottleType>( _defaultThrottleOutputType );
            this.BiasVoltage = new NumericDataValue<Voltage, Voltage.Values>( _defaultBiasVoltage );
            this.BiasCurrent = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultBiasCurrent );
            this.ThrottleInputImpedance = new NumericDataValue<ResistanceHigh, ResistanceHigh.Values>( _defaultBiasThrottleInputImpedance );
            this.VoltageThrottleParameters = new VoltageThrottleParameters();
            this.CurrentThrottleParameters = new CurrentThrottleParameters();
            this.FrequencyThrottleParameters = new FrequencyThrottleParameters();
            this.PWMThrottleParameters = new PWMThrottleParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ThrottleOutputType" )]
        public EnumDataValue<ThrottleType> ThrottleOutputType { get; set; }

        [XmlElement( "BiasVoltage" )]
        public NumericDataValue<Voltage, Voltage.Values> BiasVoltage { get; set; }

        [XmlElement( "BiasCurrent" )]
        public NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values> BiasCurrent { get; set; }

        [XmlElement( "ThrottleInputImpedance" )]
        public NumericDataValue<ResistanceHigh, ResistanceHigh.Values> ThrottleInputImpedance { get; set; }

        [XmlElement( "VoltageThrottleParameters" )]
        public VoltageThrottleParameters VoltageThrottleParameters { get; set; }

        [XmlElement( "CurrentThrottleParameters" )]
        public CurrentThrottleParameters CurrentThrottleParameters { get; set; }

        [XmlElement( "FrequencyThrottleParameters" )]
        public FrequencyThrottleParameters FrequencyThrottleParameters { get; set; }

        [XmlElement( "PWMThrottleParameters" )]
        public PWMThrottleParameters PWMThrottleParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.ThrottleOutputType.IsEnumDefault )
            {
                this.ThrottleOutputType.AssignDefaultValue( _defaultThrottleOutputType );
            }

            if ( this.BiasVoltage.IsNumericTypeDefault )
            {
                this.BiasVoltage.AssignDefaultValue( _defaultBiasVoltage );
            }

            if ( this.BiasCurrent.IsNumericTypeDefault )
            {
                this.BiasCurrent.AssignDefaultValue( _defaultBiasCurrent );
            }

            if ( this.ThrottleInputImpedance.IsNumericTypeDefault )
            {
                this.ThrottleInputImpedance.AssignDefaultValue( _defaultBiasThrottleInputImpedance );
            }

            this.VoltageThrottleParameters.UpdateDefaultedParameters();
            this.CurrentThrottleParameters.UpdateDefaultedParameters();
            this.FrequencyThrottleParameters.UpdateDefaultedParameters();
            this.PWMThrottleParameters.UpdateDefaultedParameters();
        }

        public List<SystemParameterPair> PairWith( ThrottleParameters parameters, string throttle, bool usesCombinedControl )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Throttle Output Type", this.ThrottleOutputType, parameters.ThrottleOutputType, $"{throttle} Throttle" ) );

            if ( this.ThrottleOutputType.Value == ThrottleType.Voltage )
            {
                parameterPairs.AddRange( this.VoltageThrottleParameters.PairWith( parameters.VoltageThrottleParameters ) );
                parameterPairs.Add( new SystemParameterPair( "Bias Voltage", this.BiasVoltage, parameters.BiasVoltage ) );
                parameterPairs.Add( new SystemParameterPair( "Throttle Input Impedance", this.ThrottleInputImpedance, parameters.ThrottleInputImpedance ) );
            }
            else if ( this.ThrottleOutputType.Value == ThrottleType.Current )
            {
                parameterPairs.AddRange( this.CurrentThrottleParameters.PairWith( parameters.CurrentThrottleParameters ) );
                if ( usesCombinedControl )
                {
                    parameterPairs.Add( new SystemParameterPair( "Bias Current", this.BiasCurrent, parameters.BiasCurrent ) );
                }
            }
            else if ( this.ThrottleOutputType.Value == ThrottleType.Frequency )
            {
                parameterPairs.AddRange( this.FrequencyThrottleParameters.PairWith( parameters.FrequencyThrottleParameters ) );
            }
            else if ( this.ThrottleOutputType.Value == ThrottleType.PWM )
            {
                parameterPairs.AddRange( this.PWMThrottleParameters.PairWith( parameters.PWMThrottleParameters ) );
            }
            else
            {
                // ThrottleOutputType is Invalid, Unset or NotFitted
                // No throttle parameter set is valid.
            }

            return parameterPairs;
        }

        private static void SetDefaultValues( string throttleType = "Unknown Throttle Type" )
        {
            if ( throttleType == "Primary" )
            {
                _defaultThrottleOutputType = ParameterDefaults.EnumDefault<ThrottleType>( "EngineInterface", "PrimaryThrottleOutputType" );
            }
            else if ( throttleType == "Secondary" )
            {
                _defaultThrottleOutputType = ParameterDefaults.EnumDefault<ThrottleType>( "EngineInterface", "SecondaryThrottleOutputType" );
            }
            else
            {
                // Unknown throttle type - This is an error - set defaults to error
                _defaultThrottleOutputType = ThrottleType.Invalid;
            }

            _defaultBiasVoltage = (Voltage)ParameterDefaults.NumericDefault<Voltage, Voltage.Values>( "ThrottleInterface", "BiasVoltage" );

            _defaultBiasCurrent = (CurrentUltraLow)ParameterDefaults.NumericDefault<CurrentUltraLow, CurrentUltraLow.Values>( "ThrottleInterface", "BiasCurrent" );

            _defaultBiasThrottleInputImpedance = (ResistanceHigh)ParameterDefaults.NumericDefault<ResistanceHigh, ResistanceHigh.Values>( "ThrottleInterface", "InputImpedance" );
        }
    }
}
