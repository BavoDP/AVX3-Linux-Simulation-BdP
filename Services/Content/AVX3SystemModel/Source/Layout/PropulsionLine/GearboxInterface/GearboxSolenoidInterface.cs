using System;
using System.Xml.Serialization;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class GearboxSolenoidInterface : SystemFunction
    {
        // An Gearbox Solenoid Interface consists of:
        //    Gearbox Solenoid Output
        //    Optional Gearbox Solenoid State Input
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GearboxSolenoidInterface()
        {
            this.GearboxSolenoidStateInputIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "GearboxSolenoidStateInputIsFitted" )]
        public BooleanDataValue GearboxSolenoidStateInputIsFitted { get; set; }

        [XmlIgnore()]
        public SystemFunction ParentGearboxInterface { get; set; }
    }
}