using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Propulsion Control Expansion Unit
    //
    public class PCXU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCXU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public IOExpander IOExpander { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is IOExpander )
            {
                this.IOExpander = systemFunction as IOExpander;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
