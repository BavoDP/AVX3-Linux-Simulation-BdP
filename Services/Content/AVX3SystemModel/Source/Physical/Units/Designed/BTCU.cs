using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Bow Thruster Controller Unit
    //
    public class BTCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BTCU()
        {
        }

        [XmlIgnore()]
        public BowThrusterInterface BowThrusterInterface { get; private set; }

        [XmlIgnore()]
        public HydraulicOilPumpInterface HydraulicPumpInterface { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is BowThrusterInterface )
            {
                this.BowThrusterInterface = systemFunction as BowThrusterInterface;
            }
            else if ( systemFunction is HydraulicOilPumpInterface )
            {
                this.HydraulicPumpInterface = systemFunction as HydraulicOilPumpInterface;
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
