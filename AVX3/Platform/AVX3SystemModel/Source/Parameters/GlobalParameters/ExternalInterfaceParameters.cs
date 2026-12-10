using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ExternalInterfaceParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ExternalInterfaceParameters()
        {
            this.ExternalControlInterfaceParameters = new ExternalControlInterfaceParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("ExternalControlInterfaceParameters")]
        public ExternalControlInterfaceParameters ExternalControlInterfaceParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            this.ExternalControlInterfaceParameters.UpdateDefaultedParameters();
        }
    }
}