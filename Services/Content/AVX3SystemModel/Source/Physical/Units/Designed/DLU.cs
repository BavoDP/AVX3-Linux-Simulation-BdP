using System;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    // Dual Lever Unit
    //
    public class DLU : CIU
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DLU()
        {
            this.IsLeftSide = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public TargetedInput Input0 { get; private set; }

        [XmlIgnore()]
        public TargetedInput Input1 { get; private set; }

        [XmlIgnore()]
        public bool IsLeftSide { get; set; }

        [XmlIgnore()]
        public bool InputsAreMixed => ( Input0.Surface.Value != Input1.Surface.Value );

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is TargetedInput )
            {
                var input = systemFunction as TargetedInput;

                if ( input != null )
                {
                    if ( input.ProviderInstance == 0 )
                    {
                        this.Input0 = input;
                    }
                    else if ( input.ProviderInstance == 1 )
                    {
                        this.Input1 = input;
                    }
                    else
                    {
                        // Instance not valid
                    }
                }
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
