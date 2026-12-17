using System;
using System.Xml.Serialization;
using System.Linq;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JetInterface : SystemFunction
    {
        // A Jet Interface consists of:
        //     Optional Shaft Speed Input
        //     Optional Steering Nozzle Interface
        //     Optional Reverse Duct Interface
        //     Optional Trim Nozzle Interface
        //     Optional Hydraulic Pump Interface
        //     Optional Auxiliary Hydraulic Pump Interface
        //     Optional Bearing Temperature Input (measured through jet housing)
        //     Optional Bearing Oil Pump Interface
        //     Optional Forced-Water Lubrication Pump Interface
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public JetInterface()
        {
            // Need to create all the interfaces even though they are not fitted 
            // so that they are available for Static Data Setters to access.
            this.ShaftSpeedInputIsFitted = string.Empty;

            this.BearingTemperatureInputIsFitted = string.Empty;
            this.BearingOilLevelInputIsFitted = string.Empty;

            this.SteeringNozzleIsFitted = string.Empty;
            this.SteeringNozzleInterface = new SteeringNozzleInterface();

            this.ReverseDuctIsFitted = string.Empty;
            this.ReverseDuctInterface = new ReverseDuctInterface();

            this.TrimNozzleIsFitted = string.Empty;
            this.TrimNozzleInterface = new TrimNozzleInterface();

            this.HydraulicOilPumpIsFitted = string.Empty;
            this.HydraulicOilPumpInterface = new HydraulicOilPumpInterface();

            this.BearingOilPumpIsFitted = string.Empty;
            this.BearingOilPumpInterface = new BearingOilPumpInterface();

            this.AuxiliaryHydraulicOilPumpIsFitted = string.Empty;
            this.AuxiliaryHydraulicOilPumpInterface = new AuxiliaryHydraulicOilPumpInterface();

            this.ForcedWaterLubricationPumpIsFitted = string.Empty;
            this.ForcedWaterLubricationPumpInterface = new ForcedWaterLubricationPumpInterface();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("ShaftSpeedInputIsFitted")]
        public string ShaftSpeedInputIsFitted { get; set; }

        [XmlElement("SteeringNozzleIsFitted")]
        public string SteeringNozzleIsFitted { get; set; }

        [XmlElement("SteeringNozzleInterface")]
        public SteeringNozzleInterface SteeringNozzleInterface { get; set; }

        [XmlElement("ReverseDuctIsFitted")]
        public string ReverseDuctIsFitted { get; set; }

        [XmlElement("ReverseDuctInterface")]
        public ReverseDuctInterface ReverseDuctInterface { get; set; }

        [XmlElement("TrimNozzleIsFitted")]
        public string TrimNozzleIsFitted { get; set; }

        [XmlElement("TrimNozzleInterface")]
        public TrimNozzleInterface TrimNozzleInterface { get; set; }

        [XmlElement("HydraulicOilPumpIsFitted")]
        public string HydraulicOilPumpIsFitted { get; set; }

        [XmlElement("HydraulicOilPumpInterface")]
        public HydraulicOilPumpInterface HydraulicOilPumpInterface { get; set; }

        [XmlElement("AuxiliaryHydraulicOilPumpIsFitted")]
        public string AuxiliaryHydraulicOilPumpIsFitted { get; set; }

        [XmlElement("AuxiliaryHydraulicOilPumpInterface")]
        public AuxiliaryHydraulicOilPumpInterface AuxiliaryHydraulicOilPumpInterface { get; set; }

        [XmlElement("BearingTemperatureInputIsFitted")]
        public string BearingTemperatureInputIsFitted { get; set; }

        [XmlElement("BearingOilLevelInputIsFitted")]
        public string BearingOilLevelInputIsFitted { get; set; }

        [XmlElement("BearingOilPumpIsFitted")]
        public string BearingOilPumpIsFitted { get; set; }

        [XmlElement("BearingOilPumpInterface")]
        public BearingOilPumpInterface BearingOilPumpInterface { get; set; }

        [XmlElement("ForcedWaterLubricationPumpIsFitted")]
        public string ForcedWaterLubricationPumpIsFitted { get; set; }

        [XmlElement("ForcedWaterLubricationPumpInterface")]
        public ForcedWaterLubricationPumpInterface ForcedWaterLubricationPumpInterface { get; set; }

    }
}