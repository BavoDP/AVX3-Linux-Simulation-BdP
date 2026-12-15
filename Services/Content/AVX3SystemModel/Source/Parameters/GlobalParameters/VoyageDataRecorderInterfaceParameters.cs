using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Models.Support;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Types.NMEA0183Types;
using System.ComponentModel;
using System.Reflection;
using System.Linq;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VoyageDataRecorderInterfaceParameters
    {
        private const bool _Trace = true;

        private static FrequencyHigh _defaultBaudRate;
        private static VoyageDataReportMode _defaultVoyageDataReportMode;
        private static TalkerID _defaultTalkerIdentifier;

        private static VoyageDataSentenceRate _defaultALRAlarmSentenceRate;
        private static VoyageDataSentenceRate _defaultPRCPropulsionRemoteControlSentenceRate;
        private static VoyageDataSentenceRate _defaultRPMRevolutionPerMinuteSentenceRate;
        private static VoyageDataSentenceRate _defaultRORRudderOrderAngleSentenceRate;
        private static VoyageDataSentenceRate _defaultRSARudderSensorAngleSentenceRate;
        private static VoyageDataSentenceRate _defaultXDRJetBearingOilSwitchTempSentenceRate;
        private static VoyageDataSentenceRate _defaultXDRJetBearingOilPT100TempSentenceRate;
        private static VoyageDataSentenceRate _defaultXDRJetHydraulicOilSentenceRate;
        private static VoyageDataSentenceRate _defaultXDRFeedbackSentenceRate;
        private static VoyageDataSentenceRate _defaultXDRDemandSentenceRate;
        private static VoyageDataSentenceRate _defaultZDATimeAndDateSentenceRate;
        private static VoyageDataSentenceRate _defaultFLTActiveFaultSentenceRate;
        private static VoyageDataSentenceRate _defaultJSNJetSensorDataSentenceRate;
        private static VoyageDataSentenceRate _defaultRRCJetSteeringDemandSentenceRate;
        private static VoyageDataSentenceRate _defaultRSXJetSteeringFeedbackSentenceRate;
        private static VoyageDataSentenceRate _defaultSMPStationMappingSentenceRate;
        private static VoyageDataSentenceRate _defaultSVRSystemVersionSentenceRate;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VoyageDataRecorderInterfaceParameters()
        {
            SetDefaultValues();
            this.BaudRate = new NumericDataValue<FrequencyHigh, FrequencyHigh.Values>( _defaultBaudRate );
            this.TalkerIdentifier = new EnumDataValue<TalkerID>( _defaultTalkerIdentifier );
            this.ReportMode = new EnumDataValue<VoyageDataReportMode>( _defaultVoyageDataReportMode );

            // Sentences
            this.ALRAlarmSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultALRAlarmSentenceRate );
            this.PRCPropulsionRemoteControlSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultPRCPropulsionRemoteControlSentenceRate );
            this.RPMRevolutionPerMinuteSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultRPMRevolutionPerMinuteSentenceRate );
            this.RORRudderOrderAngleSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultRORRudderOrderAngleSentenceRate );
            this.RSARudderSensorAngleSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultRSARudderSensorAngleSentenceRate );
            this.XDRJetBearingOilSwitchTempSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultXDRJetBearingOilSwitchTempSentenceRate );
            this.XDRJetBearingOilPT100TempSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultXDRJetBearingOilPT100TempSentenceRate );
            this.XDRJetHydraulicOilSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultXDRJetHydraulicOilSentenceRate );
            this.XDRFeedbackSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultXDRFeedbackSentenceRate );
            this.XDRDemandSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultXDRDemandSentenceRate );
            this.ZDATimeAndDateSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultZDATimeAndDateSentenceRate );
            this.FLTActiveFaultSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultFLTActiveFaultSentenceRate );
            this.JSNJetSensorDataSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultJSNJetSensorDataSentenceRate );
            this.RRCJetSteeringDemandSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultRRCJetSteeringDemandSentenceRate );
            this.RSXJetSteeringFeedbackSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultRSXJetSteeringFeedbackSentenceRate );
            this.SMPStationMappingSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultSMPStationMappingSentenceRate );
            this.SVRSystemVersionSentenceRate = new EnumDataValue<VoyageDataSentenceRate>( _defaultSVRSystemVersionSentenceRate );

            // Provide a list of property names for all sentence rates
            this.Sentences = new string[] { nameof( this.ALRAlarmSentenceRate ),
                                            nameof( this.PRCPropulsionRemoteControlSentenceRate ),
                                            nameof( this.RPMRevolutionPerMinuteSentenceRate ),
                                            nameof( this.RORRudderOrderAngleSentenceRate ),
                                            nameof( this.RSARudderSensorAngleSentenceRate ),
                                            nameof( this.XDRJetBearingOilSwitchTempSentenceRate ),
                                            nameof( this.XDRJetBearingOilPT100TempSentenceRate ),
                                            nameof( this.XDRJetHydraulicOilSentenceRate ),
                                            nameof( this.XDRFeedbackSentenceRate ),
                                            nameof( this.XDRDemandSentenceRate ),
                                            nameof( this.ZDATimeAndDateSentenceRate ),
                                            nameof( this.FLTActiveFaultSentenceRate ),
                                            nameof( this.JSNJetSensorDataSentenceRate ),
                                            nameof( this.RRCJetSteeringDemandSentenceRate ),
                                            nameof( this.RSXJetSteeringFeedbackSentenceRate ),
                                            nameof( this.SMPStationMappingSentenceRate ),
                                            nameof( this.SVRSystemVersionSentenceRate ) };
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        // PENDING CAP - The following are now PG parameters and can be deleted - however the GetSentenceDescription()/UpdateSentenceRate() may need to be refactored too
        [XmlElement( "BaudRate" )]
        public NumericDataValue<FrequencyHigh, FrequencyHigh.Values> BaudRate { get; set; }

        [XmlElement( "TalkerID" )]
        public EnumDataValue<TalkerID> TalkerIdentifier { get; set; }

        [XmlElement( "ReportMode" )]
        public EnumDataValue<VoyageDataReportMode> ReportMode { get; set; }

        [Description( "ALR Alarm" )]
        [XmlElement( "ALRAlarmSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> ALRAlarmSentenceRate { get; set; }

        [Description( "PRC Propulsion Remote Control" )]
        [XmlElement( "PRCPropulsionRemoteControlSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> PRCPropulsionRemoteControlSentenceRate { get; set; }

        [Description( "RPM Revolution Per Minute" )]
        [XmlElement( "RPMRevolutionPerMinuteSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> RPMRevolutionPerMinuteSentenceRate { get; set; }

        [Description( "ROR Rudder Order Angle" )]
        [XmlElement( "RORRudderOrderAngleSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> RORRudderOrderAngleSentenceRate { get; set; }

        [Description( "RSA Rudder Sensor Angle" )]
        [XmlElement( "RSARudderSensorAngleSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> RSARudderSensorAngleSentenceRate { get; set; }

        [Description( "XDR Jet Bearing Oil Switch Temp" )]
        [XmlElement( "XDRJetBearingOilSwitchTempSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> XDRJetBearingOilSwitchTempSentenceRate { get; set; }

        [Description( "XDR Jet Bearing Oil PT100 Temp" )]
        [XmlElement( "XDRJetBearingOilPT100TempSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> XDRJetBearingOilPT100TempSentenceRate { get; set; }

        [Description( "XDR Jet Hydraulic Oil" )]
        [XmlElement( "XDRJetHydraulicOilSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> XDRJetHydraulicOilSentenceRate { get; set; }

        [Description( "XDR Feedback" )]
        [XmlElement( "XDRFeedbackSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> XDRFeedbackSentenceRate { get; set; }

        [Description( "XDR Demand" )]
        [XmlElement( "XDRDemandSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> XDRDemandSentenceRate { get; set; }

        [Description( "ZDA Time And Date" )]
        [XmlElement( "ZDATimeAndDateSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> ZDATimeAndDateSentenceRate { get; set; }

        [Description( "FLT Active Fault" )]
        [XmlElement( "FLTActiveFaultSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> FLTActiveFaultSentenceRate { get; set; }

        [Description( "JSN Jet Sensor Data" )]
        [XmlElement( "JSNJetSensorDataSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> JSNJetSensorDataSentenceRate { get; set; }

        [Description( "RRC Jet Steering Demand" )]
        [XmlElement( "RRCJetSteeringDemandSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> RRCJetSteeringDemandSentenceRate { get; set; }

        [Description( "RSX Jet Steering Feedback" )]
        [XmlElement( "RSXJetSteeringFeedbackSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> RSXJetSteeringFeedbackSentenceRate { get; set; }

        [Description( "SMP Station Mapping" )]
        [XmlElement( "SMPStationMappingSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> SMPStationMappingSentenceRate { get; set; }

        [Description( "SVR System Version" )]
        [XmlElement( "SVRSystemVersionSentenceRate" )]
        public EnumDataValue<VoyageDataSentenceRate> SVRSystemVersionSentenceRate { get; set; }

        // PENDING: AVX3_R1_MISC_033_External Interfaces.xlsx: not fully defined for AVX
        //[Description( "FFI Fire Fighting" )]
        //[XmlElement( "FFIFireFighting" )]
        //public EnumDataValue<VoyageDataSentenceRate> FFIFireFighting { get; set; }

        [XmlIgnore()]
        public string[] Sentences { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.BaudRate.IsNumericTypeDefault )
            {
                this.BaudRate.AssignDefaultValue( _defaultBaudRate );
            }

            if ( this.ReportMode.IsEnumDefault )
            {
                this.ReportMode.AssignDefaultValue( _defaultVoyageDataReportMode );
            }

            if ( this.TalkerIdentifier.IsEnumDefault )
            {
                this.TalkerIdentifier.AssignDefaultValue( _defaultTalkerIdentifier );
            }

            this.UpdateDefaultedSentenceRateParameter( this.ALRAlarmSentenceRate, _defaultALRAlarmSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.PRCPropulsionRemoteControlSentenceRate, _defaultPRCPropulsionRemoteControlSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.RPMRevolutionPerMinuteSentenceRate, _defaultRPMRevolutionPerMinuteSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.RORRudderOrderAngleSentenceRate, _defaultRORRudderOrderAngleSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.XDRJetBearingOilSwitchTempSentenceRate, _defaultXDRJetBearingOilSwitchTempSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.XDRJetBearingOilPT100TempSentenceRate, _defaultXDRJetBearingOilPT100TempSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.XDRJetHydraulicOilSentenceRate, _defaultXDRJetHydraulicOilSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.XDRFeedbackSentenceRate, _defaultXDRFeedbackSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.XDRDemandSentenceRate, _defaultXDRDemandSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.ZDATimeAndDateSentenceRate, _defaultZDATimeAndDateSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.FLTActiveFaultSentenceRate, _defaultFLTActiveFaultSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.JSNJetSensorDataSentenceRate, _defaultJSNJetSensorDataSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.RRCJetSteeringDemandSentenceRate, _defaultRRCJetSteeringDemandSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.RSXJetSteeringFeedbackSentenceRate, _defaultRSXJetSteeringFeedbackSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.SMPStationMappingSentenceRate, _defaultSMPStationMappingSentenceRate );
            this.UpdateDefaultedSentenceRateParameter( this.SVRSystemVersionSentenceRate, _defaultSVRSystemVersionSentenceRate );
        }

        public List<SystemParameterPair> PairWith( VoyageDataRecorderInterfaceParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Baud Rate", this.BaudRate, parameters.BaudRate, "Recorder Interface" ) );
            parameterPairs.Add( new SystemParameterPair( "Talker ID", this.TalkerIdentifier, parameters.TalkerIdentifier ) );
            parameterPairs.Add( new SystemParameterPair( "Report Mode", this.ReportMode, parameters.ReportMode ) );

            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription(nameof(this.ALRAlarmSentenceRate)), this.ALRAlarmSentenceRate, parameters.ALRAlarmSentenceRate, "Sentence Rate" ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.PRCPropulsionRemoteControlSentenceRate ) ), this.PRCPropulsionRemoteControlSentenceRate, parameters.PRCPropulsionRemoteControlSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.RPMRevolutionPerMinuteSentenceRate ) ), this.RPMRevolutionPerMinuteSentenceRate, parameters.RPMRevolutionPerMinuteSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.RORRudderOrderAngleSentenceRate ) ), this.RORRudderOrderAngleSentenceRate, parameters.RORRudderOrderAngleSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.XDRJetBearingOilSwitchTempSentenceRate ) ), this.XDRJetBearingOilSwitchTempSentenceRate, parameters.XDRJetBearingOilSwitchTempSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.XDRJetBearingOilPT100TempSentenceRate ) ), this.XDRJetBearingOilPT100TempSentenceRate, parameters.XDRJetBearingOilPT100TempSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.XDRJetHydraulicOilSentenceRate ) ), this.XDRJetHydraulicOilSentenceRate, parameters.XDRJetHydraulicOilSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.XDRFeedbackSentenceRate ) ), this.XDRFeedbackSentenceRate, parameters.XDRFeedbackSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.XDRDemandSentenceRate ) ), this.XDRDemandSentenceRate, parameters.XDRDemandSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.FLTActiveFaultSentenceRate ) ), this.FLTActiveFaultSentenceRate, parameters.FLTActiveFaultSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.JSNJetSensorDataSentenceRate ) ), this.JSNJetSensorDataSentenceRate, parameters.JSNJetSensorDataSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.RRCJetSteeringDemandSentenceRate ) ), this.RRCJetSteeringDemandSentenceRate, parameters.RRCJetSteeringDemandSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.RSXJetSteeringFeedbackSentenceRate ) ), this.RSXJetSteeringFeedbackSentenceRate, parameters.RSXJetSteeringFeedbackSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.SMPStationMappingSentenceRate ) ), this.SMPStationMappingSentenceRate, parameters.SMPStationMappingSentenceRate ) );
            parameterPairs.Add( new SystemParameterPair( this.GetSentenceDescription( nameof( this.SVRSystemVersionSentenceRate ) ), this.SVRSystemVersionSentenceRate, parameters.SVRSystemVersionSentenceRate ) );

            return parameterPairs;
        }

        public string GetSentenceDescription( string sentencePropertyName )
        {
            string sentenceDescription = "Unknown";
            PropertyInfo sentenceProperty = typeof( VoyageDataRecorderInterfaceParameters ).GetProperty( sentencePropertyName );
            if ( sentenceProperty != null )
            {
                DescriptionAttribute[] descriptionAttribute = ( DescriptionAttribute[] )sentenceProperty.GetCustomAttributes( typeof( DescriptionAttribute ), false );
                if ( descriptionAttribute.Length > 0 )
                {
                    sentenceDescription = descriptionAttribute[0].Description;
                }
            }

            return sentenceDescription;
        }

        public void UpdateSentenceRate( string sentenceDescription, VoyageDataSentenceRate newRate )
        {
            PropertyInfo sentenceRate = typeof( VoyageDataRecorderInterfaceParameters ).GetProperties()
                                                                                       .FirstOrDefault( x => ( x.GetCustomAttribute<DescriptionAttribute>()?.Description == sentenceDescription ) );
            sentenceRate?.SetValue( this, new EnumDataValue<VoyageDataSentenceRate>( newRate ) );
        }

        private static void SetDefaultValues( )
        {
            _defaultBaudRate = (FrequencyHigh)ParameterDefaults.NumericDefault<FrequencyHigh, FrequencyHigh.Values>( "VoyageDataRecorderInterface", "BaudRate" );

            _defaultVoyageDataReportMode = ParameterDefaults.EnumDefault<VoyageDataReportMode>( "VoyageDataRecorderInterface", "ReportMode" );

            _defaultTalkerIdentifier = ParameterDefaults.EnumDefault<TalkerID>( "VoyageDataRecorderInterface", "TalkerIdentifier" );

            _defaultALRAlarmSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "ALRAlarmRate" );

            _defaultPRCPropulsionRemoteControlSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "PRCPropulsionRemoteControlRate" );

            _defaultRPMRevolutionPerMinuteSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "RPMRevolutionPerMinuteRate" );

            _defaultRORRudderOrderAngleSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "RORRudderOrderAngleRate" );

            _defaultRSARudderSensorAngleSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "RSARudderSensorAngleRate" );

            _defaultXDRJetBearingOilSwitchTempSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "XDRJetBearingOilSwitchTempRate" );

            _defaultXDRJetBearingOilPT100TempSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "XDRJetBearingOilPT100TempRate" );

            _defaultXDRJetHydraulicOilSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "XDRJetHydraulicOilRate" );

            _defaultXDRFeedbackSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "XDRFeedbackRate" );

            _defaultXDRDemandSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "XDRDemandRate" );

            _defaultZDATimeAndDateSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "ZDATimeAndDateRate" );

            _defaultFLTActiveFaultSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "FLTActiveFaultRate" );

            _defaultJSNJetSensorDataSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "JSNJetSensorDataRate" );

            _defaultRRCJetSteeringDemandSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "RRCJetSteeringDemandRate" );

            _defaultRSXJetSteeringFeedbackSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "RSXJetSteeringFeedbackRate" );

            _defaultSMPStationMappingSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "SMPStationMappingRate" );

            _defaultSVRSystemVersionSentenceRate = ParameterDefaults.EnumDefault<VoyageDataSentenceRate>( "VoyageDataRecorderInterface", "SVRSystemVersionRate" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void UpdateDefaultedSentenceRateParameter( EnumDataValue<VoyageDataSentenceRate> rateParameter, VoyageDataSentenceRate defaultRate )
        {
            if ( rateParameter.IsEnumDefault )
            {
                rateParameter.AssignDefaultValue( defaultRate );
            }
        }
    }
}