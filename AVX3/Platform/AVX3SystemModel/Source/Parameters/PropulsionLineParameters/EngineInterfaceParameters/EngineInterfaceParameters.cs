using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class EngineInterfaceParameters
    {
        private static PercentageUnipolar _defaultMinimumThrottleOutput;
        private static PercentageUnipolar _defaultMaximumThrottleOutput;
        private static SwitchState _defaultThrottleSelectSwitchPrimaryState;
        private static bool _defaultThrottleSelectIsWiredToIncrementDecrement;
        private static bool _defaultPrimaryAndSecondaryThrottlesAreSimultaneous;
        private static bool _defaultEngineStartInhibitOutputIsFitted;
        private static bool _defaultEngineStateInputIsFitted;
        private static bool _defaultEngineSpeedSensorIsFitted = false;
        private const Gain.Values _DefaultEngineSpeedInputGain = Gain.Values.NotFitted;
        private const RPMBipolar.Values _DefaultEngineSpeedInputOffset = RPMBipolar.Values.NotFitted;
        private static PercentageUnipolar _defaultIdleSwitchThrottleThreshold;
        private static PercentageUnipolar _defaultHighThrottleSwitchThreshold;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EngineInterfaceParameters()
        {
            SetDefaultValues();
            this.MinimumThrottleOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultMinimumThrottleOutput );
            this.MaximumThrottleOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultMaximumThrottleOutput );

            this.ThrottleSelectSwitchPrimaryState = new EnumDataValue<SwitchState>( _defaultThrottleSelectSwitchPrimaryState );
            this.ThrottleSelectIsWiredToIncrementDecrement = new BooleanDataValue( _defaultThrottleSelectIsWiredToIncrementDecrement );

            this.IdleSwitchThrottleThreshold = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultIdleSwitchThrottleThreshold );
            this.HighThrottleSwitchThreshold = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultHighThrottleSwitchThreshold );
            this.PrimaryThrottleParameters = new ThrottleParameters( "Primary" );
            this.SecondaryThrottleParameters = new ThrottleParameters( "Secondary" );
            this.PrimaryAndSecondaryThrottlesAreSimultaneous = new BooleanDataValue( _defaultPrimaryAndSecondaryThrottlesAreSimultaneous );

            this.EngineStartInhibitOutputIsFitted = new BooleanDataValue( _defaultEngineStartInhibitOutputIsFitted );
            this.EngineStateInputIsFitted = new BooleanDataValue( _defaultEngineStateInputIsFitted );
            this.EngineSpeedSensorIsFitted = new BooleanDataValue( _defaultEngineSpeedSensorIsFitted );
            this.EngineSpeedInputGain = new NumericDataValue<Gain, Gain.Values>( _DefaultEngineSpeedInputGain );
            this.EngineSpeedInputOffset = new NumericDataValue<RPMBipolar, RPMBipolar.Values>( _DefaultEngineSpeedInputOffset );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MinimumThrottleOutput" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> MinimumThrottleOutput { get; set; }

        [XmlElement( "MaximumThrottleOutput" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> MaximumThrottleOutput { get; set; }

        [XmlElement( "ThrottleSelectSwitchPrimaryState" )]
        public EnumDataValue<SwitchState> ThrottleSelectSwitchPrimaryState { get; set; }

        [XmlElement( "ThrottleSelectIsWiredToIncrementDecrement" )]
        public BooleanDataValue ThrottleSelectIsWiredToIncrementDecrement { get; set; }

        [XmlElement( "IdleSwitchThrottleThreshold" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> IdleSwitchThrottleThreshold { get; set; }

        [XmlElement( "HighThrottleSwitchThreshold" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> HighThrottleSwitchThreshold { get; set; }

        [XmlElement( "PrimaryThrottleParameters" )]
        public ThrottleParameters PrimaryThrottleParameters { get; set; }

        [XmlElement( "SecondaryThrottleParameters" )]
        public ThrottleParameters SecondaryThrottleParameters { get; set; }

        [XmlElement( "PrimaryAndSecondaryThrottlesAreSimultaneous" )]
        public BooleanDataValue PrimaryAndSecondaryThrottlesAreSimultaneous { get; set; }

        [XmlElement( "EngineStartInhibitOutputIsFitted" )]
        public BooleanDataValue EngineStartInhibitOutputIsFitted { get; set; }

        [XmlElement( "EngineStateInputIsFitted" )]
        public BooleanDataValue EngineStateInputIsFitted { get; set; }

        [XmlElement( "EngineSpeedSensorIsFitted" )]
        public BooleanDataValue EngineSpeedSensorIsFitted { get; set; }

        [XmlElement( "EngineSpeedInputGain" )]
        public NumericDataValue<Gain, Gain.Values> EngineSpeedInputGain { get; set; }

        [XmlElement( "EngineSpeedInputOffset" )]
        public NumericDataValue<RPMBipolar, RPMBipolar.Values> EngineSpeedInputOffset { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.MinimumThrottleOutput.IsNumericTypeDefault )
            {
                this.MinimumThrottleOutput.AssignDefaultValue( _defaultMinimumThrottleOutput );
            }

            if ( this.MaximumThrottleOutput.IsNumericTypeDefault )
            {
                this.MaximumThrottleOutput.AssignDefaultValue( _defaultMaximumThrottleOutput );
            }

            if ( this.ThrottleSelectSwitchPrimaryState.IsEnumDefault )
            {
                this.ThrottleSelectSwitchPrimaryState.AssignDefaultValue( _defaultThrottleSelectSwitchPrimaryState );
            }

            if ( this.ThrottleSelectIsWiredToIncrementDecrement.IsBooleanDefault )
            {
                this.ThrottleSelectIsWiredToIncrementDecrement.AssignDefaultValue( _defaultThrottleSelectIsWiredToIncrementDecrement );
            }

            if ( this.IdleSwitchThrottleThreshold.IsNumericTypeDefault )
            {
                this.IdleSwitchThrottleThreshold.AssignDefaultValue( _defaultIdleSwitchThrottleThreshold );
            }

            if ( this.HighThrottleSwitchThreshold.IsNumericTypeDefault )
            {
                this.HighThrottleSwitchThreshold.AssignDefaultValue( _defaultHighThrottleSwitchThreshold );
            }

            this.PrimaryThrottleParameters.UpdateDefaultedParameters();

            this.SecondaryThrottleParameters.UpdateDefaultedParameters();

            if ( this.PrimaryAndSecondaryThrottlesAreSimultaneous.IsBooleanDefault )
            {
                this.PrimaryAndSecondaryThrottlesAreSimultaneous.AssignDefaultValue( _defaultPrimaryAndSecondaryThrottlesAreSimultaneous );
            }

            if ( this.EngineStartInhibitOutputIsFitted.IsBooleanDefault )
            {
                this.EngineStartInhibitOutputIsFitted.AssignDefaultValue( _defaultEngineStartInhibitOutputIsFitted );
            }

            if ( this.EngineStateInputIsFitted.IsBooleanDefault )
            {
                this.EngineStateInputIsFitted.AssignDefaultValue( _defaultEngineStateInputIsFitted );
            }

            if ( this.EngineSpeedSensorIsFitted.IsBooleanDefault )
            {
                this.EngineSpeedSensorIsFitted.AssignDefaultValue( _defaultEngineSpeedSensorIsFitted );
            }

            if ( this.EngineSpeedInputGain.IsNumericTypeDefault )
            {
                this.EngineSpeedInputGain.AssignDefaultValue( _DefaultEngineSpeedInputGain );
            }

            if ( this.EngineSpeedInputOffset.IsNumericTypeDefault )
            {
                this.EngineSpeedInputOffset.AssignDefaultValue( _DefaultEngineSpeedInputOffset );
            }
        }

        public List<SystemParameterPair> PairWith( EngineInterfaceParameters parameters, bool usesCombinedControl )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "MinimumThrottleOutput", this.MinimumThrottleOutput, parameters.MinimumThrottleOutput, "Engine Interface" ) );
            parameterPairs.Add( new SystemParameterPair( "MaximumThrottleOutput", this.MaximumThrottleOutput, parameters.MaximumThrottleOutput ) );
            parameterPairs.Add( new SystemParameterPair( "ThrottleSelectSwitchPrimaryState", this.ThrottleSelectSwitchPrimaryState, parameters.ThrottleSelectSwitchPrimaryState ) );
            parameterPairs.Add( new SystemParameterPair( "ThrottleSelectIsWiredToIncrementDecrement", this.ThrottleSelectIsWiredToIncrementDecrement, parameters.ThrottleSelectIsWiredToIncrementDecrement ) );
            parameterPairs.Add( new SystemParameterPair( "IdleSwitchThrottleThreshold", this.IdleSwitchThrottleThreshold, parameters.IdleSwitchThrottleThreshold ) );
            parameterPairs.Add( new SystemParameterPair( "HighThrottleSwitchThreshold", this.HighThrottleSwitchThreshold, parameters.HighThrottleSwitchThreshold ) );

            parameterPairs.Add( new SystemParameterPair( "EngineStartInhibitOutputIsFitted", this.EngineStartInhibitOutputIsFitted, parameters.EngineStartInhibitOutputIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "EngineStateInputIsFitted", this.EngineStateInputIsFitted, parameters.EngineStateInputIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "EngineSpeedSensorIsFitted", this.EngineSpeedSensorIsFitted, parameters.EngineSpeedSensorIsFitted ) );
            // PENDING: Not yet included in ParameterDefinitions2.xml
            //parameterPairs.Add( new SystemParameterPair( "EngineSpeedInputOffset", this.EngineSpeedInputOffset, parameters.EngineSpeedInputOffset ) );
            //parameterPairs.Add( new SystemParameterPair( "EngineSpeedGain", this.EngineSpeedInputGain, parameters.EngineSpeedInputGain ) );

            parameterPairs.AddRange( this.PrimaryThrottleParameters.PairWith( parameters.PrimaryThrottleParameters, "Primary", usesCombinedControl ) );

            parameterPairs.AddRange( this.SecondaryThrottleParameters.PairWith( parameters.SecondaryThrottleParameters, "Secondary", usesCombinedControl ) );

            parameterPairs.Add( new SystemParameterPair( "PrimaryAndSecondaryThrottlesAreSimultaneous", this.PrimaryAndSecondaryThrottlesAreSimultaneous, parameters.PrimaryAndSecondaryThrottlesAreSimultaneous ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultMinimumThrottleOutput = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleControl", "MinimumThrottleOutput" );

            _defaultMaximumThrottleOutput = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleControl", "MaximumThrottleOutput" );

            _defaultThrottleSelectSwitchPrimaryState = ParameterDefaults.EnumDefault<SwitchState>( "EngineInterface", "ThrottleSelectSwitchPrimaryState" );

            _defaultThrottleSelectIsWiredToIncrementDecrement = ParameterDefaults.BooleanDefault( "EngineInterface", "ThrottleSelectIsWiredToIncrementDecrement" );

            _defaultPrimaryAndSecondaryThrottlesAreSimultaneous = ParameterDefaults.BooleanDefault( "EngineInterface", "PrimaryAndSecondaryThrottlesAreSimultaneous" );

            _defaultEngineStartInhibitOutputIsFitted = ParameterDefaults.BooleanDefault( "EngineInterface", "StartInhibitOutputIsFitted" );

            _defaultEngineStateInputIsFitted = ParameterDefaults.BooleanDefault( "EngineInterface", "StateInputIsFitted" );

            _defaultEngineSpeedSensorIsFitted = ParameterDefaults.BooleanDefault( "EngineInterface", "ShaftSpeedSensorIsFitted" );

            _defaultIdleSwitchThrottleThreshold = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "PropulsionLineRelay", "IdleSwitchThreshold" );

            _defaultHighThrottleSwitchThreshold = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "PropulsionLineRelay", "HighThrottleSwitchThreshold" );
        }
    }
}
