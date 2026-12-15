using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class ThreeAxisControlSetupSession : Session
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ThreeAxisControlSetupSession()
            : base( "ThreeAxisControlSetup" )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.SwayHeadingCompensation = new Measurement();
            this.SwaySurgeCompensation = new Measurement();
            this.MaximumThrottle = new Measurement();
            this.MaximumAheadThrottle = new Measurement();
            this.MaximumAsternThrottle = new Measurement();
            this.MaximumSwayThrottleWithoutBowThruster = new Measurement();
            this.MaximumSwayThrottleWithBowThruster = new Measurement();
            this.MaximumYawThrottle = new Measurement();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "SwayHeadingCompensation" )]
        public Measurement SwayHeadingCompensation { get; set; }

        [XmlElement( "SwaySurgeCompensation" )]
        public Measurement SwaySurgeCompensation { get; set; }

        [XmlElement( "MaximumThrottle" )]
        public Measurement MaximumThrottle { get; set; }

        [XmlElement( "MaximumAheadThrottle" )]
        public Measurement MaximumAheadThrottle { get; set; }

        [XmlElement( "MaximumAsternThrottle" )]
        public Measurement MaximumAsternThrottle { get; set; }

        [XmlElement( "MaximumSwayThrottleWithoutBowThruster" )]
        public Measurement MaximumSwayThrottleWithoutBowThruster { get; set; }

        [XmlElement( "MaximumSwayThrottleWithBowThruster" )]
        public Measurement MaximumSwayThrottleWithBowThruster { get; set; }

        [XmlElement( "MaximumYawThrottle" )]
        public Measurement MaximumYawThrottle { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ResetMeasurements()
        {
            this.SwayHeadingCompensation.Reset();
            this.SwaySurgeCompensation.Reset();
            this.MaximumThrottle.Reset();
            this.MaximumAheadThrottle.Reset();
            this.MaximumAsternThrottle.Reset();
            this.MaximumSwayThrottleWithoutBowThruster.Reset();
            this.MaximumSwayThrottleWithBowThruster.Reset();
            this.MaximumYawThrottle.Reset();

            base.ResetMeasurements();
        }
    }
}
