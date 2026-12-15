using System.Xml.Serialization;

namespace CWFHamilton.AVX.DomainModel.Vessel.Layout
{
    public class SensorBus : Bus
    {
        public SensorBus() : base()
        {
            this.ReferenceKey = Reference.GetKey( this.GetType() ); 
            this.SensorInterfaceUnits = new CollectionOfSensorInterfaceUnit();
        }

        [XmlArray( "SensorInterfaceUnits" )]
        [XmlArrayItem( "SensorInterfaceUnit" )]
        public CollectionOfSensorInterfaceUnit SensorInterfaceUnits { get; set; }
    }
}
