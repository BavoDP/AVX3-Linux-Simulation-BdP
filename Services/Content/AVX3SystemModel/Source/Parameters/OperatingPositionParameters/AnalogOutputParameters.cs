using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class AnalogOutputParameters

    {
        private const bool _Trace = true;

        private static AutopilotFeedbackType _defaultType;
        private static AnalogOutputSource _defaultOutputSource;
        private static VoltageBipolar _defaultVoltage;
        private static Frequency _defaultFrequency;
        private static PercentageUnipolar _defaultPWM;
        private static CurrentUltraLow _defaultCurrent;
        private static PercentageUnipolar _defaultOutputMonitorTolerance;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AnalogOutputParameters()
        {
            SetDefaultValues();
            this.Type = new EnumDataValue<AutopilotFeedbackType>( _defaultType );
            this.Source = new EnumDataValue<AnalogOutputSource>( _defaultOutputSource );

            this.VoltagePort = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultVoltage );
            this.VoltageMid = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultVoltage );
            this.VoltageStarboard = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultVoltage );
            this.OutputMonitorTolerance = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultOutputMonitorTolerance );

            this.FrequencyPort = new NumericDataValue<Frequency, Frequency.Values>( _defaultFrequency );
            this.FrequencyMid = new NumericDataValue<Frequency, Frequency.Values>( _defaultFrequency );
            this.FrequencyStarboard = new NumericDataValue<Frequency, Frequency.Values>( _defaultFrequency );

            this.PWMPort = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultPWM );
            this.PWMMid = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultPWM );
            this.PWMStarboard = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultPWM );

            this.CurrentPort = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultCurrent );
            this.CurrentMid = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultCurrent );
            this.CurrentStarboard = new NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values>( _defaultCurrent );

            this.Voltage = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultVoltage );
            this.Frequency = new NumericDataValue<Frequency, Frequency.Values>( _defaultFrequency );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "Type" )]
        public EnumDataValue<AutopilotFeedbackType> Type { get; set; }

        [XmlElement( "Source" )]
        public EnumDataValue<AnalogOutputSource> Source { get; set; }

        [XmlElement( "VoltagePort" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> VoltagePort { get; set; }

        [XmlElement( "VoltageMid" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> VoltageMid { get; set; }

        [XmlElement( "VoltageStarboard" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> VoltageStarboard { get; set; }

        [XmlElement( "FrequencyPort" )]
        public NumericDataValue<Frequency, Frequency.Values> FrequencyPort { get; set; }

        [XmlElement( "FrequencyMid" )]
        public NumericDataValue<Frequency, Frequency.Values> FrequencyMid { get; set; }

        [XmlElement( "FrequencyStarboard" )]
        public NumericDataValue<Frequency, Frequency.Values> FrequencyStarboard { get; set; }

        [XmlElement( "PWMPort" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> PWMPort { get; set; }

        [XmlElement( "PWMMid" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> PWMMid { get; set; }

        [XmlElement( "PWMStarboard" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> PWMStarboard { get; set; }

        [XmlElement( "CurrentPort" )]
        public NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values> CurrentPort { get; set; }

        [XmlElement( "CurrentMid" )]
        public NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values> CurrentMid { get; set; }

        [XmlElement( "CurrentStarboard" )]
        public NumericDataValue<CurrentUltraLow, CurrentUltraLow.Values> CurrentStarboard { get; set; }

        [XmlElement( "OutputMonitorTolerance" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> OutputMonitorTolerance { get; set; }

        [XmlElement( "Voltage" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> Voltage { get; set; }

        [XmlElement( "Frequency" )]
        public NumericDataValue<Frequency, Frequency.Values> Frequency { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Type.IsEnumDefault )
            {
                this.Type.AssignDefaultValue( _defaultType );
            }

            if ( this.Source.IsEnumDefault )
            {
                this.Source.AssignDefaultValue( _defaultOutputSource );
            }

            if ( this.VoltagePort.IsNumericTypeDefault )
            {
                this.VoltagePort.AssignDefaultValue( _defaultVoltage );
            }

            if ( this.VoltageMid.IsNumericTypeDefault )
            {
                this.VoltageMid.AssignDefaultValue( _defaultVoltage );
            }

            if ( this.VoltageStarboard.IsNumericTypeDefault )
            {
                this.VoltageStarboard.AssignDefaultValue( _defaultVoltage );
            }

            if ( this.FrequencyPort.IsNumericTypeDefault )
            {
                this.FrequencyPort.AssignDefaultValue( _defaultFrequency );
            }

            if ( this.FrequencyMid.IsNumericTypeDefault )
            {
                this.FrequencyMid.AssignDefaultValue( _defaultFrequency );
            }

            if ( this.FrequencyStarboard.IsNumericTypeDefault )
            {
                this.FrequencyStarboard.AssignDefaultValue( _defaultFrequency );
            }

            if ( this.PWMPort.IsNumericTypeDefault )
            {
                this.PWMPort.AssignDefaultValue( _defaultPWM );
            }

            if ( this.PWMMid.IsNumericTypeDefault )
            {
                this.PWMMid.AssignDefaultValue( _defaultPWM );
            }

            if ( this.PWMStarboard.IsNumericTypeDefault )
            {
                this.PWMStarboard.AssignDefaultValue( _defaultPWM );
            }

            if ( this.CurrentPort.IsNumericTypeDefault )
            {
                this.CurrentPort.AssignDefaultValue( _defaultCurrent );
            }

            if ( this.CurrentMid.IsNumericTypeDefault )
            {
                this.CurrentMid.AssignDefaultValue( _defaultCurrent );
            }

            if ( this.CurrentStarboard.IsNumericTypeDefault )
            {
                this.CurrentStarboard.AssignDefaultValue( _defaultCurrent );
            }

            if ( this.OutputMonitorTolerance.IsNumericTypeDefault )
            {
                this.OutputMonitorTolerance.AssignDefaultValue( _defaultOutputMonitorTolerance );
            }

            if ( this.Voltage.IsNumericTypeDefault )
            {
                this.Voltage.AssignDefaultValue( _defaultVoltage );
            }

            if ( this.Frequency.IsNumericTypeDefault )
            {
                this.Frequency.AssignDefaultValue( _defaultFrequency );
            }
        }

        public List<SystemParameterPair> PairWith( AnalogOutputParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>
            {
                new SystemParameterPair( "Type", this.Type, parameters.Type ),
                new SystemParameterPair( "Source", this.Source, parameters.Source )
            };

            if ( this.Type.Value == AutopilotFeedbackType.Voltage )
            {
                parameterPairs.Add( new SystemParameterPair( "Voltage Port", this.VoltagePort, parameters.VoltagePort ) );
                parameterPairs.Add( new SystemParameterPair( "Voltage Mid", this.VoltageMid, parameters.VoltageMid ) );
                parameterPairs.Add( new SystemParameterPair( "Voltage Starboard", this.VoltageStarboard, parameters.VoltageStarboard ) );

                parameterPairs.Add( new SystemParameterPair( "Output Monitor Tolerance",
                                                             this.OutputMonitorTolerance, parameters.OutputMonitorTolerance ) );
            }
            else if ( this.Type.Value == AutopilotFeedbackType.Frequency )
            {
                parameterPairs.Add( new SystemParameterPair( "Frequency Port", this.FrequencyPort, parameters.FrequencyPort ) );
                parameterPairs.Add( new SystemParameterPair( "Frequency Mid", this.FrequencyMid, parameters.FrequencyMid ) );
                parameterPairs.Add( new SystemParameterPair( "Frequency Starboard", this.FrequencyStarboard, parameters.FrequencyStarboard ) );
                parameterPairs.Add( new SystemParameterPair( "Voltage", this.Voltage, parameters.Voltage ) );
            }
            else if ( this.Type.Value == AutopilotFeedbackType.PWM )
            {
                parameterPairs.Add( new SystemParameterPair( "PWM Port", this.PWMPort, parameters.PWMPort ) );
                parameterPairs.Add( new SystemParameterPair( "PWM Mid", this.PWMMid, parameters.PWMMid ) );
                parameterPairs.Add( new SystemParameterPair( "PWM Starboard", this.PWMStarboard, parameters.PWMStarboard ) );
                parameterPairs.Add( new SystemParameterPair( "Voltage", this.Voltage, parameters.Voltage ) );
                parameterPairs.Add( new SystemParameterPair( "Frequency", this.Frequency, parameters.Frequency ) );
            }
            else if ( this.Type.Value == AutopilotFeedbackType.Current )
            {
                parameterPairs.Add( new SystemParameterPair( "Current Port", this.CurrentPort, parameters.CurrentPort ) );
                parameterPairs.Add( new SystemParameterPair( "Current Mid", this.CurrentMid, parameters.CurrentMid ) );
                parameterPairs.Add( new SystemParameterPair( "Current Starboard", this.CurrentStarboard, parameters.CurrentStarboard ) );
            }

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultType = ParameterDefaults.EnumDefault<AutopilotFeedbackType>( "AnalogueOutput", "Type" );

            _defaultOutputSource = ParameterDefaults.EnumDefault<AnalogOutputSource>( "AnalogueOutput", "Source" );

            // There are multiple voltage defaults - which should all match - but we only use one here
            _defaultVoltage = (VoltageBipolar)ParameterDefaults.NumericDefault<VoltageBipolar, VoltageBipolar.Values>( "AnalogueOutput", "VoltagePort" );
            if ( !_defaultVoltage.Equals((VoltageBipolar)ParameterDefaults.NumericDefault<VoltageBipolar, VoltageBipolar.Values>( "AnalogueOutput", "VoltageMid" )) ||
                !_defaultVoltage.Equals((VoltageBipolar)ParameterDefaults.NumericDefault<VoltageBipolar, VoltageBipolar.Values>( "AnalogueOutput", "VoltageStarboard" )) )
            {
                _defaultVoltage = new VoltageBipolar(VoltageBipolar.Values.Error);
            }

            // There are multiple frequency defaults - which should all match - but we only use one here
            _defaultFrequency = (Frequency)ParameterDefaults.NumericDefault<Frequency, Frequency.Values>( "AnalogueOutput", "FrequencyPort" );
            if ( !_defaultFrequency.Equals((Frequency)ParameterDefaults.NumericDefault<Frequency, Frequency.Values>( "AnalogueOutput", "FrequencyMid" )) ||
                !_defaultFrequency.Equals((Frequency)ParameterDefaults.NumericDefault<Frequency, Frequency.Values>( "AnalogueOutput", "FrequencyStarboard" )) )
            {
                _defaultFrequency = new Frequency( Types.HJTypes.Frequency.Values.Error );
            }

            // There are multiple PWM defaults - which should all match - but we only use one here
            _defaultPWM = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "AnalogueOutput", "DutyCyclePort" );
            if ( !_defaultPWM.Equals((PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "AnalogueOutput", "DutyCycleMid" )) ||
                !_defaultPWM.Equals((PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "AnalogueOutput", "DutyCycleStarboard" )) )
            {
                _defaultPWM = new PercentageUnipolar( PercentageUnipolar.Values.Error );
            }

            // There are multiple current defaults - which should all match - but we only use one here
            _defaultCurrent = (CurrentUltraLow)ParameterDefaults.NumericDefault<CurrentUltraLow, CurrentUltraLow.Values>( "AnalogueOutput", "CurrentPort" );
            if ( !_defaultCurrent.Equals((CurrentUltraLow)ParameterDefaults.NumericDefault<CurrentUltraLow, CurrentUltraLow.Values>( "AnalogueOutput", "CurrentMid" )) ||
                !_defaultCurrent.Equals((CurrentUltraLow)ParameterDefaults.NumericDefault<CurrentUltraLow, CurrentUltraLow.Values>( "AnalogueOutput", "CurrentStarboard" )) )
            {
                _defaultCurrent = new CurrentUltraLow( CurrentUltraLow.Values.Error );
            }

            _defaultOutputMonitorTolerance = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "AnalogueOutput", "OutputMonitorTolerance" );
        }
    }
}
