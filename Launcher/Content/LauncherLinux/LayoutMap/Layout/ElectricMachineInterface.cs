using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ElectricMachineInterface : SystemFunction
    {

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ElectricMachineInterface()
        {
            this.AlarmIndicationIsFitted = string.Empty;
            this.GearboxInterlockIsFitted = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }

        [XmlElement( "AlarmIndicationIsFitted" )]
        public string AlarmIndicationIsFitted { get; set; }

        [XmlElement( "GearboxInterlockIsFitted" )]
        public string GearboxInterlockIsFitted { get; set; }
    }
}