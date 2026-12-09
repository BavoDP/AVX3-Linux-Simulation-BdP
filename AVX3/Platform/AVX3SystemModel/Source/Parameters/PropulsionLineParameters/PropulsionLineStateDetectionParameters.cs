using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters (ThrustDetectionMethod has been deprecated and is not used)
namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineStateDetectionParameters
    {
        private const bool _Trace = true;

        private const ThrustDetectionMethod _DefaultThrustDetectionMethod = HamJet.Types.HJTypes.ThrustDetectionMethod.JetShaftRPMInput;
        private static HydraulicPowerDetectionMethod _defaultHydraulicPowerDetectionMethod;
        private static RPM _defaultJetShaftSpeedThreshold;
        private static PressureShort _defaultJetHydraulicOilPressureThreshold;
        private static TimeInterval _defaultCheckEngineStateDelay;
        private static TimeInterval _defaultHydraulicPowerTimeThreshold;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PropulsionLineStateDetectionParameters()
        {
            SetDefaultValues();
            this.ThrustDetectionMethod = new EnumDataValue<ThrustDetectionMethod>( _DefaultThrustDetectionMethod );
            this.HydraulicPowerDetectionMethod = new EnumDataValue<HydraulicPowerDetectionMethod>( _defaultHydraulicPowerDetectionMethod );
            this.JetShaftSpeedThreshold = new NumericDataValue<RPM, RPM.Values>( _defaultJetShaftSpeedThreshold );
            this.JetHydraulicOilPressureThreshold = new NumericDataValue<PressureShort, PressureShort.Values>( _defaultJetHydraulicOilPressureThreshold );
            this.CheckEngineStateDelay = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultCheckEngineStateDelay );
            this.HydraulicPowerTimeThreshold = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultHydraulicPowerTimeThreshold );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ThrustDetectionMethod" )]
        public EnumDataValue<ThrustDetectionMethod> ThrustDetectionMethod { get; set; }

        [XmlElement( "HydraulicPowerDetectionMethod" )]
        public EnumDataValue<HydraulicPowerDetectionMethod> HydraulicPowerDetectionMethod { get; set; }

        [XmlElement( "JetShaftSpeedThreshold" )]
        public NumericDataValue<RPM, RPM.Values> JetShaftSpeedThreshold { get; set; }

        [XmlElement( "JetHydraulicOilPressureThreshold" )]
        public NumericDataValue<PressureShort, PressureShort.Values> JetHydraulicOilPressureThreshold { get; set; }

        [XmlElement( "CheckEngineStateDelay" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> CheckEngineStateDelay { get; set; }

        [XmlElement( "HydraulicPowerTimeThreshold" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> HydraulicPowerTimeThreshold { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.HydraulicPowerDetectionMethod.IsEnumDefault )
            {
                this.HydraulicPowerDetectionMethod.AssignDefaultValue( _defaultHydraulicPowerDetectionMethod );
            }

            if ( this.JetShaftSpeedThreshold.IsNumericTypeDefault )
            {
                this.JetShaftSpeedThreshold.AssignDefaultValue( _defaultJetShaftSpeedThreshold );
            }

            if ( this.JetHydraulicOilPressureThreshold.IsNumericTypeDefault )
            {
                this.JetHydraulicOilPressureThreshold.AssignDefaultValue( _defaultJetHydraulicOilPressureThreshold );
            }

            if ( this.CheckEngineStateDelay.IsNumericTypeDefault )
            {
                this.CheckEngineStateDelay.AssignDefaultValue( _defaultCheckEngineStateDelay );
            }

            if ( this.HydraulicPowerTimeThreshold.IsNumericTypeDefault )
            {
                this.HydraulicPowerTimeThreshold.AssignDefaultValue( _defaultHydraulicPowerTimeThreshold );
            }
        }

        public List<SystemParameterPair> PairWith( PropulsionLineStateDetectionParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>
            {
                new SystemParameterPair( "HydraulicPowerDetectionMethod", this.HydraulicPowerDetectionMethod, parameters.HydraulicPowerDetectionMethod, "Propulsion-line State Detection" ),
                new SystemParameterPair( "JetShaftSpeedThreshold", this.JetShaftSpeedThreshold, parameters.JetShaftSpeedThreshold ),
                new SystemParameterPair( "JetHydraulicOilPressureThreshold", this.JetHydraulicOilPressureThreshold, parameters.JetHydraulicOilPressureThreshold ),
                new SystemParameterPair( "CheckEngineStateDelay", this.CheckEngineStateDelay, parameters.CheckEngineStateDelay ),
                new SystemParameterPair( "HydraulicPowerTimeThreshold", this.HydraulicPowerTimeThreshold, parameters.HydraulicPowerTimeThreshold )
            };

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultHydraulicPowerDetectionMethod = ParameterDefaults.EnumDefault<HydraulicPowerDetectionMethod>( "PropulsionLineStateDetection", "HydraulicPowerDetectionMethod" );

            _defaultJetShaftSpeedThreshold = (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "PropulsionLineStateDetection", "JetShaftSpeedThreshold" );

            _defaultJetHydraulicOilPressureThreshold = ( PressureShort)ParameterDefaults.NumericDefault<PressureShort, PressureShort.Values>( "PropulsionLineStateDetection", "JetHydraulicOilPressureThreshold" );

            _defaultCheckEngineStateDelay = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "PropulsionLineStateDetection", "CheckEngineStateDelay" );

            _defaultHydraulicPowerTimeThreshold = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "PropulsionLineStateDetection", "HydraulicPowerTimeThreshold" );
        }
    }
}
