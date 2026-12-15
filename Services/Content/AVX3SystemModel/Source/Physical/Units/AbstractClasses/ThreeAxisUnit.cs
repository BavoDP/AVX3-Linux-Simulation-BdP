using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // ThreeAxis Unit
    //
    public abstract class ThreeAxisUnit : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ThreeAxisUnit()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public ThreeAxisControlSet ThreeAxisControlSet { get; private set; }

        [XmlIgnore()]
        public AdvancedControlModeInputs AdvancedControlModeInputs { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction(SystemFunction systemFunction)
        {
            if ( systemFunction is ThreeAxisControlSet )
            {
                this.ThreeAxisControlSet = systemFunction as ThreeAxisControlSet;
            }
            else if ( systemFunction is AdvancedControlModeInputs )
            {
                this.AdvancedControlModeInputs = systemFunction as AdvancedControlModeInputs;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
