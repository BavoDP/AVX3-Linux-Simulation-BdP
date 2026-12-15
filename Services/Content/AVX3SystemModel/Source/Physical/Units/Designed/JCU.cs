using System;
using System.Xml.Serialization;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    // Jet Control Unit
    //
    public class JCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JCU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public bool HasSteering => ( this.SteeringNozzleInterface != null );

        [XmlIgnore()]
        public bool HasBearingShaftSpeed => ( this.JetInterface != null );

        [XmlIgnore()]
        public bool HasReverse => ( this.ReverseDuctInterface != null );

        [XmlIgnore()]
        public bool HasHydraulic => ( this.HydraulicPumpInterface != null );

        [XmlIgnore()]
        public JetInterface JetInterface { get; private set; }

        [XmlIgnore()]
        public SteeringNozzleInterface SteeringNozzleInterface { get; private set; }

        [XmlIgnore()]
        public ReverseDuctInterface ReverseDuctInterface { get; private set; }

        [XmlIgnore()]
        public HydraulicOilPumpInterface HydraulicPumpInterface { get; private set; }

        [XmlIgnore()]
        public BearingOilPumpInterface BearingOilPumpInterface { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is JetInterface )
            {
                this.JetInterface = systemFunction as JetInterface;
            }
            else if ( systemFunction is SteeringNozzleInterface )
            {
                this.SteeringNozzleInterface = systemFunction as SteeringNozzleInterface;
            }
            else if ( systemFunction is ReverseDuctInterface )
            {
                this.ReverseDuctInterface = systemFunction as ReverseDuctInterface;
            }
            else if ( systemFunction is HydraulicOilPumpInterface )
            {
                this.HydraulicPumpInterface = systemFunction as HydraulicOilPumpInterface;
            }
            else if ( systemFunction is BearingOilPumpInterface )
            {
                this.BearingOilPumpInterface = systemFunction as BearingOilPumpInterface;
            }
            else
            {
                // Unknown / Not Applicable System Function
                // Do nothing
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
