using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class OverrideInterface : SystemFunction
    {
        // An Override Interface consists of:
        //    Rollover Detection Override Input
        //    GearBox ShiftInhibitOrDisengage Override Input
        //    Engine StartInhibit Override Input

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public OverrideInterface()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }
    }
}