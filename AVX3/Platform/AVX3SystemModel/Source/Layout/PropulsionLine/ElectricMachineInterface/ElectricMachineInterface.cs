using HamJet.Models.Support;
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
            this.AlarmIndicationIsFitted = new BooleanDataValue( false );
            this.GearboxInterlockIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }

        [XmlElement( "AlarmIndicationIsFitted" )]
        public BooleanDataValue AlarmIndicationIsFitted { get; set; }

        [XmlElement( "GearboxInterlockIsFitted" )]
        public BooleanDataValue GearboxInterlockIsFitted { get; set; }
    }
}