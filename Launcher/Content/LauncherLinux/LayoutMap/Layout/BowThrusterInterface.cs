using System;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BowThrusterInterface : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BowThrusterInterface()
        {
            this.Location = "None";
            this.Index = UInt32.MaxValue;

            this.HydraulicOilPumpIsFitted = string.Empty;
            this.HydraulicOilPumpInterface = new HydraulicOilPumpInterface();
            this.DeployOutputIsFitted = string.Empty;
            this.FaultInputIsFitted = string.Empty;
            this.ShaftSpeedInputIsFitted = string.Empty;
            this.IsAvailableInputIsFitted = string.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        // AVX3Types.InputTarget is use instead of PropulsionLineLocation.
        // We only need Port, Starboard, Centre and None
        [XmlElement( "Location" )]
        public String Location { get; set; }

        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "HydraulicOilPumpIsFitted" )]
        public String HydraulicOilPumpIsFitted { get; set; }

        [XmlElement( "HydraulicOilPumpInterface" )]
        public HydraulicOilPumpInterface HydraulicOilPumpInterface { get; set; }

        [XmlElement( "DeployOutputIsFitted" )]
        public String DeployOutputIsFitted { get; set; }

        [XmlElement( "FaultInputIsFitted" )]
        public String FaultInputIsFitted { get; set; }

        [XmlElement( "ShaftSpeedInputIsFitted" )]
        public String ShaftSpeedInputIsFitted { get; set; }

        [XmlElement( "IsAvailableInputIsFitted" )]
        public String IsAvailableInputIsFitted { get; set; }

    }
}