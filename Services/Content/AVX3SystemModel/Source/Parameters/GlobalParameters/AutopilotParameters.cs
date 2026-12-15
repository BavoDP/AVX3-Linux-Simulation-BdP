using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    // PENDING: Note that Autopilot Feedback Parameters have been moved to
    // Operating Position Parameters: Analog Output Parameters.
    // This is to support the use case of Analog Output with no Autopilot.
    public class AutopilotParameters
    {
        private const bool _Trace = true;

        private static AutopilotInputType _defaultInputType;
        private static TimeIntervalShort _defaultBangBangInputSlewRate;
        private static VoltageBipolar _defaultAnalogInputPort;
        private static VoltageBipolar _defaultAnalogInputMid;
        private static VoltageBipolar _defaultAnalogInputStarboard;
        private static PercentageShort _defaultEngageLimit;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AutopilotParameters()
        {
            SetDefaultValues();
            this.InputType = new EnumDataValue<AutopilotInputType>( _defaultInputType );

            this.BangBangInputSlewRate = new NumericDataValue<TimeIntervalShort, TimeIntervalShort.Values>( _defaultBangBangInputSlewRate );

            this.AnalogInputPort = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultAnalogInputPort );
            this.AnalogInputMid = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultAnalogInputMid );
            this.AnalogInputStarboard = new NumericDataValue<VoltageBipolar, VoltageBipolar.Values>( _defaultAnalogInputStarboard );
            this.EngageLimit = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultEngageLimit );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "InputType" )]
        public EnumDataValue<AutopilotInputType> InputType { get; set; }

        [XmlElement( "BangBangInputSlewRate" )]
        public NumericDataValue<TimeIntervalShort, TimeIntervalShort.Values> BangBangInputSlewRate { get; set; }

        [XmlElement( "AnalogInputPort" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> AnalogInputPort { get; set; }

        [XmlElement( "AnalogInputMid" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> AnalogInputMid { get; set; }

        [XmlElement( "AnalogInputStarboard" )]
        public NumericDataValue<VoltageBipolar, VoltageBipolar.Values> AnalogInputStarboard { get; set; }

        [XmlElement( "EngageLimit" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> EngageLimit { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.InputType.IsEnumDefault )
            {
                this.InputType.AssignDefaultValue( _defaultInputType );
            }

            if ( this.BangBangInputSlewRate.IsNumericTypeDefault )
            {
                this.BangBangInputSlewRate.AssignDefaultValue( _defaultBangBangInputSlewRate );
            }

            if ( this.AnalogInputPort.IsNumericTypeDefault )
            {
                this.AnalogInputPort.AssignDefaultValue( _defaultAnalogInputPort );
            }

            if ( this.AnalogInputMid.IsNumericTypeDefault )
            {
                this.AnalogInputMid.AssignDefaultValue( _defaultAnalogInputMid );
            }

            if ( this.AnalogInputStarboard.IsNumericTypeDefault )
            {
                this.AnalogInputStarboard.AssignDefaultValue( _defaultAnalogInputStarboard );
            }

            if ( this.EngageLimit.IsNumericTypeDefault )
            {
                this.EngageLimit.AssignDefaultValue( _defaultEngageLimit );
            }
        }

        public List<SystemParameterPair> PairWith( AutopilotParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>
            {
                new SystemParameterPair( "Input Type", this.InputType, parameters.InputType, "Autopilot" )
            };

            if ( this.InputType.Value == AutopilotInputType.BangBang )
            {
                parameterPairs.Add( new SystemParameterPair( "BangBang Input SlewRate", this.BangBangInputSlewRate, parameters.BangBangInputSlewRate ) );
            }
            else if ( this.InputType.Value == AutopilotInputType.Analog )
            {
                parameterPairs.Add( new SystemParameterPair( "Analog Input Port", this.AnalogInputPort, parameters.AnalogInputPort ) );
                parameterPairs.Add( new SystemParameterPair( "Analog Input Mid", this.AnalogInputMid, parameters.AnalogInputMid ) );
                parameterPairs.Add( new SystemParameterPair( "Analog Input Starboard", this.AnalogInputStarboard, parameters.AnalogInputStarboard ) );
            }

            parameterPairs.Add( new SystemParameterPair( "Engage Limit", this.EngageLimit, parameters.EngageLimit ) );


            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultInputType = ParameterDefaults.EnumDefault<AutopilotInputType>( "AutopilotInterface", "Type" );

            _defaultBangBangInputSlewRate = (TimeIntervalShort)ParameterDefaults.NumericDefault<TimeIntervalShort, TimeIntervalShort.Values>( "AutopilotInterface", "BangBangInputSlewRate" );

            _defaultAnalogInputPort = (VoltageBipolar)ParameterDefaults.NumericDefault<VoltageBipolar, VoltageBipolar.Values>( "AutopilotInterface", "AnalogueInputPort" );

            _defaultAnalogInputMid = (VoltageBipolar)ParameterDefaults.NumericDefault<VoltageBipolar, VoltageBipolar.Values>( "AutopilotInterface", "AnalogueInputMid" );

            _defaultAnalogInputStarboard = (VoltageBipolar)ParameterDefaults.NumericDefault<VoltageBipolar, VoltageBipolar.Values>( "AutopilotInterface", "AnalogueInputStarboard" );

            _defaultEngageLimit = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "VesselControl", "AutopilotEngageLimit" );
        }
    }
}