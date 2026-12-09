using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Local Control Unit
    //
    public class LCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LCU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public LocalDemandController LocalDemandController { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is LocalDemandController )
            {
                this.LocalDemandController = systemFunction as LocalDemandController;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
