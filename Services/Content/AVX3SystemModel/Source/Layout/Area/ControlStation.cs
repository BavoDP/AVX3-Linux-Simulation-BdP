using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;
using static HamJet.Models.SystemModels.AVX3.Diagnostics.SDUDisplayDiagnostics.Sources.ExternalInterfaces;
using static HamJet.Models.SystemModels.AVX3.Diagnostics.VCUControlDiagnostics.Sources.Area;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ControlStation : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ControlStation()
        {
            this.Index = UInt32.MaxValue;
            this.Name = new EnumDataValue<ControlStationName>( ControlStationName.Unknown );
            this.AutopilotIsAllowed = new BooleanDataValue( false );
            this.DP1IsAllowed = new BooleanDataValue( false );
            this.DP2IsAllowed = new BooleanDataValue( false );
            this.DP3IsAllowed = new BooleanDataValue( false );
            this.IgnoreLock = new BooleanDataValue( false );
            this.BackupGearboxInputs = new Collection<PropulsionLineInput>();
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
        public EnumDataValue<ControlStationName> Name { get; set; }

        [XmlElement( "AutopilotIsAllowed" )]
        public BooleanDataValue AutopilotIsAllowed { get; set; }

        [XmlElement( "DP1IsAllowed" )]
        public BooleanDataValue DP1IsAllowed { get; set; }

        [XmlElement( "DP2IsAllowed" )]
        public BooleanDataValue DP2IsAllowed { get; set; }

        [XmlElement( "DP3IsAllowed" )]
        public BooleanDataValue DP3IsAllowed { get; set; }

        [XmlElement( "IgnoreLock" )]
        public BooleanDataValue IgnoreLock { get; set; }

        [XmlArray( "BackupGearboxInputs" )]
        [XmlArrayItem( "BackupGearboxInput" )]
        // PENDING: Deprecated - BackupGearboxInputs is not used and can be deleted
        //                     - BackupControlSets and (PropulsionLine) GearboxInputsAreShared are used instead
        public Collection<PropulsionLineInput> BackupGearboxInputs { get; set; }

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

        [XmlIgnore]
        public bool IsEmpty => !this.BackupGearboxInputs.Any() &&
                               !this.BackupControlSets.Any() &&
                               !this.FireFightingControlSets.Any() &&
                               !this.OperatingPositions.Any() &&
                               !this.SupportInterfaces.Any();

        [XmlIgnore]
        public bool HasExternalOperatingPosition => this.OperatingPositions.Any( op => op.HasExternalControlSet );

        [XmlIgnore]
        public bool HasStandardControlSet => this.OperatingPositions.Any( op => op.StandardControlSets.Count() > 0 );

        [XmlIgnore]
        public bool HasPhysicalOperatingPosition => this.OperatingPositions.Any( op => op.HasPhysicalControlSet );

        [XmlIgnore]
        public virtual IEnumerable<UnitReference> ProviderReferences
        {
            get => Enumerable.Empty<UnitReference>().CollateReferences( this.BackupGearboxInputs )
                                                    .CollateReferences( this.BackupControlSets )
                                                    .CollateReferences( this.FireFightingControlSets )
                                                    .CollateReferences( this.OperatingPositions.SelectMany( op => op.ProviderReferences ) )
                                                    .CollateReferences( this.SupportInterfaces );
        }


        [XmlIgnore]
        public Area ParentArea { get; set; }
    }
}
