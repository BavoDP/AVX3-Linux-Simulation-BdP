using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Voyage Data Recorder Interface Unit
    //
    public class VDRIU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VDRIU()
        {
            this.VoyageDataRecorderCable = new VoyageDataRecorderCable();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "VoyageDataRecorderCable" )]
        public Cable VoyageDataRecorderCable { get; set; }

        [XmlIgnore()]
        public VoyageDataRecorderInterface VoyageDataRecorderInterface { get; private set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is VoyageDataRecorderInterface )
            {
                this.VoyageDataRecorderInterface = systemFunction as VoyageDataRecorderInterface;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
