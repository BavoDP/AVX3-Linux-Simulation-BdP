using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Dynamic Positioning Interface Unit
    //
    public class DPIU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DPIU()
        {

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public DynamicPositioningControlInterface DynamicPositioningControlInterface { get; private set; }

        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is DynamicPositioningControlInterface )
            {
                this.DynamicPositioningControlInterface = systemFunction as DynamicPositioningControlInterface;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
