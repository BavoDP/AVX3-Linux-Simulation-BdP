using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Serialization;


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
            this.GearboxDrive2SolenoidInterface = String.Empty;
            this.GearboxShiftInhibitInputIsFitted = string.Empty;
            this.HydraulicOilTemperatureInputIsFitted = string.Empty;
            this.HydraulicOilPressureInputIsFitted = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("GearboxDrive2SolenoidInterface")]
        public String GearboxDrive2SolenoidInterface { get; set; }

        [XmlElement("GearboxShiftInhibitInputIsFitted")]
        public string GearboxShiftInhibitInputIsFitted { get; set; }

        [XmlElement("HydraulicOilTemperatureInputIsFitted")]
        public string HydraulicOilTemperatureInputIsFitted { get; set; }

        [XmlElement("HydraulicOilPressureInputIsFitted")]
        public string HydraulicOilPressureInputIsFitted { get; set; }

    }
}