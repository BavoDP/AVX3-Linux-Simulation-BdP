using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class PropulsionLineSetupSession : Session
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public PropulsionLineSetupSession()
            : base( PropulsionLineLocation.Unknown.ToString() )
        {
            // This parameterless constructor is required for XmlSerializer
            // and shouldn't be used otherwise
        }

        public PropulsionLineSetupSession( PropulsionLineLocation location )
            : base( location.ToString() )
        {
            this.InitialiseProperties( location );
        }

        private void InitialiseProperties( PropulsionLineLocation location )
        {
            this.Location = location;

            this.SteeringLowEndstop = new DualMeasurement();
            this.SteeringHighEndstop = new DualMeasurement();

            this.ReverseLowEndstop = new DualMeasurement();
            this.ReverseHighEndstop = new DualMeasurement();

            this.SteeringMidpoint = new DualMeasurement();
            this.ReverseMidpoint = new DualMeasurement();
            this.LinearSteeringMidpoint = new Measurement();
            this.LinearReverseMidpoint = new Measurement();

            this.SteeringMinusIDeadband = new Measurement();
            this.SteeringPlusIDeadband = new Measurement();

            this.ReverseMinusIDeadband = new Measurement();
            this.ReversePlusIDeadband = new Measurement();

            this.ThrottleOutputs = new List<Measurement>();
            this.ShaftSpeeds = new List<Measurement>();

            this.AheadThrust = new Measurement();
            this.AsternThrust = new Measurement();
            this.SwayThrust = new Measurement();

            this.ThrottleControllerMaximumContribution = new Measurement();
            this.ThrottleControllerProportionalGain = new Measurement();
            this.ThrottleControllerIntegralGain = new Measurement();
            this.ThrottleControllerAntiWindupFactor = new Measurement();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public PropulsionLineLocation Location { get; private set; }

        [XmlElement( "SteeringLowEndstop" )]
        public DualMeasurement SteeringLowEndstop { get; set; }

        [XmlElement( "SteeringHighEndstop" )]
        public DualMeasurement SteeringHighEndstop { get; set; }

        [XmlElement( "ReverseLowEndstop" )]
        public DualMeasurement ReverseLowEndstop { get; set; }

        [XmlElement( "ReverseHighEndstop" )]
        public DualMeasurement ReverseHighEndstop { get; set; }

        [XmlElement( "SteeringMidpoint" )]
        public DualMeasurement SteeringMidpoint { get; set; }

        [XmlElement( "ReverseMidpoint" )]
        public DualMeasurement ReverseMidpoint { get; set; }

        [XmlElement( "LinearSteeringMidpoint" )]
        public Measurement LinearSteeringMidpoint { get; set; }

        [XmlElement( "LinearReverseMidpoint" )]
        public Measurement LinearReverseMidpoint { get; set; }

        [XmlElement( "SteeringMinusIDeadband" )]
        public Measurement SteeringMinusIDeadband { get; set; }

        [XmlElement( "SteeringPlusIDeadband" )]
        public Measurement SteeringPlusIDeadband { get; set; }

        [XmlElement( "ReverseMinusIDeadband" )]
        public Measurement ReverseMinusIDeadband { get; set; }

        [XmlElement( "ReversePlusIDeadband" )]
        public Measurement ReversePlusIDeadband { get; set; }

        [XmlArray( "ThrottleOutputs" )]
        public List<Measurement> ThrottleOutputs { get; set; }

        [XmlArray( "ShaftSpeeds" )]
        public List<Measurement> ShaftSpeeds { get; set; }

        [XmlElement( "AheadThrust" )]
        public Measurement AheadThrust { get; set; }

        [XmlElement( "AsternThrust" )]
        public Measurement AsternThrust { get; set; }

        [XmlElement( "SwayThrust" )]
        public Measurement SwayThrust { get; set; }

        [XmlElement( "ThrottleControllerMaximumContribution" )]
        public Measurement ThrottleControllerMaximumContribution { get; set; }

        [XmlElement( "ThrottleControllerProportionalGain" )]
        public Measurement ThrottleControllerProportionalGain { get; set; }

        [XmlElement( "ThrottleControllerIntegralGain" )]
        public Measurement ThrottleControllerIntegralGain { get; set; }

        [XmlElement( "ThrottleControllerAntiWindupFactor" )]
        public Measurement ThrottleControllerAntiWindupFactor { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public DualMeasurement GetHighEndstopMeasurement( JetAxis axis )
        {
            DualMeasurement endstopMeasurement = null;
            switch ( axis )
            {
                case JetAxis.Steering:
                    endstopMeasurement = this.SteeringHighEndstop;
                    break;
                case JetAxis.Reverse:
                    endstopMeasurement = this.ReverseHighEndstop;
                    break;
                default:
                    // No such measurement
                    break;
            }
            return endstopMeasurement;
        }

        public DualMeasurement GetMidpointMeasurement( JetAxis axis )
        {
            DualMeasurement midpointMeasurement = null;
            switch ( axis )
            {
                case JetAxis.Steering:
                    midpointMeasurement = this.SteeringMidpoint;
                    break;
                case JetAxis.Reverse:
                    midpointMeasurement = this.ReverseMidpoint;
                    break;
                default:
                    // No such measurement
                    break;
            }
            return midpointMeasurement;
        }

        public Measurement GetLinearMidpointMeasurement( JetAxis axis )
        {
            switch ( axis )
            {
                case JetAxis.Steering:
                    return this.LinearSteeringMidpoint;
                case JetAxis.Reverse:
                    return this.LinearReverseMidpoint;
                default:
                    // No such measurement
                    break;
            }
            return null;
        }

        public DualMeasurement GetLowEndstopMeasurement( JetAxis axis )
        {
            DualMeasurement endstopMeasurement = null;
            switch ( axis )
            {
                case JetAxis.Steering:
                    endstopMeasurement = this.SteeringLowEndstop;
                    break;
                case JetAxis.Reverse:
                    endstopMeasurement = this.ReverseLowEndstop;
                    break;
                default:
                    // No such measurement
                    break;
            }
            return endstopMeasurement;
        }

        public Measurement GetPlusIDeadbandMeasurement( JetAxis axis )
        {
            Measurement deadbandMeasurement = null;
            switch ( axis )
            {
                case JetAxis.Steering:
                    deadbandMeasurement = this.SteeringPlusIDeadband;
                    break;
                case JetAxis.Reverse:
                    deadbandMeasurement = this.ReversePlusIDeadband;
                    break;
                default:
                    // No such measurement
                    break;
            }
            return deadbandMeasurement;
        }

        public Measurement GetMinusIDeadbandMeasurement( JetAxis axis )
        {
            Measurement deadbandMeasurement = null;
            switch ( axis )
            {
                case JetAxis.Steering:
                    deadbandMeasurement = this.SteeringMinusIDeadband;
                    break;
                case JetAxis.Reverse:
                    deadbandMeasurement = this.ReverseMinusIDeadband;
                    break;
                default:
                    // No such measurement
                    break;
            }
            return deadbandMeasurement;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ResetMeasurements()
        {
            this.SteeringLowEndstop.Reset();
            this.SteeringHighEndstop.Reset();

            this.ReverseLowEndstop.Reset();
            this.ReverseHighEndstop.Reset();

            this.SteeringMidpoint.Reset();
            this.ReverseMidpoint.Reset();
            this.LinearSteeringMidpoint.Reset();
            this.LinearReverseMidpoint.Reset();

            this.SteeringMinusIDeadband.Reset();
            this.SteeringPlusIDeadband.Reset();

            this.ReverseMinusIDeadband.Reset();
            this.ReversePlusIDeadband.Reset();

            foreach ( var throttleOutput in this.ThrottleOutputs )
            {
                throttleOutput.Reset();
            }

            foreach (var shaftSpeed in this.ShaftSpeeds)
            {
                shaftSpeed.Reset();
            }

            this.AheadThrust.Reset();
            this.AsternThrust.Reset();
            this.SwayThrust.Reset();

            this.ThrottleControllerMaximumContribution.Reset();
            this.ThrottleControllerProportionalGain.Reset();
            this.ThrottleControllerIntegralGain.Reset();
            this.ThrottleControllerAntiWindupFactor.Reset();

            base.ResetMeasurements();
        }
    }
}
