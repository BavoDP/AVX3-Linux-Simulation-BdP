using System.Xml.Serialization;
using System.Collections.Generic;


namespace HamJet.Models.SystemModels.AVX3
{
    public class OperatorHMI : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public OperatorHMI()
        {
            this.Role = "Primary";
            this.AssociatedAlarmAckOrSilenceInputIsFitted = string.Empty;
            this.AssociatedAlarmAckOrSilenceInput = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Role" )]
        public string Role { get; set; }

        [XmlElement( "AssociatedAlarmAckOrSilenceInputIsFitted" )]
        public string AssociatedAlarmAckOrSilenceInputIsFitted { get; set; }

        [XmlElement( "AssociatedAlarmAckOrSilenceInput" )]
        public string AssociatedAlarmAckOrSilenceInput  { get; set; }


    }
}
