using System;
using System.Linq;
using System.Xml.Serialization;
using System.Collections.Generic;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DesignedSystem 
    {
        public const string CrossSegmentCableIdentifier = "X";
        public const string PropulsionSegmentCableIdentifier = "CTCM";
        public const string BackupBusCableIdentifier = "BK";
        public const string ExtensionBusCableIdentifier = "EX";
        public const string PropulsionLineBusCableIdentifier = "JT";
        public const string PowerCableIdentifier = "PW";
        public const string BatteryCableIdentifier = "BT";
        public const string EngineCableIdentifier = "EN";
        public const string GearboxCableIdentifier = "GB";
        public const string AutopilotCableIdentifier = "API";
        public const string GPSAntennaCableIdentifier = "GPS";
        public const string VoyageDataRecorderCableIdentifier = "VDRI";
        public const string HandHeldRemoteCableIdentifier = "HRJ";
        public const string HRIConsoleCableIdentifier = "HRI";
        public const string RTCMCableIdentifier = "RTCM";


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DesignedSystem()
        {
            this.CrossBuses = new Collection<CrossBus>();
            this.ExtensionBuses = new Collection<ExtensionBus>();
            this.RingBus = new RingBus();
            this.CCUs = new Collection<CCU>();
            this.PropulsionLineBuses = new Collection<PropulsionLineBus>();
            this.BackupBuses = new Collection<BackupBus>();
            this.PowerCables = new Collection<Cable>();

            this.UnitLookup = new Dictionary<UInt32, Unit>();

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlArray( "CrossBuses" )]
        [XmlArrayItem( "CrossBus" )]
        public Collection<CrossBus> CrossBuses { get; set; }

        [XmlArray( "ExtensionBuses" )]
        [XmlArrayItem( "ExtensionBus" )]
        public Collection<ExtensionBus> ExtensionBuses { get; set; }

        [XmlElement( "RingBus" )]
        public RingBus RingBus { get; set; }

        [XmlArray( "CCUs" )]
        [XmlArrayItem( "CCU" )]
        public Collection<CCU> CCUs { get; set; }

        [XmlArray( "PropulsionLineBuses" )]
        [XmlArrayItem( "PropulsionLineBus" )]
        public Collection<PropulsionLineBus> PropulsionLineBuses { get; set; }

        [XmlArray( "BackupBuses" )]
        [XmlArrayItem( "BackupBus" )]
        public Collection<BackupBus> BackupBuses { get; set; }

        [XmlArray( "PowerCables" )]
        [XmlArrayItem( "PowerCable" )]
        public Collection<Cable> PowerCables { get; set; }


        // Key: Design reference; Value: Unit
        [XmlIgnore()]
        public Dictionary<UInt32, Unit> UnitLookup { get; private set; }

    }
}
