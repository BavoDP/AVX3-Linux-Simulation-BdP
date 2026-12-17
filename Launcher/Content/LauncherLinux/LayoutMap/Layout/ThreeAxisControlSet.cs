using System.Collections.Generic;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public enum ThreeAxisControlSetType
    {
        MouseBoat = 0,
        ManoeuvringJoystick = 1,
        HandheldRemote = 2,
        TwoAxisManoeuvringJoystick = 3,
    }

    public class ThreeAxisControlSet : RemoteControlSet
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ThreeAxisControlSet()
        {
            this.Type = "MouseBoat";
            this.GainInputsAreFitted = string.Empty;
            this.ThrustHoldModeInputIsFitted = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("Type")]
        public string Type { get; set; }

        [XmlElement( "GainInputsAreFitted" )]
        public string GainInputsAreFitted { get; set; }

        [XmlElement( "GainInputs" )]
        public GainInputs GainInputs { get; set; }

        [XmlElement( "ThrustHoldModeInputIsFitted" )]
        public string ThrustHoldModeInputIsFitted { get; set; }

        [XmlElement("ThrustHoldModeInput")]
        public string ThrustHoldModeInput { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
