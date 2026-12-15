using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Helm Input Unit
    //
    public abstract class HIU : CIU
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HIU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public Helm Helm { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is Helm )
            {
                this.Helm = systemFunction as Helm;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}

