using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class HighSpeedAdvancedControlSetupSession : Session
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HighSpeedAdvancedControlSetupSession()
            : base( "High-speed Advanced Control Setup" )
        {
            // This parameterless constructor is required for XmlSerializer,
            // as well as being a perfectly fine constructor.
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            // Vessel Maximum Velocities
            this.MaximumSurgeVelocity = new Measurement();

            // Calculated Gains
            this.SurgeRateFeedforwardTargetBiasGain = new Measurement();
            this.SurgeRateFeedforwardGain = new Measurement();

            this.YawRateFeedforwardTargetBiasGain = new Measurement();
            this.YawRateFeedforwardGain = new Measurement();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumSurgeVelocity" )]
        public Measurement MaximumSurgeVelocity { get; set; }

        [XmlElement( "SurgeRateFeedforwardTargetBiasGain" )]
        public Measurement SurgeRateFeedforwardTargetBiasGain { get; set; }

        [XmlElement( "SurgeRateFeedforwardGain" )]
        public Measurement SurgeRateFeedforwardGain { get; set; }

        [XmlElement( "YawRateFeedforwardTargetBiasGain" )]
        public Measurement YawRateFeedforwardTargetBiasGain { get; set; }

        [XmlElement( "YawRateFeedforwardGain" )]
        public Measurement YawRateFeedforwardGain { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public Measurement GetMaximumVelocityMeasurement( VesselAxis vesselAxis )
        {
            Measurement maximumVelocity = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    maximumVelocity = this.MaximumSurgeVelocity;
                    break;
                case VesselAxis.Sway:
                case VesselAxis.Yaw:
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

        public Measurement GetRateFeedforwardTargetBiasGainMeasurement( VesselAxis vesselAxis )
        {
            Measurement gain = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    gain = this.SurgeRateFeedforwardTargetBiasGain;
                    break;
                case VesselAxis.Yaw:
                    gain = this.YawRateFeedforwardTargetBiasGain;
                    break;
                case VesselAxis.Sway:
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

        public Measurement GetRateFeedforwardGainMeasurement( VesselAxis vesselAxis )
        {
            Measurement gain = null;
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    gain = this.SurgeRateFeedforwardGain;
                    break;
                case VesselAxis.Yaw:
                    gain = this.YawRateFeedforwardGain;
                    break;
                case VesselAxis.Sway:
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
            // Vessel Maximum Velocities
            this.MaximumSurgeVelocity.Reset();

            // Calculated Gains
            this.SurgeRateFeedforwardTargetBiasGain.Reset();
            this.SurgeRateFeedforwardGain.Reset();

            this.YawRateFeedforwardTargetBiasGain.Reset();
            this.YawRateFeedforwardGain.Reset();

            base.ResetMeasurements();
        }
    }
}
