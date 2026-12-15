using System.Xml.Serialization;

namespace CWFHamilton.AVX.DomainModel.Vessel.Layout
{
    public class VesselBus : Bus
    {
        public VesselBus()
            : base() 
        {
            this.ReferenceKey = Reference.GetKey( this.GetType() );
            this.PropulsionControlUnitReferences = new CollectionOfUnitReference();
            this.NetworkTeeUnits = new CollectionOfNetworkTeeUnit();
        }

        [XmlElement( "PrimaryVesselControlUnit" )]
        public VCU VCU { get; set; }
        
        [XmlElement( "SecondaryVesselControlUnitReference" )]
        public UnitReference SecondaryVesselControlUnitReference { get; set; }

        [XmlArray( "PropulsionControlUnitReferences" )]
        [XmlArrayItem( "PropulsionControlUnitReference" )]
        public CollectionOfUnitReference PropulsionControlUnitReferences { get; set; }

        [XmlArray( "NetworkTeeUnits" )]
        [XmlArrayItem( "NetworkTeeUnit" )]
        public CollectionOfNetworkTeeUnit NetworkTeeUnits { get; set; }
    }
}

