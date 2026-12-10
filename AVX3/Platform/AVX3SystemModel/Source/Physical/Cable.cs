using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace CWFHamilton.AVX.DomainModel.Vessel.Layout
{
    public enum CableType
    {
        FourCore = 0,
        EightCore = 1
    }

    public class CollectionOfCable : Collection<Cable> { }

    public class FourCoreCable : Cable { }

    public class EightCoreCable : Cable { }

    [XmlInclude( typeof( FourCoreCable ) )]
    [XmlInclude( typeof( EightCoreCable ) )]
    public abstract class Cable
    {
        [XmlElement( "Length" )]
        public uint Length { get; set; }

        [XmlElement( "ConnectedUnit1" )]
        public Reference ConnectedUnit1 { get; set; }
        
        [XmlElement( "ConnectedUnit2" )]
        public Reference ConnectedUnit2 { get; set; }
    }
}
