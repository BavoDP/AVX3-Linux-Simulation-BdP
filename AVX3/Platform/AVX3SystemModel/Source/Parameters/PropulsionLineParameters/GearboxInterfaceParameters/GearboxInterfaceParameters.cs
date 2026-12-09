using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters - excepting BackflushOutputIsFitted, which needs to be sorted (see below)
// PENDING CAP - AuxiliaryClutchIsFitted, AuxiliaryClutchFeedbackIsFitted, DriveRatio, BackflushRatio, AuxiliaryRatio need to be CAPified
namespace HamJet.Models.SystemModels.AVX3
{
    public class GearboxInterfaceParameters
    {
        private const bool _Trace = true;

        private const RPM.Values _DefaultEngineRPMEngageLimit = RPM.Values.NotFitted; //PENDING: At Dart Release not implemented by AVX System code
        private const RPM.Values _DefaultEngineRPMDisengageLimit = RPM.Values.NotFitted; //PENDING: At Dart Release not implemented by AVX System code
        private static PercentageUnipolar _defaultThrottleOutputEngageLimit;
        private static PercentageUnipolar _defaultThrottleOutputDisengageLimit;
        private static PercentageUnipolar _defaultRemoteDriveIdleThrottleJack;
        private static Current _defaultEngagedThreshold;
        private static bool _defaultGearboxControlAvailableWhileEngineInLocal;
        private static bool _defaultDriveOutputIsFitted;
        private static bool _defaultNeutralOutputIsFitted;
        private static bool _defaultBackflushOutputIsFitted;
        private const bool _DefaultAuxiliaryClutchOutputIsFitted = false;
        private static bool _defaultFeedbackIsInverted;
        private static bool _defaultDriveFeedbackIsFitted;
        private static bool _defaultNeutralFeedbackIsFitted;
        private static bool _defaultBackflushFeedbackIsFitted;
        private const bool _DefaultAuxiliaryClutchFeedbackIsFitted = false;
        private static TimeInterval _defaultSimulatedFeedbackTime;
        private static bool _defaultShiftInhibit1InputIsInverted;
        private static bool _defaultShiftInhibit2InputIsInverted;
        private static GearboxFeedbackSource _defaultGearboxFeedback1;
        private static GearboxFeedbackSource _defaultGearboxFeedback2;
        private static bool _defaultBackflushIsFitted;
        private static bool _defaultElectricBackflushIsFitted;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GearboxInterfaceParameters()
        {
            SetDefaultValues();
            this.EngineRPMEngageLimit = new NumericDataValue<RPM, RPM.Values>( _DefaultEngineRPMEngageLimit );
            this.EngineRPMDisengageLimit = new NumericDataValue<RPM, RPM.Values>( _DefaultEngineRPMDisengageLimit );
            this.ThrottleOutputEngageLimit = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultThrottleOutputEngageLimit );
            this.ThrottleOutputDisengageLimit = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultThrottleOutputDisengageLimit );
            this.RemoteDriveIdleThrottleJack = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultRemoteDriveIdleThrottleJack );
            this.DriveEngagedThreshold = new NumericDataValue<Current, Current.Values>( _defaultEngagedThreshold );
            this.NeutralEngagedThreshold = new NumericDataValue<Current, Current.Values>( _defaultEngagedThreshold );
            this.BackflushEngagedThreshold = new NumericDataValue<Current, Current.Values>( _defaultEngagedThreshold );
            this.AuxiliaryClutchEngagedThreshold = new NumericDataValue<Current, Current.Values>( _defaultEngagedThreshold );
            this.RemoteGearboxControlAvailableWhileEngineInLocal = new BooleanDataValue(_defaultGearboxControlAvailableWhileEngineInLocal);
            this.BackupGearboxControlAvailableWhileEngineInLocal = new BooleanDataValue(_defaultGearboxControlAvailableWhileEngineInLocal);
            this.LocalGearboxControlAvailableWhileEngineInLocal = new BooleanDataValue(_defaultGearboxControlAvailableWhileEngineInLocal);
            this.DriveRatio = new NumericDataValue<RatioHigh, RatioHigh.Values>();
            this.BackflushRatio = new NumericDataValue<RatioHigh, RatioHigh.Values>();
            this.AuxiliaryRatio = new NumericDataValue<RatioHigh, RatioHigh.Values>();
            this.DriveOutputIsFitted = new BooleanDataValue( _defaultDriveOutputIsFitted );
            this.NeutralOutputIsFitted = new BooleanDataValue( _defaultNeutralOutputIsFitted );
            this.BackflushOutputIsFitted = new BooleanDataValue( _defaultBackflushOutputIsFitted );
            this.AuxiliaryClutchOutputIsFitted = new BooleanDataValue( _DefaultAuxiliaryClutchOutputIsFitted );
            this.FeedbackIsInverted = new BooleanDataValue( _defaultFeedbackIsInverted );
            this.DriveFeedbackIsFitted = new BooleanDataValue( _defaultDriveFeedbackIsFitted );
            this.NeutralFeedbackIsFitted = new BooleanDataValue( _defaultNeutralFeedbackIsFitted );
            this.BackflushFeedbackIsFitted = new BooleanDataValue( _defaultBackflushFeedbackIsFitted );
            this.AuxiliaryClutchFeedbackIsFitted = new BooleanDataValue( _DefaultAuxiliaryClutchFeedbackIsFitted );
            this.SimulatedFeedbackEngageTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSimulatedFeedbackTime );
            this.SimulatedFeedbackDisengageTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSimulatedFeedbackTime );
            this.ShiftInhibit1InputIsInverted = new BooleanDataValue( _defaultShiftInhibit1InputIsInverted );
            this.ShiftInhibit2InputIsInverted = new BooleanDataValue( _defaultShiftInhibit2InputIsInverted );
            this.GearboxFeedback1 = new EnumDataValue<GearboxFeedbackSource>( _defaultGearboxFeedback1 );
            this.GearboxFeedback2 = new EnumDataValue<GearboxFeedbackSource>( _defaultGearboxFeedback2 );
            this.BackflushIsFitted = new BooleanDataValue( _defaultBackflushIsFitted );
            this.ElectricBackflushIsFitted = new BooleanDataValue( _defaultElectricBackflushIsFitted );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "DriveOutputIsFitted" )]
        public BooleanDataValue DriveOutputIsFitted { get; set; }

        [XmlElement( "NeutralOutputIsFitted" )]
        public BooleanDataValue NeutralOutputIsFitted { get; set; }

        // PENDING CAP: This is still in use and needs to be discontinued - see HLDM#726
        [XmlElement( "BackflushOutputIsFitted" )]
        public BooleanDataValue BackflushOutputIsFitted { get; set; }

        // PENDING CAP: This is still in use and needs to be discontinued - see HLDM#726
        [XmlElement( "AuxiliaryClutchOutputIsFitted" )]
        public BooleanDataValue AuxiliaryClutchOutputIsFitted { get; set; }

        [XmlElement( "FeedbackIsInverted" )]
        public BooleanDataValue FeedbackIsInverted { get; set; }

        [XmlElement( "DriveFeedbackIsFitted" )]
        public BooleanDataValue DriveFeedbackIsFitted { get; set; }

        [XmlElement( "NeutralFeedbackIsFitted" )]
        public BooleanDataValue NeutralFeedbackIsFitted { get; set; }

        [XmlElement( "BackflushFeedbackIsFitted" )]
        public BooleanDataValue BackflushFeedbackIsFitted { get; set; }

        [XmlElement( "AuxiliaryClutchFeedbackIsFitted" )]
        public BooleanDataValue AuxiliaryClutchFeedbackIsFitted { get; set; }

        [XmlElement( "SimulatedFeedbackEngageTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> SimulatedFeedbackEngageTime { get; set; }

        [XmlElement( "SimulatedFeedbackDisengageTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> SimulatedFeedbackDisengageTime { get; set; }

        [XmlElement( "ShiftInhibit1InputIsInverted" )]
        public BooleanDataValue ShiftInhibit1InputIsInverted { get; set; }

        [XmlElement( "ShiftInhibit2InputIsInverted" )]
        public BooleanDataValue ShiftInhibit2InputIsInverted { get; set; }

        [XmlElement( "EngineRPMEngageLimit" )]
        public NumericDataValue<RPM, RPM.Values> EngineRPMEngageLimit { get; set; }

        [XmlElement( "EngineRPMDisengageLimit" )]
        public NumericDataValue<RPM, RPM.Values> EngineRPMDisengageLimit { get; set; }

        [XmlElement( "ThrottleOutputEngageLimit" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> ThrottleOutputEngageLimit { get; set; }

        [XmlElement( "ThrottleOutputDisengageLimit" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> ThrottleOutputDisengageLimit { get; set; }

        [XmlElement( "RemoteDriveIdleThrottleJack" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> RemoteDriveIdleThrottleJack { get; set; }

        [XmlElement( "DriveEngagedThreshold" )]
        public NumericDataValue<Current, Current.Values> DriveEngagedThreshold { get; set; }

        [XmlElement( "NeutralEngagedThreshold" )]
        public NumericDataValue<Current, Current.Values> NeutralEngagedThreshold { get; set; }

        [XmlElement( "BackflushEngagedThreshold" )]
        public NumericDataValue<Current, Current.Values> BackflushEngagedThreshold { get; set; }

        [XmlElement( "AuxiliaryClutchEngagedThreshold" )]
        public NumericDataValue<Current, Current.Values> AuxiliaryClutchEngagedThreshold { get; set; }

        [XmlElement( "BackflushIsFitted" )]
        public BooleanDataValue BackflushIsFitted { get; set; }

        [XmlElement( "ElectricBackflushIsFitted" )]
        public BooleanDataValue ElectricBackflushIsFitted { get; set; }

        //This is for older node records (pre v12) to convert the output booleans back into the original enum
        public GearboxOutputType OutputType
        {
            get
            {
                if ( this.DriveOutputIsFitted.Value && this.NeutralOutputIsFitted.Value && this.BackflushOutputIsFitted.Value )
                {
                    return GearboxOutputType.ThreeSolenoid;
                }
                else if ( this.DriveOutputIsFitted.Value && !this.NeutralOutputIsFitted.Value && this.BackflushOutputIsFitted.Value )
                {
                    return GearboxOutputType.TwoSolenoid;
                }
                else if ( this.DriveOutputIsFitted.Value && !this.NeutralOutputIsFitted.Value && !this.BackflushOutputIsFitted.Value )
                {
                    return GearboxOutputType.OneSolenoid;
                }
                return GearboxOutputType.NotFitted;
            }
        }

        [XmlElement("RemoteGearboxControlAvailableWhileEngineInLocal")]
        public BooleanDataValue RemoteGearboxControlAvailableWhileEngineInLocal { get; set; }

        [XmlElement("BackupGearboxControlAvailableWhileEngineInLocal")]
        public BooleanDataValue BackupGearboxControlAvailableWhileEngineInLocal { get; set; }

        [XmlElement("LocalGearboxControlAvailableWhileEngineInLocal")]
        public BooleanDataValue LocalGearboxControlAvailableWhileEngineInLocal { get; set; }

        //This is for older node records (pre v13) to convert the feedback booleans back into the original enum
        public GearboxFeedbackType FeedbackType
        {
            get
            {
                if ( !this.NeutralFeedbackIsFitted.Value && !this.DriveFeedbackIsFitted.Value && !this.BackflushFeedbackIsFitted.Value )
                {
                    return GearboxFeedbackType.Simulated;
                }
                else if ( this.NeutralFeedbackIsFitted.Value && !this.DriveFeedbackIsFitted.Value && !this.BackflushFeedbackIsFitted.Value )
                {
                    return GearboxFeedbackType.OneSignal;
                }
                else if ( this.DriveFeedbackIsFitted.Value && this.BackflushFeedbackIsFitted.Value && !this.NeutralFeedbackIsFitted.Value )
                {
                    return GearboxFeedbackType.TwoSignal;
                }
                return GearboxFeedbackType.NotFitted;
            }
        }

        [XmlElement( "GearboxFeedback1" )]
        public EnumDataValue<GearboxFeedbackSource> GearboxFeedback1 { get; set; }

        [XmlElement( "GearboxFeedback2" )]
        public EnumDataValue<GearboxFeedbackSource> GearboxFeedback2 { get; set; }

        [XmlElement( "DriveRatio" )]
        public NumericDataValue<RatioHigh, RatioHigh.Values> DriveRatio { get; set; }

        [XmlElement( "BackflushRatio" )]
        public NumericDataValue<RatioHigh, RatioHigh.Values> BackflushRatio { get; set; }

        [XmlElement( "AuxiliaryRatio" )]
        public NumericDataValue<RatioHigh, RatioHigh.Values> AuxiliaryRatio { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void UpdateDefaultedParameters()
        {
            if ( this.EngineRPMEngageLimit.IsNumericTypeDefault )
            {
                this.EngineRPMEngageLimit.AssignDefaultValue( _DefaultEngineRPMEngageLimit );
            }

            if ( this.EngineRPMDisengageLimit.IsNumericTypeDefault )
            {
                this.EngineRPMDisengageLimit.AssignDefaultValue( _DefaultEngineRPMDisengageLimit );
            }

            if ( this.ThrottleOutputEngageLimit.IsNumericTypeDefault )
            {
                this.ThrottleOutputEngageLimit.AssignDefaultValue( _defaultThrottleOutputEngageLimit );
            }

            if ( this.ThrottleOutputDisengageLimit.IsNumericTypeDefault )
            {
                this.ThrottleOutputDisengageLimit.AssignDefaultValue( _defaultThrottleOutputDisengageLimit );
            }

            if ( this.RemoteDriveIdleThrottleJack.IsNumericTypeDefault )
            {
                this.RemoteDriveIdleThrottleJack.AssignDefaultValue( _defaultRemoteDriveIdleThrottleJack );
            }

            if ( this.DriveEngagedThreshold.IsNumericTypeDefault )
            {
                this.DriveEngagedThreshold.AssignDefaultValue( _defaultEngagedThreshold );
            }

            if ( this.NeutralEngagedThreshold.IsNumericTypeDefault )
            {
                this.NeutralEngagedThreshold.AssignDefaultValue( _defaultEngagedThreshold );
            }

            if ( this.BackflushEngagedThreshold.IsNumericTypeDefault )
            {
                this.BackflushEngagedThreshold.AssignDefaultValue( _defaultEngagedThreshold );
            }

            if (this.RemoteGearboxControlAvailableWhileEngineInLocal.IsBooleanDefault)
            {
                this.RemoteGearboxControlAvailableWhileEngineInLocal.AssignDefaultValue( _defaultGearboxControlAvailableWhileEngineInLocal );
            }

            if (this.BackupGearboxControlAvailableWhileEngineInLocal.IsBooleanDefault)
            {
                this.BackupGearboxControlAvailableWhileEngineInLocal.AssignDefaultValue( _defaultGearboxControlAvailableWhileEngineInLocal );
            }

            if (this.LocalGearboxControlAvailableWhileEngineInLocal.IsBooleanDefault)
            {
                this.LocalGearboxControlAvailableWhileEngineInLocal.AssignDefaultValue( _defaultGearboxControlAvailableWhileEngineInLocal );
            }

            if ( this.DriveOutputIsFitted.IsBooleanDefault )
            {
                this.DriveOutputIsFitted.AssignDefaultValue( _defaultDriveOutputIsFitted );
            }

            if ( this.NeutralOutputIsFitted.IsBooleanDefault )
            {
                this.NeutralOutputIsFitted.AssignDefaultValue( _defaultNeutralOutputIsFitted );
            }

            if ( this.BackflushOutputIsFitted.IsBooleanDefault )
            {
                this.BackflushOutputIsFitted.AssignDefaultValue( _defaultBackflushOutputIsFitted );
            }

            if ( this.FeedbackIsInverted.IsBooleanDefault )
            {
                this.FeedbackIsInverted.AssignDefaultValue( _defaultFeedbackIsInverted );
            }

            if ( this.DriveFeedbackIsFitted.IsBooleanDefault )
            {
                this.DriveFeedbackIsFitted.AssignDefaultValue( _defaultDriveFeedbackIsFitted );
            }

            if ( this.NeutralFeedbackIsFitted.IsBooleanDefault )
            {
                this.NeutralFeedbackIsFitted.AssignDefaultValue( _defaultNeutralFeedbackIsFitted );
            }

            if ( this.BackflushFeedbackIsFitted.IsBooleanDefault )
            {
                this.BackflushFeedbackIsFitted.AssignDefaultValue( _defaultBackflushFeedbackIsFitted );
            }

            if ( this.SimulatedFeedbackEngageTime.IsNumericTypeDefault )
            {
                this.SimulatedFeedbackEngageTime.AssignDefaultValue( _defaultSimulatedFeedbackTime );
            }

            if ( this.SimulatedFeedbackDisengageTime.IsNumericTypeDefault )
            {
                this.SimulatedFeedbackDisengageTime.AssignDefaultValue( _defaultSimulatedFeedbackTime );
            }

            if ( this.ShiftInhibit1InputIsInverted.IsBooleanDefault )
            {
                this.ShiftInhibit1InputIsInverted.AssignDefaultValue( _defaultShiftInhibit1InputIsInverted );
            }

            if ( this.ShiftInhibit2InputIsInverted.IsBooleanDefault )
            {
                this.ShiftInhibit2InputIsInverted.AssignDefaultValue( _defaultShiftInhibit2InputIsInverted );
            }

            if ( this.GearboxFeedback1.IsEnumDefault )
            {
                this.GearboxFeedback1.AssignDefaultValue( _defaultGearboxFeedback1 );
            }

            if ( this.GearboxFeedback2.IsEnumDefault )
            {
                this.GearboxFeedback2.AssignDefaultValue( _defaultGearboxFeedback2 );
            }

            if ( this.BackflushIsFitted.IsBooleanDefault )
            {
                this.BackflushIsFitted.AssignDefaultValue( _defaultBackflushIsFitted );
            }

            if ( this.ElectricBackflushIsFitted.IsBooleanDefault )
            {
                this.ElectricBackflushIsFitted.AssignDefaultValue( _defaultElectricBackflushIsFitted );
            }
        }

        public List<SystemParameterPair> PairWith( GearboxInterfaceParameters parameters, bool electricalSystemIsFitted )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Drive Output Is Fitted", this.DriveOutputIsFitted, parameters.DriveOutputIsFitted, "Gearbox Interface" ) );
            parameterPairs.Add( new SystemParameterPair( "Neutral Output Is Fitted", this.NeutralOutputIsFitted, parameters.NeutralOutputIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "Backflush Output Is Fitted", this.BackflushOutputIsFitted, parameters.BackflushOutputIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "Throttle Output Engage Limit", this.ThrottleOutputEngageLimit, parameters.ThrottleOutputEngageLimit ) );
            parameterPairs.Add( new SystemParameterPair( "Throttle Output Disengage Limit", this.ThrottleOutputDisengageLimit, parameters.ThrottleOutputDisengageLimit ) );
            parameterPairs.Add( new SystemParameterPair( "RemoteDriveIdleThrottleJack", this.RemoteDriveIdleThrottleJack, parameters.RemoteDriveIdleThrottleJack ) );
            parameterPairs.Add( new SystemParameterPair( "Feedback Is Inverted", this.FeedbackIsInverted, parameters.FeedbackIsInverted ) );
            parameterPairs.Add( new SystemParameterPair( "Drive Feedback Is Fitted", this.DriveFeedbackIsFitted, parameters.DriveFeedbackIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "Neutral Feedback Is Fitted", this.NeutralFeedbackIsFitted, parameters.NeutralFeedbackIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "Backflush Feedback Is Fitted", this.BackflushFeedbackIsFitted, parameters.BackflushFeedbackIsFitted ) );
            parameterPairs.Add( new SystemParameterPair( "Gearbox Feedback 1", this.GearboxFeedback1, parameters.GearboxFeedback1 ) );
            parameterPairs.Add( new SystemParameterPair( "Gearbox Feedback 2", this.GearboxFeedback2, parameters.GearboxFeedback2 ) );
            parameterPairs.Add( new SystemParameterPair( "Simulated Feedback Engage Time", this.SimulatedFeedbackEngageTime, parameters.SimulatedFeedbackEngageTime ) );
            parameterPairs.Add( new SystemParameterPair( "Simulated Feedback Disengage Time", this.SimulatedFeedbackDisengageTime, parameters.SimulatedFeedbackDisengageTime ) );
            parameterPairs.Add( new SystemParameterPair( "Shift Inhibit1 Input Is Inverted", this.ShiftInhibit1InputIsInverted, parameters.ShiftInhibit1InputIsInverted ) );
            parameterPairs.Add( new SystemParameterPair( "Shift Inhibit2 Input Is Inverted", this.ShiftInhibit2InputIsInverted, parameters.ShiftInhibit2InputIsInverted ) );
            if ( this.DriveOutputIsFitted.Value == true )
            {
                parameterPairs.Add( new SystemParameterPair( "Drive Engaged Threshold", this.DriveEngagedThreshold, parameters.DriveEngagedThreshold ) );
            }
            if ( this.NeutralOutputIsFitted.Value == true )
            {
                parameterPairs.Add( new SystemParameterPair( "Neutral Engaged Threshold", this.NeutralEngagedThreshold, parameters.NeutralEngagedThreshold ) );
            }
            if ( this.BackflushOutputIsFitted.Value == true )
            {
                parameterPairs.Add( new SystemParameterPair( "Backflush Engaged Threshold", this.BackflushEngagedThreshold, parameters.BackflushEngagedThreshold ) );
            }
            parameterPairs.Add( new SystemParameterPair( "Remote Control Available While Engine In Local", this.RemoteGearboxControlAvailableWhileEngineInLocal, parameters.RemoteGearboxControlAvailableWhileEngineInLocal ) );
            parameterPairs.Add( new SystemParameterPair( "Backup Control Available While Engine In Local", this.BackupGearboxControlAvailableWhileEngineInLocal, parameters.BackupGearboxControlAvailableWhileEngineInLocal ) );
            parameterPairs.Add( new SystemParameterPair( "Local Control Available While Engine In Local", this.LocalGearboxControlAvailableWhileEngineInLocal, parameters.LocalGearboxControlAvailableWhileEngineInLocal ) );

            if ( electricalSystemIsFitted )
            {
                parameterPairs.Add( new SystemParameterPair( "Electric Backflush is Fitted", this.ElectricBackflushIsFitted, parameters.ElectricBackflushIsFitted ) );
            }
            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultRemoteDriveIdleThrottleJack = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleControl", "RemoteDriveIdleThrottleJack" );

            // There are multiple engaged threshold defaults - which should all match - but we only use one here
            _defaultEngagedThreshold = (Current)ParameterDefaults.NumericDefault<Current, Current.Values>( "GearboxInterface", "DriveEngagedThreshold" );
            if ( !_defaultEngagedThreshold.Equals( (Current)ParameterDefaults.NumericDefault<Current, Current.Values>( "GearboxInterface", "NeutralEngagedThreshold" ) ) ||
                !_defaultEngagedThreshold.Equals( (Current)ParameterDefaults.NumericDefault<Current, Current.Values>( "GearboxInterface", "BackflushEngagedThreshold" ) ))
            {
                _defaultEngagedThreshold = new Current( Current.Values.Error );
            }

            // There are multiple gearbox available while engine in local defaults - which should all match - but we only use one here
            _defaultGearboxControlAvailableWhileEngineInLocal = ParameterDefaults.BooleanDefault( "GearboxInterface", "RemoteControlAvailableWhileEngineInLocal" );
            if ( _defaultGearboxControlAvailableWhileEngineInLocal != ParameterDefaults.BooleanDefault( "GearboxInterface", "BackupControlAvailableWhileEngineInLocal" ) ||
                _defaultGearboxControlAvailableWhileEngineInLocal != ParameterDefaults.BooleanDefault( "GearboxInterface", "LocalControlAvailableWhileEngineInLocal" ) )
            {
                _defaultGearboxControlAvailableWhileEngineInLocal = false;
            }

            _defaultDriveOutputIsFitted = ParameterDefaults.BooleanDefault( "GearboxInterface", "DriveOutputIsFitted" );

            _defaultNeutralOutputIsFitted = ParameterDefaults.BooleanDefault( "GearboxInterface", "NeutralOutputIsFitted" );

            _defaultBackflushOutputIsFitted = ParameterDefaults.BooleanDefault( "GearboxInterface", "BackflushOutputIsFitted" );

            _defaultFeedbackIsInverted = ParameterDefaults.BooleanDefault( "GearboxInterface", "FeedbackIsInverted" );

            _defaultDriveFeedbackIsFitted = ParameterDefaults.BooleanDefault( "GearboxInterface", "DriveFeedbackIsFitted" );

            _defaultNeutralFeedbackIsFitted = ParameterDefaults.BooleanDefault( "GearboxInterface", "NeutralFeedbackIsFitted" );

            _defaultBackflushFeedbackIsFitted = ParameterDefaults.BooleanDefault( "GearboxInterface", "BackflushFeedbackIsFitted" );

            // There are multiple simulated feedback time defaults - which should all match - but we only use one here
            _defaultSimulatedFeedbackTime = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "GearboxInterface", "SimulatedFeedbackEngageTime" );
            if ( !_defaultSimulatedFeedbackTime.Equals( (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "GearboxInterface", "SimulatedFeedbackDisengageTime" ) ))
            {
                _defaultSimulatedFeedbackTime = new TimeInterval( TimeInterval.Values.Error );
            }

            _defaultShiftInhibit1InputIsInverted = ParameterDefaults.BooleanDefault( "GearboxInterface", "ShiftInhibit1InputIsInverted" );

            _defaultShiftInhibit2InputIsInverted = ParameterDefaults.BooleanDefault( "GearboxInterface", "ShiftInhibit2InputIsInverted" );

            _defaultGearboxFeedback1 = ParameterDefaults.EnumDefault<GearboxFeedbackSource>( "GearboxInterface", "Feedback1" );

            _defaultGearboxFeedback2 = ParameterDefaults.EnumDefault<GearboxFeedbackSource>( "GearboxInterface", "Feedback2" );

            _defaultBackflushIsFitted = ParameterDefaults.BooleanPropertyDefault( "BackflushIsFitted" );

            _defaultElectricBackflushIsFitted = ParameterDefaults.BooleanPropertyDefault( "ElectricBackflushIsFitted" );

            _defaultThrottleOutputEngageLimit = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "GearboxInterlocks", "ThrottleOutputEngageLimit", isNumericArrayParameter: true );
            _defaultThrottleOutputDisengageLimit = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "GearboxInterlocks", "ThrottleOutputDisengageLimit", isNumericArrayParameter: true );
        }
    }
}
