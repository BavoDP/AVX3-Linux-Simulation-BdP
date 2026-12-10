using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class AdvancedControlParameters
    {
        private static bool _defaultOnlyUseOuterPropulsionLines;
        private static Velocity _defaultMaximumSurgeVelocity;
        private static Velocity _defaultInitialMaximumSwayVelocity;
        private static AngularVelocity _defaultInitialMaximumYawVelocity;
        private static TimeInterval _defaultSettleTimeout;
        private static DistanceSuperHighBipolarLong _defaultPositionJumpLimit;
        private static AngleDegrees _defaultHeadingJumpLimit;
        private static AngularVelocityCoarse _defaultNetRotationalVelocityLimit;
        private static GainSuperHighLong _defaultAntiSwayPositionKp;
        private static TimeIntervalUltraHigh _defaultGPSMajorEventRecoveryTime;
        private static TimeIntervalUltraHigh _defaultGPSMinorEventRecoveryTime;
        private static PercentageLowShort _defaultHDOPLimit;
        private static bool _defaultSendExtendedVesselDynamicsMessages;
        private const bool _DefaultDisableNorthEastVelocityLogging = false;
        private const bool _DefaultDisableRollPitchYawAnglesLogging = false;
        private const bool _DefaultDisableRollPitchYawVelocitiesLogging = false;
        private const bool _DefaultDisableGeographicCoordinateLoggings = false;
        private static Ratio _defaultControllerEnvelopeProportion;
        private static Ratio _defaultFullThrustSteeringAllocationLimiterMargin;
        private static Velocity _defaultLowSpeedModeMaximumVelocity;
        private static Velocity _defaultHighSpeedModeMinimumVelocity;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AdvancedControlParameters()
        {
            SetDefaultValues();
            this.OnlyUseOuterPropulsionLines = new BooleanDataValue( _defaultOnlyUseOuterPropulsionLines );

            this.MaximumSurgeVelocity = new NumericDataValue<Velocity, Velocity.Values>( _defaultMaximumSurgeVelocity );
            this.InitialMaximumSwayVelocity = new NumericDataValue<Velocity, Velocity.Values>( _defaultInitialMaximumSwayVelocity );
            this.InitialMaximumYawVelocity = new NumericDataValue<AngularVelocity, AngularVelocity.Values>( _defaultInitialMaximumYawVelocity );
            this.SettleTimeout = new NumericDataValue<TimeInterval, TimeInterval.Values>( _defaultSettleTimeout );
            this.PositionJumpLimit = new NumericDataValue<DistanceSuperHighBipolarLong, DistanceSuperHighBipolarLong.Values>( _defaultPositionJumpLimit );
            this.HeadingJumpLimit = new NumericDataValue<AngleDegrees, AngleDegrees.Values>( _defaultHeadingJumpLimit );
            this.NetRotationalVelocityLimit = new NumericDataValue<AngularVelocityCoarse, AngularVelocityCoarse.Values>( _defaultNetRotationalVelocityLimit );

            this.InitialSurgeGains = new VesselAxisControlGainsParameters();
            this.InitialSwayGains = new VesselAxisControlGainsParameters();
            this.InitialYawGains = new VesselAxisControlGainsParameters();

            this.AntiSwayPositionKp = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultAntiSwayPositionKp );

            this.VesselSetPointFilterTimeConstants = new VesselAxisTimeIntervalParameters( "VesselSetPoint" );
            this.VesselVelocityFilterTimeConstants = new VesselAxisTimeIntervalParameters( "VesselVelocity" );
            this.ThreeAxisInputFilterTimeConstants = new VesselAxisTimeIntervalParameters( "ThreeAxisInput" );

            this.GPSMajorEventRecoveryTime = new NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( _defaultGPSMajorEventRecoveryTime );
            this.GPSMinorEventRecoveryTime = new NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( _defaultGPSMinorEventRecoveryTime );
            this.HDOPLimit = new NumericDataValue<PercentageLowShort, PercentageLowShort.Values>( _defaultHDOPLimit );
            this.SendExtendedVesselDynamicsMessages = new BooleanDataValue( _defaultSendExtendedVesselDynamicsMessages );

            this.StationaryLimit = new StationaryLimitParameters();

            this.DisableNorthEastVelocity = new BooleanDataValue( _DefaultDisableNorthEastVelocityLogging );
            this.DisableRollPitchYawAngles = new BooleanDataValue( _DefaultDisableRollPitchYawAnglesLogging );
            this.DisableRollPitchYawVelocities = new BooleanDataValue( _DefaultDisableRollPitchYawVelocitiesLogging );
            this.DisableGeographicCoordinates = new BooleanDataValue( _DefaultDisableGeographicCoordinateLoggings );

            this.MaximumSurge = new MaximumSurgeVelocityParameters();

            this.StandardInputFilterTimeConstants = new VesselAxisTimeIntervalParameters( "StandardInput" );
            this.ControllerEnvelopeProportion = new NumericDataValue<Ratio, Ratio.Values>( _defaultControllerEnvelopeProportion );
            this.FullThrustSteeringAllocationLimiterMargin = new NumericDataValue<Ratio, Ratio.Values>( _defaultFullThrustSteeringAllocationLimiterMargin );
            this.LowSpeedModeMaximumVelocity = new NumericDataValue<Velocity, Velocity.Values>( _defaultLowSpeedModeMaximumVelocity );
            this.HighSpeedModeMaximumVelocity = new NumericDataValue<Velocity, Velocity.Values>( _defaultHighSpeedModeMinimumVelocity );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "OnlyUseOuterPropulsionLines" )]
        public BooleanDataValue OnlyUseOuterPropulsionLines { get; set; }

        [XmlElement( "MaximumSurgeVelocity" )]
        public NumericDataValue<Velocity, Velocity.Values> MaximumSurgeVelocity { get; set; }

        [XmlElement( "InitialMaximumSwayVelocity" )]
        public NumericDataValue<Velocity, Velocity.Values> InitialMaximumSwayVelocity { get; set; }

        [XmlElement( "InitialMaximumYawVelocity" )]
        public NumericDataValue<AngularVelocity, AngularVelocity.Values> InitialMaximumYawVelocity { get; set; }

        [XmlElement( "SettleTimeout" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> SettleTimeout { get; set; }

        [XmlElement( "PositionJumpLimit" )]
        public NumericDataValue<DistanceSuperHighBipolarLong, DistanceSuperHighBipolarLong.Values> PositionJumpLimit { get; set; }

        [XmlElement( "HeadingJumpLimit" )]
        public NumericDataValue<AngleDegrees, AngleDegrees.Values> HeadingJumpLimit { get; set; }

        [XmlElement( "NetRotationalVelocityLimit" )]
        public NumericDataValue<AngularVelocityCoarse, AngularVelocityCoarse.Values> NetRotationalVelocityLimit { get; set; }

        [XmlElement( "InitialSurgeGains" )]
        public VesselAxisControlGainsParameters InitialSurgeGains { get; set; }

        [XmlElement( "InitialSwayGains" )]
        public VesselAxisControlGainsParameters InitialSwayGains { get; set; }

        [XmlElement( "InitialYawGains" )]
        public VesselAxisControlGainsParameters InitialYawGains { get; set; }

        [XmlElement( "AntiSwayPositionKp" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> AntiSwayPositionKp { get; set; }

        [XmlElement( "VesselSetPointFilterTimeConstants" )]
        public VesselAxisTimeIntervalParameters VesselSetPointFilterTimeConstants { get; set; }

        [XmlElement( "VesselVelocityFilterTimeConstants" )]
        public VesselAxisTimeIntervalParameters VesselVelocityFilterTimeConstants { get; set; }

        [XmlElement( "ThreeAxisInputFilterTimeConstants" )]
        public VesselAxisTimeIntervalParameters ThreeAxisInputFilterTimeConstants { get; set; }

        [XmlElement( "GPSMajorEventRecoveryTime" )]
        public NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values> GPSMajorEventRecoveryTime { get; set; }

        [XmlElement( "GPSMinorEventRecoveryTime" )]
        public NumericDataValue<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values> GPSMinorEventRecoveryTime { get; set; }

        [XmlElement( "HDOPLimit" )]
        public NumericDataValue<PercentageLowShort, PercentageLowShort.Values> HDOPLimit { get; set; }

        [XmlElement( "SendExtendedVesselDynamicsMessages" )]
        public BooleanDataValue SendExtendedVesselDynamicsMessages { get; set; }

        [XmlElement( "DisableNorthEastVelocity" )]
        public BooleanDataValue DisableNorthEastVelocity { get; set; }

        [XmlElement( "DisableRollPitchYawAngles" )]
        public BooleanDataValue DisableRollPitchYawAngles { get; set; }

        [XmlElement( "DisableRollPitchYawVelocities" )]
        public BooleanDataValue DisableRollPitchYawVelocities { get; set; }

        [XmlElement( "DisableGeographicCoordinates" )]
        public BooleanDataValue DisableGeographicCoordinates { get; set; }

        [XmlElement( "StationaryLimit" )]
        public StationaryLimitParameters StationaryLimit { get; set; }

        [XmlElement( "MaximumSurge" )]
        public MaximumSurgeVelocityParameters MaximumSurge { get; set; }

        [XmlElement( "StandardInputFilterTimeConstants" )]
        public VesselAxisTimeIntervalParameters StandardInputFilterTimeConstants { get; set; }

        [XmlElement( "ControllerEnvelopeProportion" )]
        public NumericDataValue<Ratio, Ratio.Values> ControllerEnvelopeProportion { get; set; }

        [XmlElement( "FullThrustSteeringAllocationLimiterMargin" )]
        public NumericDataValue<Ratio, Ratio.Values> FullThrustSteeringAllocationLimiterMargin { get; set; }

        [XmlElement( "LowSpeedModeMaximumVelocity" )]
        public NumericDataValue<Velocity, Velocity.Values> LowSpeedModeMaximumVelocity { get; set; }

        [XmlElement( "HighSpeedModeMaximumVelocity" )]
        public NumericDataValue<Velocity, Velocity.Values> HighSpeedModeMaximumVelocity { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetToDefaults()
        {
            // Velocity
            this.MaximumSurgeVelocity.AssignDefaultValue( _defaultMaximumSurgeVelocity );
            this.InitialMaximumSwayVelocity.AssignDefaultValue( _defaultInitialMaximumSwayVelocity );
            this.InitialMaximumYawVelocity.AssignDefaultValue( _defaultInitialMaximumYawVelocity );
            // Limits
            this.SettleTimeout.AssignDefaultValue( _defaultSettleTimeout );
            this.PositionJumpLimit.AssignDefaultValue( _defaultPositionJumpLimit );
            this.HeadingJumpLimit.AssignDefaultValue( _defaultHeadingJumpLimit );
            this.NetRotationalVelocityLimit.AssignDefaultValue( _defaultNetRotationalVelocityLimit );

            // NOTE: Axis Gains other than RateKaw are set to 0 by default. This avoids having to guess values at
            // design time. The Autotune process skips waiting for the vessel to be stationary before starting an
            // Autotune procedure on any axis that has 0 gains. Once the gains for an axis have been measured the
            // procedure will wait for the vessel to be stationary on that axis before starting the Autotune procedure.
            // When the gains are 0, the expectation is that the skipper will make the vessel stationary before
            // starting the Autotune procedure.

            var defaultPositionKp = this.GetGainSuperHighLongParameterDefault( "AdvancedControlGain", "PositionKp" );
            var defaultRateKp = this.GetGainSuperHighLongParameterDefault( "AdvancedControlGain", "RateKp" );
            var defaultRateKi = this.GetGainSuperHighLongParameterDefault( "AdvancedControlGain", "RateKi" );
            var defaultRateKaw = this.GetGainSuperHighLongParameterDefault( "AdvancedControlGain", "RateKaw" );

            // Surge Gains
            this.InitialSurgeGains.PositionKp.AssignDefaultValue( defaultPositionKp );
            this.InitialSurgeGains.RateKp.AssignDefaultValue( defaultRateKp );
            this.InitialSurgeGains.RateKi.AssignDefaultValue( defaultRateKi );
            this.InitialSurgeGains.RateKaw.AssignDefaultValue( defaultRateKaw );
            // Sway Gains
            this.InitialSwayGains.PositionKp.AssignDefaultValue( defaultPositionKp );
            this.InitialSwayGains.RateKp.AssignDefaultValue( defaultRateKp );
            this.InitialSwayGains.RateKi.AssignDefaultValue( defaultRateKi );
            this.InitialSwayGains.RateKaw.AssignDefaultValue( defaultRateKaw );
            // Yaw Gains
            this.InitialYawGains.PositionKp.AssignDefaultValue( defaultPositionKp );
            this.InitialYawGains.RateKp.AssignDefaultValue( defaultRateKp );
            this.InitialYawGains.RateKi.AssignDefaultValue( defaultRateKi );
            this.InitialYawGains.RateKaw.AssignDefaultValue( defaultRateKaw );
            // Anti-Sway
            this.AntiSwayPositionKp.AssignDefaultValue( _defaultAntiSwayPositionKp );
            // Set-Point Filter
            this.VesselSetPointFilterTimeConstants.Surge.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "VesselSetPointSurgeFilterTimeConstant" ) );
            this.VesselSetPointFilterTimeConstants.Sway.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "VesselSetPointSwayFilterTimeConstant" ) );
            this.VesselSetPointFilterTimeConstants.Yaw.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "VesselSetPointYawFilterTimeConstant" ) );
            // Velocity Filter
            this.VesselVelocityFilterTimeConstants.Surge.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "VesselVelocitySurgeFilterTimeConstant" ) );
            this.VesselVelocityFilterTimeConstants.Sway.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "VesselVelocitySwayFilterTimeConstant" ) );
            this.VesselVelocityFilterTimeConstants.Yaw.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "VesselVelocityYawFilterTimeConstant" ) );
            // Three-Axis Input Filter
            this.ThreeAxisInputFilterTimeConstants.Surge.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "ThreeAxisInputSurgeFilterTimeConstant" ) );
            this.ThreeAxisInputFilterTimeConstants.Sway.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "ThreeAxisInputSwayFilterTimeConstant" ) );
            this.ThreeAxisInputFilterTimeConstants.Yaw.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "ThreeAxisInputYawFilterTimeConstant" ) );
            // Stationary Limit Filter
            this.StationaryLimit.Surge.AssignDefaultValue( this.GetVelocityParameterDefault( "VesselControl", "SurgeStationaryLimit" ) );
            this.StationaryLimit.Sway.AssignDefaultValue( this.GetVelocityParameterDefault( "VesselControl", "SwayStationaryLimit" ) );
            this.StationaryLimit.Yaw.AssignDefaultValue( this.GetVelocityParameterDefault( "VesselControl", "YawStationaryLimit" ) );
            // Standard Input Filter Time Constants Filter
            this.StandardInputFilterTimeConstants.Surge.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "StandardInputSurgeFilterTimeConstant" ) );
            this.StandardInputFilterTimeConstants.Sway.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "StandardInputSwayFilterTimeConstant" ) );
            this.StandardInputFilterTimeConstants.Yaw.AssignDefaultValue( this.GetTimeIntervalParameterDefault( "StandardInputYawFilterTimeConstant" ) );
        }

        public void UpdateDefaultedParameters()
        {
            if ( this.OnlyUseOuterPropulsionLines.IsBooleanDefault )
            {
                this.OnlyUseOuterPropulsionLines.AssignDefaultValue( _defaultOnlyUseOuterPropulsionLines );
            }
            if ( this.MaximumSurgeVelocity.IsNumericTypeDefault )
            {
                this.MaximumSurgeVelocity.AssignDefaultValue( _defaultMaximumSurgeVelocity );
            }
            if ( this.InitialMaximumSwayVelocity.IsNumericTypeDefault )
            {
                this.InitialMaximumSwayVelocity.AssignDefaultValue( _defaultInitialMaximumSwayVelocity );
            }
            if ( this.InitialMaximumYawVelocity.IsNumericTypeDefault )
            {
                this.InitialMaximumYawVelocity.AssignDefaultValue( _defaultInitialMaximumYawVelocity );
            }
            if ( this.SettleTimeout.IsNumericTypeDefault )
            {
                this.SettleTimeout.AssignDefaultValue( _defaultSettleTimeout );
            }
            if ( this.PositionJumpLimit.IsNumericTypeDefault )
            {
                this.PositionJumpLimit.AssignDefaultValue( _defaultPositionJumpLimit );
            }
            if ( this.HeadingJumpLimit.IsNumericTypeDefault )
            {
                this.HeadingJumpLimit.AssignDefaultValue( _defaultHeadingJumpLimit );
            }
            if ( this.NetRotationalVelocityLimit.IsNumericTypeDefault )
            {
                this.NetRotationalVelocityLimit.AssignDefaultValue( _defaultNetRotationalVelocityLimit );
            }

            this.InitialSurgeGains.UpdateDefaultedParameters();
            this.InitialSwayGains.UpdateDefaultedParameters();
            this.InitialYawGains.UpdateDefaultedParameters();

            if ( this.AntiSwayPositionKp.IsNumericTypeDefault )
            {
                this.AntiSwayPositionKp.AssignDefaultValue( _defaultAntiSwayPositionKp );
            }

            this.VesselSetPointFilterTimeConstants.UpdateDefaultedParameters();
            this.VesselVelocityFilterTimeConstants.UpdateDefaultedParameters();
            this.ThreeAxisInputFilterTimeConstants.UpdateDefaultedParameters();

            if ( this.GPSMajorEventRecoveryTime.IsNumericTypeDefault )
            {
                this.GPSMajorEventRecoveryTime.AssignDefaultValue( _defaultGPSMajorEventRecoveryTime );
            }

            if ( this.GPSMinorEventRecoveryTime.IsNumericTypeDefault )
            {
                this.GPSMinorEventRecoveryTime.AssignDefaultValue( _defaultGPSMinorEventRecoveryTime );
            }

            if ( this.HDOPLimit.IsNumericTypeDefault )
            {
                this.HDOPLimit.AssignDefaultValue( _defaultHDOPLimit );
            }

            if ( this.SendExtendedVesselDynamicsMessages.IsBooleanDefault )
            {
                this.SendExtendedVesselDynamicsMessages.AssignDefaultValue( _defaultSendExtendedVesselDynamicsMessages );
            }

            this.StationaryLimit.UpdateDefaultedParameters();

            if ( this.DisableNorthEastVelocity.IsBooleanDefault )
            {
                this.DisableNorthEastVelocity.AssignDefaultValue( _DefaultDisableNorthEastVelocityLogging );
            }
            if ( this.DisableRollPitchYawAngles.IsBooleanDefault )
            {
                this.DisableRollPitchYawAngles.AssignDefaultValue( _DefaultDisableRollPitchYawAnglesLogging );
            }
            if ( this.DisableRollPitchYawVelocities.IsBooleanDefault )
            {
                this.DisableRollPitchYawVelocities.AssignDefaultValue( _DefaultDisableRollPitchYawVelocitiesLogging );
            }
            if ( this.DisableGeographicCoordinates.IsBooleanDefault )
            {
                this.DisableGeographicCoordinates.AssignDefaultValue( _DefaultDisableGeographicCoordinateLoggings );
            }

            this.MaximumSurge.UpdateDefaultedParameters();

            this.StandardInputFilterTimeConstants.UpdateDefaultedParameters();

            if ( this.ControllerEnvelopeProportion.IsNumericTypeDefault )
            {
                this.ControllerEnvelopeProportion.AssignDefaultValue( _defaultControllerEnvelopeProportion );
            }
            if ( this.FullThrustSteeringAllocationLimiterMargin.IsNumericTypeDefault )
            {
                this.FullThrustSteeringAllocationLimiterMargin.AssignDefaultValue( _defaultFullThrustSteeringAllocationLimiterMargin );
            }
            if ( this.LowSpeedModeMaximumVelocity.IsNumericTypeDefault )
            {
                this.LowSpeedModeMaximumVelocity.AssignDefaultValue( _defaultLowSpeedModeMaximumVelocity );
            }
            if ( this.HighSpeedModeMaximumVelocity.IsNumericTypeDefault )
            {
                this.HighSpeedModeMaximumVelocity.AssignDefaultValue( _defaultHighSpeedModeMinimumVelocity );
            }
        }

        public List<SystemParameterPair> PairWith( AdvancedControlParameters parameters, bool externalControlInterfaceIsFitted )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Only Use Outer Propulsion Lines", this.OnlyUseOuterPropulsionLines, parameters.OnlyUseOuterPropulsionLines ) );
            parameterPairs.Add( new SystemParameterPair( "Controller Envelope Proportion", this.ControllerEnvelopeProportion, parameters.ControllerEnvelopeProportion ) );
            if ( externalControlInterfaceIsFitted )
            {
                parameterPairs.Add( new SystemParameterPair( "Full Thrust Steering Allocation Limiter Margin", this.FullThrustSteeringAllocationLimiterMargin, parameters.FullThrustSteeringAllocationLimiterMargin ) );
                parameterPairs.Add( new SystemParameterPair( "Low Speed Mode Maximum Velocity", this.LowSpeedModeMaximumVelocity, parameters.LowSpeedModeMaximumVelocity ) );
                parameterPairs.Add( new SystemParameterPair( "High Speed Mode Maximum Velocity", this.HighSpeedModeMaximumVelocity, parameters.HighSpeedModeMaximumVelocity ) );
            }
            parameterPairs.Add( new SystemParameterPair( "Surge JETanchor", this.MaximumSurgeVelocity, parameters.MaximumSurgeVelocity, "Max Velocity" ) );
            parameterPairs.Add( new SystemParameterPair( "Surge Ahead", this.MaximumSurge.Ahead, parameters.MaximumSurge.Ahead ) );
            parameterPairs.Add( new SystemParameterPair( "Surge Astern", this.MaximumSurge.Astern, parameters.MaximumSurge.Astern ) );
            parameterPairs.Add( new SystemParameterPair( "Sway", this.InitialMaximumSwayVelocity, parameters.InitialMaximumSwayVelocity ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw", this.InitialMaximumYawVelocity, parameters.InitialMaximumYawVelocity ) );

            parameterPairs.Add( new SystemParameterPair( "GPS Major Event Recovery Time In Seconds", this.GPSMajorEventRecoveryTime, parameters.GPSMajorEventRecoveryTime, "GPS" ) );
            parameterPairs.Add( new SystemParameterPair( "GPS Minor Event Recovery Time In Seconds", this.GPSMinorEventRecoveryTime, parameters.GPSMinorEventRecoveryTime ) );
            parameterPairs.Add( new SystemParameterPair( "HDOP Limit", this.HDOPLimit, parameters.HDOPLimit ) );
            parameterPairs.Add( new SystemParameterPair( "Send GPS Information", this.SendExtendedVesselDynamicsMessages, parameters.SendExtendedVesselDynamicsMessages ) );

            parameterPairs.Add( new SystemParameterPair( "Surge Stationary Limit", this.StationaryLimit.Surge, parameters.StationaryLimit.Surge, "Stationary Limit" ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Stationary Limit", this.StationaryLimit.Sway, parameters.StationaryLimit.Sway ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw Stationary Limit", this.StationaryLimit.Yaw, parameters.StationaryLimit.Yaw ) );

            parameterPairs.Add( new SystemParameterPair( "Settle Timeout", this.SettleTimeout, parameters.SettleTimeout, "Constraints" ) );
            parameterPairs.Add( new SystemParameterPair( "Position Jump Limit", this.PositionJumpLimit, parameters.PositionJumpLimit ) );
            parameterPairs.Add( new SystemParameterPair( "Heading Jump Limit", this.HeadingJumpLimit, parameters.HeadingJumpLimit ) );
            parameterPairs.Add( new SystemParameterPair( "Net Rotational Velocity Limit", this.NetRotationalVelocityLimit, parameters.NetRotationalVelocityLimit ) );

            parameterPairs.Add( new SystemParameterPair( "Position Kp", this.AntiSwayPositionKp, parameters.AntiSwayPositionKp, "Anti-Sway Gains" ) );
            parameterPairs.Add( new SystemParameterPair( "Position Kp", this.InitialSurgeGains.PositionKp, parameters.InitialSurgeGains.PositionKp, "Surge Gains" ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Kp", this.InitialSurgeGains.RateKp, parameters.InitialSurgeGains.RateKp ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Ki", this.InitialSurgeGains.RateKi, parameters.InitialSurgeGains.RateKi ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Kaw", this.InitialSurgeGains.RateKaw, parameters.InitialSurgeGains.RateKaw ) );
            parameterPairs.Add( new SystemParameterPair( "Position Kp", this.InitialSwayGains.PositionKp, parameters.InitialSwayGains.PositionKp, "Sway Gains" ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Kp", this.InitialSwayGains.RateKp, parameters.InitialSwayGains.RateKp ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Ki", this.InitialSwayGains.RateKi, parameters.InitialSwayGains.RateKi ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Kaw", this.InitialSwayGains.RateKaw, parameters.InitialSwayGains.RateKaw ) );
            parameterPairs.Add( new SystemParameterPair( "Position Kp", this.InitialYawGains.PositionKp, parameters.InitialYawGains.PositionKp, "Yaw Gains" ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Kp", this.InitialYawGains.RateKp, parameters.InitialYawGains.RateKp ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Ki", this.InitialYawGains.RateKi, parameters.InitialYawGains.RateKi ) );
            parameterPairs.Add( new SystemParameterPair( "Rate Kaw", this.InitialYawGains.RateKaw, parameters.InitialYawGains.RateKaw ) );

            parameterPairs.Add( new SystemParameterPair( "Surge Time-constant", this.VesselSetPointFilterTimeConstants.Surge, parameters.VesselSetPointFilterTimeConstants.Surge, "Setpoint Filter" ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Time-constant", this.VesselSetPointFilterTimeConstants.Sway, parameters.VesselSetPointFilterTimeConstants.Sway ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw Time-constant", this.VesselSetPointFilterTimeConstants.Yaw, parameters.VesselSetPointFilterTimeConstants.Yaw ) );

            parameterPairs.Add( new SystemParameterPair( "Surge Time-constant", this.VesselVelocityFilterTimeConstants.Surge, parameters.VesselVelocityFilterTimeConstants.Surge, "Velocity Filter" ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Time-constant", this.VesselVelocityFilterTimeConstants.Sway, parameters.VesselVelocityFilterTimeConstants.Sway ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw Time-constant", this.VesselVelocityFilterTimeConstants.Yaw, parameters.VesselVelocityFilterTimeConstants.Yaw ) );

            parameterPairs.Add( new SystemParameterPair( "Surge Time-constant", this.ThreeAxisInputFilterTimeConstants.Surge, parameters.ThreeAxisInputFilterTimeConstants.Surge, "3-Axis Input Filter" ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Time-constant", this.ThreeAxisInputFilterTimeConstants.Sway, parameters.ThreeAxisInputFilterTimeConstants.Sway ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw Time-constant", this.ThreeAxisInputFilterTimeConstants.Yaw, parameters.ThreeAxisInputFilterTimeConstants.Yaw ) );

            parameterPairs.Add( new SystemParameterPair( "Surge Time-constant", this.StandardInputFilterTimeConstants.Surge, parameters.StandardInputFilterTimeConstants.Surge, "Standard Input Filter" ) );
            parameterPairs.Add( new SystemParameterPair( "Sway Time-constant", this.StandardInputFilterTimeConstants.Sway, parameters.StandardInputFilterTimeConstants.Sway ) );
            parameterPairs.Add( new SystemParameterPair( "Yaw Time-constant", this.StandardInputFilterTimeConstants.Yaw, parameters.StandardInputFilterTimeConstants.Yaw ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultOnlyUseOuterPropulsionLines = ParameterDefaults.BooleanDefault( "VesselControl", "AdvancedControlOnlyUseOuterPropulsionLines" );

            _defaultMaximumSurgeVelocity = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "AdvancedControl", "MaximumJETanchorSurgeVelocity" );

            _defaultInitialMaximumSwayVelocity = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "AdvancedControl", "MaximumSwayVelocity" );

            _defaultInitialMaximumYawVelocity = (AngularVelocity)ParameterDefaults.NumericDefault<AngularVelocity, AngularVelocity.Values>( "AdvancedControl", "MaximumYawVelocity" );

            _defaultSettleTimeout = (TimeInterval)ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "VesselControl", "SettleTimeout" );

            _defaultPositionJumpLimit = (DistanceSuperHighBipolarLong)ParameterDefaults.NumericDefault<DistanceSuperHighBipolarLong, DistanceSuperHighBipolarLong.Values>( "AdvancedControl", "PositionJumpLimit" );

            _defaultHeadingJumpLimit = (AngleDegrees)ParameterDefaults.NumericDefault<AngleDegrees, AngleDegrees.Values>( "AdvancedControl", "HeadingJumpLimit" );

            _defaultNetRotationalVelocityLimit = (AngularVelocityCoarse)ParameterDefaults.NumericDefault<AngularVelocityCoarse, AngularVelocityCoarse.Values>( "AdvancedControl", "NetRotationalVelocityLimit" );

            _defaultAntiSwayPositionKp = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControl", "AntiSwayPositionKp" );

            _defaultGPSMajorEventRecoveryTime = (TimeIntervalUltraHigh)ParameterDefaults.NumericDefault<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( "AdvancedControl", "GPSMajorEventRecoveryTime" );

            _defaultGPSMinorEventRecoveryTime = (TimeIntervalUltraHigh)ParameterDefaults.NumericDefault<TimeIntervalUltraHigh, TimeIntervalUltraHigh.Values>( "AdvancedControl", "GPSMinorEventRecoveryTime" );

            _defaultHDOPLimit = (PercentageLowShort)ParameterDefaults.NumericDefault<PercentageLowShort, PercentageLowShort.Values>( "AdvancedControl", "GPSHDOPLimit" );

            _defaultSendExtendedVesselDynamicsMessages = ParameterDefaults.BooleanDefault( "AdvancedControl", "SendExtendedVesselDynamicsMessages" );

            _defaultControllerEnvelopeProportion = (Ratio)ParameterDefaults.NumericDefault<Ratio, Ratio.Values>( "AdvancedControl", "ControllerEnvelopeProportion" );

            _defaultFullThrustSteeringAllocationLimiterMargin = (Ratio)ParameterDefaults.NumericDefault<Ratio, Ratio.Values>( "AdvancedControl", "FullThrustSteeringAllocationLimiterMargin" );

            _defaultLowSpeedModeMaximumVelocity = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "AdvancedControl", "LowSpeedModeMaximumVelocity" );

            _defaultHighSpeedModeMinimumVelocity = (Velocity)ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( "AdvancedControl", "HighSpeedModeMinimumVelocity" );
        }

        private double GetGainSuperHighLongParameterDefault( string groupName, string parameterName )
        {
            return ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( groupName, parameterName )?.Value ?? double.NaN;
        }

        private double GetVelocityParameterDefault( string groupName, string parameterName )
        {
            return ParameterDefaults.NumericDefault<Velocity, Velocity.Values>( groupName, parameterName )?.Value ?? double.NaN;
        }

        private double GetTimeIntervalParameterDefault( string parameterName )
        {
            return ParameterDefaults.NumericDefault<TimeInterval, TimeInterval.Values>( "AdvancedControl", parameterName )?.Value ?? double.NaN;
        }
    }
}