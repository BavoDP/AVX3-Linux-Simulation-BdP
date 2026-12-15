using System;
using System.Xml.Serialization;

namespace HamJet.Services.Models.Support.Vessels.AVXControl
{
    public class JetControlParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetControlParameters()
        {
            this.SteeringPositionControlParameters = new JetAxisPositionControlParameters();
            this.SteeringCurrentControlParameters = new JetAxisCurrentControlParameters();

            this.ReversePositionControlParameters = new JetAxisPositionControlParameters();
            this.ReverseCurrentControlParameters = new JetAxisCurrentControlParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "SteeringPositionControlParameters" )]
        public JetAxisPositionControlParameters SteeringPositionControlParameters { get; set; }

        [XmlElement( "SteeringCurrentControlParameters" )]
        public JetAxisCurrentControlParameters SteeringCurrentControlParameters { get; set; }

        [XmlElement( "ReversePositionControlParameters" )]
        public JetAxisPositionControlParameters ReversePositionControlParameters { get; set; }

        [XmlElement( "ReverseCurrentControlParameters" )]
        public JetAxisCurrentControlParameters ReverseCurrentControlParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            this.SteeringPositionControlParameters.UpdateDefaultedParameters();

            this.SteeringCurrentControlParameters.UpdateDefaultedParameters();

            this.ReversePositionControlParameters.UpdateDefaultedParameters();

            this.ReverseCurrentControlParameters.UpdateDefaultedParameters();
        }
    }
}
