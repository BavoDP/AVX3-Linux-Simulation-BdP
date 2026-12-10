using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.InTech
{
    public class ChargeController : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ChargeController()
        {
            this.Scope = new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );
            this.Address = new IntegerDataValue();
            this.CheckCRCOnSafePlugStates = new BooleanDataValue( false );
            this.ElectricVesselCommunicationControllerID = new TextDataValue("Not Fitted");
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Scope" )]
        public EnumDataValue<ElectricalSystemScope> Scope { get; set; }

        // This is actually conceptually an ISO11783 Address, however EnumDataValues aren't parsed from integers,
        // and I want to avoid an unnecessary dependency on the whole HamJet.CANComms.Interop if I can!
        [XmlElement( "Address" )]
        public IntegerDataValue Address { get; set; }

        [XmlElement( "CheckCRCOnSafePlugStates" )]
        public BooleanDataValue CheckCRCOnSafePlugStates { get; set; }

        [XmlElement( "ElectricVesselCommunicationControllerID" )]
        public TextDataValue ElectricVesselCommunicationControllerID { get; set; }
    }
}
