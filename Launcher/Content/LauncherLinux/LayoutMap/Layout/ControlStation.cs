using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ControlStation
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ControlStation()
        {
            this.Index = UInt32.MaxValue;
            this.Name = "Unknown";
            this.AutopilotIsAllowed = string.Empty;
            this.DP1IsAllowed = string.Empty;
            this.DP2IsAllowed = string.Empty;
            this.DP3IsAllowed = string.Empty;
            this.IgnoreLock = string.Empty;
            this.BackupGearboxInputs = new Collection<String>();
            this.BackupControlSets = new Collection<BackupControlSet>();
            this.FireFightingControlSets = new Collection<FireFightingControlSet>();
            this.OperatingPositions = new Collection<OperatingPosition>();
            this.SupportInterfaces = new Collection<SupportInterface>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "Name" )]
        public String Name { get; set; }

        [XmlElement( "AutopilotIsAllowed" )]
        public String AutopilotIsAllowed { get; set; }

        [XmlElement( "DP1IsAllowed" )]
        public String DP1IsAllowed { get; set; }

        [XmlElement( "DP2IsAllowed" )]
        public String DP2IsAllowed { get; set; }

        [XmlElement( "DP3IsAllowed" )]
        public String DP3IsAllowed { get; set; }

        [XmlElement( "IgnoreLock" )]
        public String IgnoreLock { get; set; }

        [XmlArray( "BackupGearboxInputs" )]
        [XmlArrayItem( "BackupGearboxInput" )]
        // PENDING: Deprecated - BackupGearboxInputs is not used and can be deleted
        //                     - BackupControlSets and (PropulsionLine) GearboxInputsAreShared are used instead
        public Collection<String> BackupGearboxInputs { get; set; }

        [XmlArray( "BackupControlSets" )]
        [XmlArrayItem( "BackupControlSet" )]
        public Collection<BackupControlSet> BackupControlSets { get; set; }

        [XmlArray( "FireFightingControlSets" )]
        [XmlArrayItem( "FireFightingControlSet" )]
        public Collection<FireFightingControlSet> FireFightingControlSets { get; set; }

        [XmlArray( "OperatingPositions" )]
        [XmlArrayItem( "OperatingPosition" )]
        public Collection<OperatingPosition> OperatingPositions { get; set; }

        [XmlArray( "SupportInterfaces" )]
        [XmlArrayItem( "SupportInterface" )]
        public Collection<SupportInterface> SupportInterfaces { get; set; }

    }
}
