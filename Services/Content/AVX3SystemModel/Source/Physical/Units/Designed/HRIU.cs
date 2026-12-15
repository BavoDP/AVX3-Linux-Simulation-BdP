using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Handheld Remote Interface Unit
    //
    public class HRIU : ThreeAxisUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HRIU()
        {
            this.HRIUToConsoleCable = new HRIConsoleCable();
            this.ConsoleToHRJUCable = new HandheldRemoteCable();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "HRIUToConsoleCable" )]
        public Cable HRIUToConsoleCable { get; set; }

        [XmlElement( "ConsoleToHRJUCable" )]
        public Cable ConsoleToHRJUCable { get; set; }

        [XmlElement( "HRJU" )]
        public HRJU HRJU { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            base.LinkSystemFunction( systemFunction );
        }
    }
}
