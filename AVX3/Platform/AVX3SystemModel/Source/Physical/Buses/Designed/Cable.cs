using System.Xml.Serialization;
using System.Collections.ObjectModel;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlInclude( typeof( BatteryCable ) )]
    [XmlInclude( typeof( EngineCable ) )]
    [XmlInclude( typeof( GearboxCable ) )]
    [XmlInclude( typeof( AutopilotCable ) )]
    [XmlInclude( typeof( GPSAntennaCable ) )]
    [XmlInclude( typeof( DataMonitoringInterfaceCable ) )]
    [XmlInclude( typeof( NMEA2000Cable ) )]
    [XmlInclude( typeof( RTCMCable ) )]
    [XmlInclude( typeof( VoyageDataRecorderCable ) )]
    [XmlInclude( typeof( HandheldRemoteCable ) )]
    [XmlInclude( typeof( HRIConsoleCable ) )]
    [XmlInclude( typeof( TwoWayCable ) )]
    [XmlInclude( typeof( FourCoreCable ) )]
    [XmlInclude( typeof( SixCoreCable ) )]
    [XmlInclude( typeof( EightCoreCable ) )]
    public abstract class Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public Cable()
        {
            this.Identifier = "??";
        }

        public Cable( string identifier )
        {
            this.Identifier = identifier;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Length" )]
        public double Length { get; set; }

        [XmlElement( "Identifier" )]
        public string Identifier { get; set; }

        [XmlElement( "ConnectedUnit1" )]
        public UnitReference ConnectedUnit1Reference { get; set; }

        [XmlElement( "ConnectedUnit2" )]
        public UnitReference ConnectedUnit2Reference { get; set; }
    }

    public class BatteryCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryCable()
            : base( DesignedSystem.BatteryCableIdentifier )
        {
        }

        public BatteryCable( int batteryInstance )
            : base( DesignedSystem.BatteryCableIdentifier )
        {
            this.BatteryInstance = batteryInstance;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BatteryInstance" )]
        public int BatteryInstance { get; set; }
    }

    public class EngineCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EngineCable()
            : base( DesignedSystem.EngineCableIdentifier )
        {
        }
    }

    public class GearboxCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GearboxCable()
            : base( DesignedSystem.GearboxCableIdentifier )
        {
        }
    }

    public class AutopilotCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AutopilotCable()
            : base( DesignedSystem.AutopilotCableIdentifier )
        {
            this.Length = 5.0;
        }
    }

    public class GPSAntennaCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GPSAntennaCable()
            : base( DesignedSystem.GPSAntennaCableIdentifier )
        {
        }
    }

    public class RTCMCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public RTCMCable()
            : base( DesignedSystem.RTCMCableIdentifier )
        {
        }
    }

    public class DataMonitoringInterfaceCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DataMonitoringInterfaceCable()
        {
        }
    }

    public class NMEA2000Cable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NMEA2000Cable()
        {
        }
    }

    public class VoyageDataRecorderCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VoyageDataRecorderCable()
            : base( DesignedSystem.VoyageDataRecorderCableIdentifier )
        {
            this.Length = 20.0;
        }
    }
    public class HandheldRemoteCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HandheldRemoteCable()
            : base( DesignedSystem.HandHeldRemoteCableIdentifier )
        {
        }
    }

    public class HRIConsoleCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HRIConsoleCable()
            : base( DesignedSystem.HRIConsoleCableIdentifier )
        {
        }
    }

    public class TwoWayCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TwoWayCable()
            : base( DesignedSystem.PowerCableIdentifier )
        {
        }

        public TwoWayCable( NetworkIdentifier network )
            : base( DesignedSystem.PowerCableIdentifier )
        {
            this.Network = network;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Network" )]
        public NetworkIdentifier Network { get; set; }
    }

    public class FourCoreCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FourCoreCable()
            : base( DesignedSystem.BackupBusCableIdentifier )
        {
        }
    }

    // PENDING: This is actually a SevenCoreCable but a name change will
    // mean a breaking change to the format of LayoutMap files so we will
    // fix it later as part of a PBI to support multiple formats of data
    // structures in the repository.
    public class SixCoreCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SixCoreCable()
            : base( DesignedSystem.ExtensionBusCableIdentifier )
        {
        }
    }

    public class EightCoreCable : Cable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EightCoreCable()
            : base( "??" )
        {
        }

        public EightCoreCable( string identifier )
            : base ( identifier )
        {
        }
    }
}
