using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class BowThrusterSetupSession : Session
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public BowThrusterSetupSession()
            : base( InputTarget.None.ToString() )
        {
            // This parameterless constructor is required for XmlSerializer
            // and shouldn't be used otherwise
        }

        public BowThrusterSetupSession( string label, InputTarget location )
            : base( label )
        {
            this.InitialiseProperties( location );
        }

        private void InitialiseProperties( InputTarget location )
        {
            this.Location = location;

            this.PortIDeadband = new Measurement();
            this.StarboardIDeadband = new Measurement();

            this.PortIMax = new Measurement();
            this.StarboardIMax = new Measurement();

            this.SwayThrust = new Measurement();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public InputTarget Location { get; private set; }


        [XmlElement( "PortIDeadband" )]
        public Measurement PortIDeadband { get; set; }

        [XmlElement( "StarboardIDeadband" )]
        public Measurement StarboardIDeadband { get; set; }

        [XmlElement( "PortIMax" )]
        public Measurement PortIMax { get; set; }

        [XmlElement( "StarboardIMax" )]
        public Measurement StarboardIMax { get; set; }

        [XmlElement( "SwayThrust" )]
        public Measurement SwayThrust { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        //public Measurement GetPordIDeadbandMeasurement( JetAxis axis )
        //{
        //    Measurement deadbandMeasurement = null;
        //    switch ( axis )
        //    {
        //        case JetAxis.Steering:
        //            deadbandMeasurement = this.SteeringPlusIDeadband;
        //            break;
        //        case JetAxis.Reverse:
        //            deadbandMeasurement = this.ReversePlusIDeadband;
        //            break;
        //        default:
        //            // No such measurement
        //            break;
        //    }
        //    return deadbandMeasurement;
        //}

        //public Measurement GetStarboardIDeadbandMeasurement( JetAxis axis )
        //{
        //    Measurement deadbandMeasurement = null;
        //    switch ( axis )
        //    {
        //        case JetAxis.Steering:
        //            deadbandMeasurement = this.SteeringMinusIDeadband;
        //            break;
        //        case JetAxis.Reverse:
        //            deadbandMeasurement = this.ReverseMinusIDeadband;
        //            break;
        //        default:
        //            // No such measurement
        //            break;
        //    }
        //    return deadbandMeasurement;
        //}

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ResetMeasurements()
        {
            this.PortIDeadband.Reset();
            this.StarboardIDeadband.Reset();

            this.PortIDeadband.Reset();
            this.StarboardIDeadband.Reset();

            this.SwayThrust.Reset();

            base.ResetMeasurements();
        }
    }
}
