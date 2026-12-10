using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BatteryControlParameters
    {
        private const bool _Trace = true;

        private static PercentageShortish _defaultDeadFlatIfBelowReportedSOC;
        private static PercentageShortish _defaultFlatIfBelowReportedSOC;
        private static PercentageShortish _defaultFullIfBelowReportedSOC;
        private static PercentageShortish _defaultLowIfBelowUserSOC;
        private static PercentageShortish _defaultMediumIfBelowUserSOC;
        private static TimeIntervalUltraHigh _defaultBatteryAutoDisconnectTime;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BatteryControlParameters()
        {
            SetDefaultValues();
            this.DeadFlatIfBelowReportedSOC = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _defaultDeadFlatIfBelowReportedSOC );
            this.FlatIfBelowReportedSOC = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _defaultFlatIfBelowReportedSOC );
            this.FullIfBelowReportedSOC = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _defaultFullIfBelowReportedSOC );
            this.LowIfBelowUserSOC = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _defaultLowIfBelowUserSOC );
            this.MediumIfBelowUserSOC = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _defaultMediumIfBelowUserSOC );
            this.AutoDisconnectTime = new NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( _defaultBatteryAutoDisconnectTime );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "DeadFlatIfBelowReportedSOC" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> DeadFlatIfBelowReportedSOC { get; set; }

        [XmlElement( "FlatIfBelowReportedSOC" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> FlatIfBelowReportedSOC { get; set; }

        [XmlElement( "FullIfBelowReportedSOC" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> FullIfBelowReportedSOC { get; set; }

        [XmlElement( "LowIfBelowUserSOC" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> LowIfBelowUserSOC { get; set; }

        [XmlElement( "MediumIfBelowUserSOC" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> MediumIfBelowUserSOC { get; set; }

        [XmlElement( "AutoDisconnectTime" )]
        public NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values> AutoDisconnectTime { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.DeadFlatIfBelowReportedSOC.IsNumericTypeDefault )
            {
                this.DeadFlatIfBelowReportedSOC.AssignDefaultValue( _defaultDeadFlatIfBelowReportedSOC );
            }
            if ( this.FlatIfBelowReportedSOC.IsNumericTypeDefault )
            {
                this.FlatIfBelowReportedSOC.AssignDefaultValue( _defaultFlatIfBelowReportedSOC );
            }
            if ( this.FullIfBelowReportedSOC.IsNumericTypeDefault )
            {
                this.FullIfBelowReportedSOC.AssignDefaultValue( _defaultFullIfBelowReportedSOC );
            }
            if ( this.LowIfBelowUserSOC.IsNumericTypeDefault )
            {
                this.LowIfBelowUserSOC.AssignDefaultValue( _defaultLowIfBelowUserSOC );
            }
            if ( this.MediumIfBelowUserSOC.IsNumericTypeDefault )
            {
                this.MediumIfBelowUserSOC.AssignDefaultValue( _defaultMediumIfBelowUserSOC );
            }
            if ( this.AutoDisconnectTime.IsNumericTypeDefault )
            {
                this.AutoDisconnectTime.AssignDefaultValue( _defaultBatteryAutoDisconnectTime );
            }
        }

        public List<SystemParameterPair> PairWith( BatteryControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Dead Flat If Below Reported SOC", this.DeadFlatIfBelowReportedSOC, parameters.DeadFlatIfBelowReportedSOC, "Battery Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Flat If Below Reported SOC", this.FlatIfBelowReportedSOC, parameters.FlatIfBelowReportedSOC, "Battery Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Full If Below Reported SOC", this.FullIfBelowReportedSOC, parameters.FullIfBelowReportedSOC, "Battery Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Low If Below User SOC", this.LowIfBelowUserSOC, parameters.LowIfBelowUserSOC, "Battery Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Medium If Below User SOC", this.MediumIfBelowUserSOC, parameters.MediumIfBelowUserSOC, "Battery Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Auto Diconnect Time", this.AutoDisconnectTime, parameters.AutoDisconnectTime, "Battery Control" ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultDeadFlatIfBelowReportedSOC = (PercentageShortish)ParameterDefaults.NumericDefault<PercentageShortish, PercentageShortish.Values>( "BatteryChargeLevel", "DeadFlatIfBelowReportedSOC" );

            _defaultFlatIfBelowReportedSOC = (PercentageShortish)ParameterDefaults.NumericDefault<PercentageShortish, PercentageShortish.Values>( "BatteryChargeLevel", "FlatIfBelowReportedSOC" );

            _defaultFullIfBelowReportedSOC = (PercentageShortish)ParameterDefaults.NumericDefault<PercentageShortish, PercentageShortish.Values>( "BatteryChargeLevel", "FullIfBelowReportedSOC" );

            _defaultLowIfBelowUserSOC = (PercentageShortish)ParameterDefaults.NumericDefault<PercentageShortish, PercentageShortish.Values>( "BatteryChargeLevel", "LowIfBelowUserSOC" );

            _defaultMediumIfBelowUserSOC = (PercentageShortish)ParameterDefaults.NumericDefault<PercentageShortish, PercentageShortish.Values>( "BatteryChargeLevel", "MediumIfBelowUserSOC" );

            _defaultBatteryAutoDisconnectTime = (TimeIntervalUltraHigh)ParameterDefaults.NumericDefault<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( "ElectricalControlSystem", "AutoDisconnectTime" );
        }
    }
}