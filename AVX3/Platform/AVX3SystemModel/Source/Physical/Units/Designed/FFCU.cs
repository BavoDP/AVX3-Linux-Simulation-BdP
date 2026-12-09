using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Fire Fighting Control Unit
    //
    public class FFCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FFCU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public FireFightingControlSet FireFightingControlSet { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is FireFightingControlSet )
            {
                this.FireFightingControlSet = systemFunction as FireFightingControlSet;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
