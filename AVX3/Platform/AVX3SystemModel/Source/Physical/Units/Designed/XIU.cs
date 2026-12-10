using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // External Interface Unit
    //
    public class XIU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XIU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public IntegratedBridgeSystemInterface IBSInterface { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is IntegratedBridgeSystemInterface )
            {
                this.IBSInterface = systemFunction as IntegratedBridgeSystemInterface;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
