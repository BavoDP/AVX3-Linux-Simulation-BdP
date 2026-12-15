using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Data Monitoring Interface Unit
    //
    public class DMIU : Unit
    {
        private bool _nmea2000IsFitted = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DMIU()
        {
            this.DMICable = new DataMonitoringInterfaceCable();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "DMICable" )]
        public Cable DMICable { get; set; }

        [XmlElement( "NMEA2000Cable" )]
        public Cable NMEA2000Cable { get; set; }

        [XmlIgnore()]
        public SystemLogger Logger { get; private set; }

        [XmlIgnore()]
        public bool NMEA2000IsFitted
        {
            get => _nmea2000IsFitted;
            set
            {
                if ( _nmea2000IsFitted != value )
                {
                    _nmea2000IsFitted = value;

                    if ( _nmea2000IsFitted )
                    {
                        this.NMEA2000Cable ??= new NMEA2000Cable();
                    }
                    else
                    {
                        this.NMEA2000Cable = null;
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is SystemLogger )
            {
                this.Logger = systemFunction as SystemLogger;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
