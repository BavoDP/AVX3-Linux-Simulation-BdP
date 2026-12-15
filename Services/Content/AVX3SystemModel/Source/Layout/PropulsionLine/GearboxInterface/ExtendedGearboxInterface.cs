using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Serialization;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ExtendedGearboxInterface : SystemFunction
    {
        // An Extended Gearbox Interface consists of:
        //    Gearbox Drive2 Solenoid Interface
        //    Optional Gearbox ShiftInhibit Input
        //    Optional Hydraulic Oil Temperature Input
        //    Optional Hydraulic Oil Pressure Input
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ExtendedGearboxInterface()
        {
            this.GearboxDrive2SolenoidInterface = new GearboxSolenoidInterface();
            this.GearboxShiftInhibitInputIsFitted = new BooleanDataValue( false );
            this.HydraulicOilTemperatureInputIsFitted = new BooleanDataValue( false );
            this.HydraulicOilPressureInputIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "GearboxDrive2SolenoidInterface" )]
        public GearboxSolenoidInterface GearboxDrive2SolenoidInterface { get; set; }

        [XmlElement( "GearboxShiftInhibitInputIsFitted" )]
        public BooleanDataValue GearboxShiftInhibitInputIsFitted { get; set; }

        [XmlElement( "HydraulicOilTemperatureInputIsFitted" )]
        public BooleanDataValue HydraulicOilTemperatureInputIsFitted { get; set; }

        [XmlElement( "HydraulicOilPressureInputIsFitted" )]
        public BooleanDataValue HydraulicOilPressureInputIsFitted { get; set; }

        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }

        [XmlIgnore]
        public override IEnumerable<UnitReference> ProviderReferences => base.ProviderReferences.CollateReferences( this.GearboxDrive2SolenoidInterface );
    }
}