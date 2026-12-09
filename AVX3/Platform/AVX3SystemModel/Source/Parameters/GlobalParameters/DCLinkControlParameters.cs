using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    // PENDING - These are really "monitoring" parameters not "control"
    // But we might end up making control decisions based on them
    public class DCLinkControlParameters
    {
        private const bool _Trace = true;

        private static TimeIntervalUltraHigh _defaultVoltageRiseTime;
        private static VoltageVeryHigh _defaultLowVoltageLimit;
        private static VoltageVeryHigh _defaultLowVoltageWarningLimit;
        private static VoltageVeryHigh _defaultHighVoltageLimit;
        private static VoltageVeryHigh _defaultHighVoltageWarningLimit;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DCLinkControlParameters()
        {
            SetDefaultValues();
            this.RiseTime = new NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( _defaultVoltageRiseTime );
            this.LowVoltageWarningLimit = new NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values>( _defaultLowVoltageWarningLimit );
            this.LowVoltageLimit = new NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values>( _defaultLowVoltageLimit );
            this.HighVoltageWarningLimit = new NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values>( _defaultHighVoltageWarningLimit );
            this.HighVoltageLimit = new NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values>( _defaultHighVoltageLimit );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "RiseTime" )]
        public NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values> RiseTime { get; set; }

        [XmlElement( "LowVoltageLimit" )]
        public NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values> LowVoltageLimit { get; set; }

        [XmlElement( "LowVoltageWarningLimit" )]
        public NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values> LowVoltageWarningLimit { get; set; }

        [XmlElement( "HighVoltageLimit" )]
        public NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values> HighVoltageLimit { get; set; }

        [XmlElement( "HighVoltageWarningLimit" )]
        public NumericDataValue<VoltageVeryHigh, VoltageVeryHigh.Values> HighVoltageWarningLimit { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.RiseTime.IsNumericTypeDefault )
            {
                this.RiseTime.AssignDefaultValue( _defaultVoltageRiseTime );
            }
            if ( this.LowVoltageLimit.IsNumericTypeDefault )
            {
                this.LowVoltageLimit.AssignDefaultValue( _defaultLowVoltageLimit );
            }
            if ( this.LowVoltageWarningLimit.IsNumericTypeDefault )
            {
                this.LowVoltageWarningLimit.AssignDefaultValue( _defaultLowVoltageWarningLimit );
            }
            if ( this.HighVoltageLimit.IsNumericTypeDefault )
            {
                this.HighVoltageLimit.AssignDefaultValue( _defaultHighVoltageLimit );
            }
            if ( this.HighVoltageWarningLimit.IsNumericTypeDefault )
            {
                this.HighVoltageWarningLimit.AssignDefaultValue( _defaultHighVoltageWarningLimit );
            }
        }

        public List<SystemParameterPair> PairWith( DCLinkControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Voltage Rise Time", this.RiseTime, parameters.RiseTime, "DC-Link Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Low Voltage Limit", this.LowVoltageLimit, parameters.LowVoltageLimit, "DC-Link Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Low Voltage Warning Limit", this.LowVoltageWarningLimit, parameters.LowVoltageWarningLimit, "DC-Link Control" ) );
            parameterPairs.Add( new SystemParameterPair( "High Voltage Limit", this.HighVoltageLimit, parameters.HighVoltageLimit, "DC-Link Control" ) );
            parameterPairs.Add( new SystemParameterPair( "High Voltage Warning Limit", this.HighVoltageWarningLimit, parameters.HighVoltageWarningLimit, "DC-Link Control" ) );
            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultVoltageRiseTime = (TimeIntervalUltraHigh)ParameterDefaults.NumericDefault<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( "DCLink", "RiseTime" );

            _defaultLowVoltageLimit = (VoltageVeryHigh)ParameterDefaults.NumericDefault<VoltageVeryHigh, VoltageVeryHigh.Values>( "DCLink", "LowVoltageLimit" );

            _defaultLowVoltageWarningLimit = (VoltageVeryHigh)ParameterDefaults.NumericDefault<VoltageVeryHigh, VoltageVeryHigh.Values>( "DCLink", "LowVoltageWarningLimit" );

            _defaultHighVoltageLimit = (VoltageVeryHigh)ParameterDefaults.NumericDefault<VoltageVeryHigh, VoltageVeryHigh.Values>( "DCLink", "HighVoltageLimit" );

            _defaultHighVoltageWarningLimit = (VoltageVeryHigh)ParameterDefaults.NumericDefault<VoltageVeryHigh, VoltageVeryHigh.Values>( "DCLink", "HighVoltageWarningLimit" );
        }
    }
}