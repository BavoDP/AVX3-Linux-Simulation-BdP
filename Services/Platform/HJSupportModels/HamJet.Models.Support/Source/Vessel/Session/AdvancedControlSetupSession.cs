using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class AdvancedControlSetupSession : Session
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public AdvancedControlSetupSession()
            : base( "Autotune" )
        {
            // This parameterless constructor is required for XmlSerializer,
            // as well as being a perfectly fine constructor.
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            // Vessel Thrust Envelopes
            this.ReverseSurgeThrust = new Measurement();
            this.ReverseSwayThrust = new Measurement();
            this.ReverseYawThrust = new Measurement();

            this.SteeringSurgeThrust = new Measurement();
            this.SteeringSwayThrust = new Measurement();
            this.SteeringYawThrust = new Measurement();

            this.BothSurgeThrust = new Measurement();
            this.BothSwayThrust = new Measurement();
            this.BothYawThrust = new Measurement();

            // GPS Configurations
            this.GPSSoftwareVersion0 = new TextMeasurement();
            this.GPSSoftwareVersion1 = new TextMeasurement();

            // Vessel Maximum Velocities
            this.MaximumSwayVelocity = new Measurement();
            this.MaximumYawVelocity = new Measurement();

            // Calculated Gains
            this.SurgePositionProportionalGain = new Measurement();
            this.SurgeRateProportionalGain = new Measurement();
            this.SurgeRateIntegralGain = new Measurement();
            this.SurgeRateAntiWindupFactor = new Measurement();

            this.SwayPositionProportionalGain = new Measurement();
            this.SwayRateProportionalGain = new Measurement();
            this.SwayRateIntegralGain = new Measurement();
            this.SwayRateAntiWindupFactor = new Measurement();

            this.YawPositionProportionalGain = new Measurement();
            this.YawRateProportionalGain = new Measurement();
            this.YawRateIntegralGain = new Measurement();
            this.YawRateAntiWindupFactor = new Measurement();

            this.AdvancedControlsIdleJack = new Measurement();

            // GPS Antenna Offsets
            this.GPSAntennaOffsetX = new Measurement();
            this.GPSAntennaOffsetY = new Measurement();
            this.GPSAntennaOffsetZ = new Measurement();

            // Delay Line Values
            this.LatitudeDelay = new Measurement();
            this.LongitudeDelay = new Measurement();
            this.RollDelay = new Measurement();
            this.PitchDelay = new Measurement();
            this.YawDelay = new Measurement();
            this.RollVelocityDelay = new Measurement();
            this.PitchVelocityDelay = new Measurement();
            this.YawVelocityDelay = new Measurement();
            this.NorthVelocityDelay = new Measurement();
            this.EastVelocityDelay = new Measurement();

            // Experimental - Filter TimeConstants
            this.RollFilterTimeConstant = new Measurement();
            this.PitchFilterTimeConstant = new Measurement();
            this.RollVelocityFilterTimeConstant = new Measurement();
            this.PitchVelocityFilterTimeConstant = new Measurement();
            this.NorthVelocityFilterTimeConstant = new Measurement();
            this.EastVelocityFilterTimeConstant = new Measurement();

            this.VesselSetPointSurgeFilterTimeConstant = new Measurement();
            this.VesselSetPointSwayFilterTimeConstant = new Measurement();
            this.VesselSetPointYawFilterTimeConstant = new Measurement();
            this.VesselVelocitySurgeFilterTimeConstant = new Measurement();
            this.VesselVelocitySwayFilterTimeConstant = new Measurement();
            this.VesselVelocityYawFilterTimeConstant = new Measurement();
            this.ThreeAxisInputSurgeFilterTimeConstant = new Measurement();
            this.ThreeAxisInputSwayFilterTimeConstant = new Measurement();
            this.ThreeAxisInputYawFilterTimeConstant = new Measurement();

        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "ReverseSurgeThrust" )]
        public Measurement ReverseSurgeThrust { get; set; }

        [XmlElement( "ReverseSwayThrust" )]
        public Measurement ReverseSwayThrust { get; set; }

        [XmlElement( "ReverseYawThrust" )]
        public Measurement ReverseYawThrust { get; set; }

        [XmlElement( "SteeringSurgeThrust" )]
        public Measurement SteeringSurgeThrust { get; set; }

        [XmlElement( "SteeringSwayThrust" )]
        public Measurement SteeringSwayThrust { get; set; }

        [XmlElement( "SteeringYawThrust" )]
        public Measurement SteeringYawThrust { get; set; }

        [XmlElement( "BothSurgeThrust" )]
        public Measurement BothSurgeThrust { get; set; }

        [XmlElement( "BothSwayThrust" )]
        public Measurement BothSwayThrust { get; set; }

        [XmlElement( "BothYawThrust" )]
        public Measurement BothYawThrust { get; set; }

        [XmlElement("GPSSoftwareVersion0")]
        public TextMeasurement GPSSoftwareVersion0 { get; set; }

        [XmlElement("GPSSoftwareVersion1")]
        public TextMeasurement GPSSoftwareVersion1 { get; set; }

        [XmlElement( "MaximumSwayVelocity" )]
        public Measurement MaximumSwayVelocity { get; set; }

        [XmlElement( "MaximumYawVelocity" )]
        public Measurement MaximumYawVelocity { get; set; }

        [XmlElement( "SurgePositionProportionalGain" )]
        public Measurement SurgePositionProportionalGain { get; set; }

        [XmlElement( "SurgeRateProportionalGain" )]
        public Measurement SurgeRateProportionalGain { get; set; }

        [XmlElement( "SurgeRateIntegralGain" )]
        public Measurement SurgeRateIntegralGain { get; set; }

        [XmlElement( "SurgeRateAntiWindupFactor" )]
        public Measurement SurgeRateAntiWindupFactor { get; set; }

        [XmlElement( "SwayPositionProportionalGain" )]
        public Measurement SwayPositionProportionalGain { get; set; }

        [XmlElement( "SwayRateProportionalGain" )]
        public Measurement SwayRateProportionalGain { get; set; }

        [XmlElement( "SwayRateIntegralGain" )]
        public Measurement SwayRateIntegralGain { get; set; }

        [XmlElement( "SwayRateAntiWindupFactor" )]
        public Measurement SwayRateAntiWindupFactor { get; set; }

        [XmlElement( "YawPositionProportionalGain" )]
        public Measurement YawPositionProportionalGain { get; set; }

        [XmlElement( "YawRateProportionalGain" )]
        public Measurement YawRateProportionalGain { get; set; }

        [XmlElement( "YawRateIntegralGain" )]
        public Measurement YawRateIntegralGain { get; set; }

        [XmlElement( "YawRateAntiWindupFactor" )]
        public Measurement YawRateAntiWindupFactor { get; set; }

        [XmlElement( "AdvancedControlsIdleJack" )]
        public Measurement AdvancedControlsIdleJack { get; set; }

        [XmlElement( "RollFilterTimeConstant" )]
        public Measurement RollFilterTimeConstant { get; set; }

        [XmlElement( "PitchFilterTimeConstant" )]
        public Measurement PitchFilterTimeConstant { get; set; }

        [XmlElement( "RollVelocityFilterTimeConstant" )]
        public Measurement RollVelocityFilterTimeConstant { get; set; }

        [XmlElement( "PitchVelocityFilterTimeConstant" )]
        public Measurement PitchVelocityFilterTimeConstant { get; set; }

        [XmlElement( "NorthVelocityFilterTimeConstant" )]
        public Measurement NorthVelocityFilterTimeConstant { get; set; }

        [XmlElement( "EastVelocityFilterTimeConstant" )]
        public Measurement EastVelocityFilterTimeConstant { get; set; }

        [XmlElement( "VesselSetPointSurgeFilterTimeConstant" )]
        public Measurement VesselSetPointSurgeFilterTimeConstant { get; set; }

        [XmlElement( "VesselSetPointSwayFilterTimeConstant" )]
        public Measurement VesselSetPointSwayFilterTimeConstant { get; set; }

        [XmlElement( "VesselSetPointYawFilterTimeConstant" )]
        public Measurement VesselSetPointYawFilterTimeConstant { get; set; }

        [XmlElement( "VesselVelocitySurgeFilterTimeConstant" )]
        public Measurement VesselVelocitySurgeFilterTimeConstant { get; set; }

        [XmlElement( "VesselVelocitySwayFilterTimeConstant" )]
        public Measurement VesselVelocitySwayFilterTimeConstant { get; set; }

        [XmlElement( "VesselVelocityYawFilterTimeConstant" )]
        public Measurement VesselVelocityYawFilterTimeConstant { get; set; }

        [XmlElement( "ThreeAxisInputSurgeFilterTimeConstant" )]
        public Measurement ThreeAxisInputSurgeFilterTimeConstant { get; set; }

        [XmlElement( "ThreeAxisInputSwayFilterTimeConstant" )]
        public Measurement ThreeAxisInputSwayFilterTimeConstant { get; set; }

        [XmlElement( "ThreeAxisInputYawFilterTimeConstant" )]
        public Measurement ThreeAxisInputYawFilterTimeConstant { get; set; }

        [XmlElement( "GPSAntennaOffsetX" )]
        public Measurement GPSAntennaOffsetX { get; set; }

        [XmlElement( "GPSAntennaOffsetY" )]
        public Measurement GPSAntennaOffsetY { get; set; }

        [XmlElement( "GPSAntennaOffsetZ" )]
        public Measurement GPSAntennaOffsetZ { get; set; }

        [XmlElement( "LatitudeDelay" )]
        public Measurement LatitudeDelay { get; set; }

        [XmlElement( "LongitudeDelay" )]
        public Measurement LongitudeDelay { get; set; }

        [XmlElement( "RollDelay" )]
        public Measurement RollDelay { get; set; }

        [XmlElement( "PitchDelay" )]
        public Measurement PitchDelay { get; set; }

        [XmlElement( "YawDelay" )]
        public Measurement YawDelay { get; set; }

        [XmlElement( "RollVelocityDelay" )]
        public Measurement RollVelocityDelay { get; set; }

        [XmlElement( "PitchVelocityDelay" )]
        public Measurement PitchVelocityDelay { get; set; }

        [XmlElement( "YawVelocityDelay" )]
        public Measurement YawVelocityDelay { get; set; }

        [XmlElement( "NorthVelocityDelay" )]
        public Measurement NorthVelocityDelay { get; set; }

        [XmlElement( "EastVelocityDelay" )]
        public Measurement EastVelocityDelay { get; set; }



        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public Measurement GetSurgeThrustMeasurement( ControlAllocationMethod controlMethod )
        {
            Measurement surgeThrust = null;
            switch ( controlMethod )
            {
                case ControlAllocationMethod.Reverse:
                    surgeThrust = this.ReverseSurgeThrust;
                    break;
                case ControlAllocationMethod.Steering:
                    surgeThrust = this.SteeringSurgeThrust;
                    break;
                case ControlAllocationMethod.Both:
                    surgeThrust = this.BothSurgeThrust;
                    break;
                case ControlAllocationMethod.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return surgeThrust;
        }

        public Measurement GetSwayThrustMeasurement( ControlAllocationMethod controlMethod )
        {
            Measurement swayThrust = null;
            switch ( controlMethod )
            {
                case ControlAllocationMethod.Reverse:
                    swayThrust = this.ReverseSwayThrust;
                    break;
                case ControlAllocationMethod.Steering:
                    swayThrust = this.SteeringSwayThrust;
                    break;
                case ControlAllocationMethod.Both:
                    swayThrust = this.BothSwayThrust;
                    break;
                case ControlAllocationMethod.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return swayThrust;
        }

        public Measurement GetYawThrustMeasurement( ControlAllocationMethod controlMethod )
        {
            Measurement yawThrust = null;
            switch ( controlMethod )
            {
                case ControlAllocationMethod.Reverse:
                    yawThrust = this.ReverseYawThrust;
                    break;
                case ControlAllocationMethod.Steering:
                    yawThrust = this.SteeringYawThrust;
                    break;
                case ControlAllocationMethod.Both:
                    yawThrust = this.BothYawThrust;
                    break;
                case ControlAllocationMethod.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return yawThrust;
        }

        public TextMeasurement GetGPSSoftwareVersionMeasurement( uint index )
        {
            TextMeasurement gpsSoftwareVersion = null;
            switch( index )
            {
                case 0:
                    gpsSoftwareVersion = this.GPSSoftwareVersion0;
                    break;

                case 1:
                    gpsSoftwareVersion = this.GPSSoftwareVersion1;
                    break;
                default:
                    // No such Measurement
                    break;
            }
            return gpsSoftwareVersion;
        }

        public Measurement GetMaximumVelocityMeasurement( VesselAxis vesselAxis )
        {
            Measurement maximumVelocity = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Sway:
                    maximumVelocity = this.MaximumSwayVelocity;
                    break;
                case VesselAxis.Yaw:
                    maximumVelocity = this.MaximumYawVelocity;
                    break;
                case VesselAxis.Surge:
                case VesselAxis.Heave:
                case VesselAxis.Roll:
                case VesselAxis.Pitch:
                case VesselAxis.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return maximumVelocity;
        }

        public Measurement GetProportionalGainMeasurement( VesselAxis vesselAxis )
        {
            Measurement gain = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    gain = this.SurgePositionProportionalGain;
                    break;
                case VesselAxis.Sway:
                    gain = this.SwayPositionProportionalGain;
                    break;
                case VesselAxis.Yaw:
                    gain = this.YawPositionProportionalGain;
                    break;
                case VesselAxis.Heave:
                case VesselAxis.Roll:
                case VesselAxis.Pitch:
                case VesselAxis.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return gain;
        }

        public Measurement GetRateProportionalGainMeasurement( VesselAxis vesselAxis )
        {
            Measurement gain = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    gain = this.SurgeRateProportionalGain;
                    break;
                case VesselAxis.Sway:
                    gain = this.SwayRateProportionalGain;
                    break;
                case VesselAxis.Yaw:
                    gain = this.YawRateProportionalGain;
                    break;
                case VesselAxis.Heave:
                case VesselAxis.Roll:
                case VesselAxis.Pitch:
                case VesselAxis.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return gain;
        }

        public Measurement GetRateIntegralGainMeasurement( VesselAxis vesselAxis )
        {
            Measurement gain = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    gain = this.SurgeRateIntegralGain;
                    break;
                case VesselAxis.Sway:
                    gain = this.SwayRateIntegralGain;
                    break;
                case VesselAxis.Yaw:
                    gain = this.YawRateIntegralGain;
                    break;
                case VesselAxis.Heave:
                case VesselAxis.Roll:
                case VesselAxis.Pitch:
                case VesselAxis.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return gain;
        }

        public Measurement GetRateAntiWindupFactorMeasurement( VesselAxis vesselAxis )
        {
            Measurement gain = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    gain = this.SurgeRateAntiWindupFactor;
                    break;
                case VesselAxis.Sway:
                    gain = this.SwayRateAntiWindupFactor;
                    break;
                case VesselAxis.Yaw:
                    gain = this.YawRateAntiWindupFactor;
                    break;
                case VesselAxis.Heave:
                case VesselAxis.Roll:
                case VesselAxis.Pitch:
                case VesselAxis.Invalid:
                default:
                    // No such Measurement
                    break;
            }
            return gain;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ResetMeasurements()
        {
            // Vessel Thrust Envelopes
            this.ReverseSurgeThrust.Reset();
            this.ReverseSwayThrust.Reset();
            this.ReverseYawThrust.Reset();

            this.SteeringSurgeThrust.Reset();
            this.SteeringSwayThrust.Reset();
            this.SteeringYawThrust.Reset();

            this.BothSurgeThrust.Reset();
            this.BothSwayThrust.Reset();
            this.BothYawThrust.Reset();

            // GPS Configurations
            this.GPSSoftwareVersion0.Reset();
            this.GPSSoftwareVersion1.Reset();

            // Vessel Maximum Velocities
            this.MaximumSwayVelocity.Reset();
            this.MaximumYawVelocity.Reset();

            // Calculated Gains
            this.SurgePositionProportionalGain.Reset();
            this.SurgeRateProportionalGain.Reset();
            this.SurgeRateIntegralGain.Reset();
            this.SurgeRateAntiWindupFactor.Reset();

            this.SwayPositionProportionalGain.Reset();
            this.SwayRateProportionalGain.Reset();
            this.SwayRateIntegralGain.Reset();
            this.SwayRateAntiWindupFactor.Reset();

            this.YawPositionProportionalGain.Reset();
            this.YawRateProportionalGain.Reset();
            this.YawRateIntegralGain.Reset();
            this.YawRateAntiWindupFactor.Reset();

            this.AdvancedControlsIdleJack.Reset();

            this.GPSAntennaOffsetX.Reset();
            this.GPSAntennaOffsetY.Reset();
            this.GPSAntennaOffsetZ.Reset();

            this.LatitudeDelay.Reset();
            this.LongitudeDelay.Reset();
            this.RollDelay.Reset();
            this.PitchDelay.Reset();
            this.YawDelay.Reset();
            this.RollVelocityDelay.Reset();
            this.PitchVelocityDelay.Reset();
            this.YawVelocityDelay.Reset();
            this.NorthVelocityDelay.Reset();
            this.EastVelocityDelay.Reset();

            this.RollFilterTimeConstant.Reset();
            this.PitchFilterTimeConstant.Reset();
            this.RollVelocityFilterTimeConstant.Reset();
            this.PitchVelocityFilterTimeConstant.Reset();
            this.NorthVelocityFilterTimeConstant.Reset();
            this.EastVelocityFilterTimeConstant.Reset();

            this.VesselSetPointSurgeFilterTimeConstant.Reset();
            this.VesselSetPointSwayFilterTimeConstant.Reset();
            this.VesselSetPointYawFilterTimeConstant.Reset();
            this.VesselVelocitySurgeFilterTimeConstant.Reset();
            this.VesselVelocitySwayFilterTimeConstant.Reset();
            this.VesselVelocityYawFilterTimeConstant.Reset();
            this.ThreeAxisInputSurgeFilterTimeConstant.Reset();
            this.ThreeAxisInputSwayFilterTimeConstant.Reset();
            this.ThreeAxisInputYawFilterTimeConstant.Reset();

            base.ResetMeasurements();
        }
    }
}
