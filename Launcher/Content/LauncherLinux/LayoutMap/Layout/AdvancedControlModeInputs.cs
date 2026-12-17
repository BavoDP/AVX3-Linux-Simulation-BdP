using System.Xml.Serialization;

using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AdvancedControlModeInputs : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public AdvancedControlModeInputs()
        {
            this.StationKeepingModeInputIsFitted = string.Empty;
            this.VirtualAnchorModeInputIsFitted = string.Empty;
            this.StationKeepingModeInput = string.Empty;
            this.VirtualAnchorModeInput = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "StationKeepingModeInputIsFitted" )]
        public string StationKeepingModeInputIsFitted { get; set; }

        [XmlElement( "StationKeepingModeInput" )]
        public String StationKeepingModeInput { get; set; }

        [XmlElement( "VirtualAnchorModeInputIsFitted" )]
        public string VirtualAnchorModeInputIsFitted { get; set; }

        [XmlElement( "VirtualAnchorModeInput" )]
        public string VirtualAnchorModeInput { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
    }
}