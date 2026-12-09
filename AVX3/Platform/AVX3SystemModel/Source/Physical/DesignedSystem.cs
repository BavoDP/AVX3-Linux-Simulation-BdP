using System;
using System.Linq;
using System.Xml.Serialization;
using System.Collections.Generic;
using System.Collections.ObjectModel;

using HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DesignedSystem : ModelItem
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

        private bool _traceOn = false;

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

            this.AssignNewReference( this.RingBus );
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

        [XmlIgnore()]
        public int ThreeAxisControlSetCount
        {
            get
            {
                int designed3AxisCount = ( this.RingBus.CrossSegment.MBUs.Count +
                                           this.RingBus.CrossSegment.MJUs.Count +
                                           this.RingBus.CrossSegment.SMJUs.Count +
                                           this.RingBus.CrossSegment.HRIUs.Count );

                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    designed3AxisCount += crossBus.CrossSegment.MBUs.Count;
                    designed3AxisCount += crossBus.CrossSegment.MJUs.Count;
                    designed3AxisCount += crossBus.CrossSegment.SMJUs.Count;
                    designed3AxisCount += crossBus.CrossSegment.HRIUs.Count;
                }

                return designed3AxisCount;
            }
        }

        public bool UsesCombinedControl => ( !this.RingBus.VCUs.Any() );


        /// A collection of all ReferencedItems in the designed system. Includes units and buses.
        /// IMPORTANT: When a new Unit type is added, this must be updated accordingly.
        [XmlIgnore()]
        public Collection<ReferencedItem> AllReferencedItems
        {
            get
            {
                var referencedItems = new Collection<ReferencedItem>();

                // CrossBus References
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    referencedItems.Add( crossBus );

                    // NTUs
                    foreach ( UnitReference ntuReference in crossBus.NTUs )
                    {
                        referencedItems.Add( ntuReference.Item );
                    }

                    // CrossBus Units
                    foreach ( Unit unit in crossBus.CrossSegment.Units )
                    {
                        referencedItems.Add( unit );
                    }
                }

                // ExtensionBus References
                foreach ( ExtensionBus extensionBus in this.ExtensionBuses )
                {
                    referencedItems.Add( extensionBus );
                }

                // RingBus Units
                foreach ( Unit unit in this.RingBus.CrossSegment.Units )
                {
                    referencedItems.Add( unit );
                }

                // VCUs
                foreach ( VCU designedVCU in this.RingBus.VCUs )
                {
                    referencedItems.Add( designedVCU );
                }

                // CCUs
                foreach ( CCU designedCCU in this.CCUs )
                {
                    referencedItems.Add( designedCCU );
                }

                // PropulsionLineBus References
                foreach ( PropulsionLineBus propulsionLineBus in this.PropulsionLineBuses )
                {
                    // PropulsionLineBus
                    if ( propulsionLineBus != null )
                    {
                        referencedItems.Add( propulsionLineBus );

                        // PCU
                        PCU designedPCU = this.FindPCU( propulsionLineBus.PCU.Key );

                        if ( designedPCU != null )
                        {
                            referencedItems.Add( designedPCU );

                            // LCU
                            if ( designedPCU.LCU != null )
                            {
                                referencedItems.Add( designedPCU.LCU );
                            }
                        }

                        // JCUs
                        if ( propulsionLineBus.JCU != null )
                        {
                            referencedItems.Add( propulsionLineBus.JCU );
                        }
                        else
                        {
                            foreach ( var designedJCU in propulsionLineBus.JCUs )
                            {
                                referencedItems.Add( designedJCU );
                            }
                        }

                        // ESIUs
                        foreach ( var designedESIU in propulsionLineBus.ESIUs )
                        {
                            referencedItems.Add( designedESIU );
                        }

                        // DPIUs
                        foreach ( var designedDPIU in propulsionLineBus.DPIUs )
                        {
                            referencedItems.Add( designedDPIU );
                        }
                    }
                }

                // BackupBus References
                foreach ( BackupBus backupBus in this.BackupBuses )
                {
                    referencedItems.Add( backupBus );

                    foreach ( BIU designedBIU in backupBus.BIUs )
                    {
                        referencedItems.Add( designedBIU );
                    }
                }

                return referencedItems;
            }
        }

        [XmlIgnore()]
        public bool HasDuplicateDesignReferences
        {
            get
            {
                HashSet<byte> uniqueDesignReferences = new HashSet<byte>( this.AllReferencedItems.Select( r => r.ReferenceNumber ) );

                List<IGrouping<byte, ReferencedItem>> duplicateGroups = this.AllReferencedItems.GroupBy( item => item.ReferenceNumber )
                                                                                               .OrderByDescending( group => group.Count() )
                                                                                               .Where( group => group.Count() > 1 )
                                                                                               .ToList();

                if ( duplicateGroups.Count > 0 )
                {
                    Record.Error( "Proposal LayoutMap contains duplicate DesignReferences!", "LayoutMap" );
                    foreach ( IGrouping<byte, ReferencedItem> duplicates in duplicateGroups )
                    {
                        string duplicatesReferences = string.Join( ", ", duplicates.Select(item => item.ReferenceKey ) );
                        Record.Detail( $"Duplicate DesignReference: {duplicatesReferences}", "LayoutMap" );
                    }
                }

                return this.AllReferencedItems.Count != uniqueDesignReferences.Count;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Creates a unit of the specified type,
        /// allocates it a new ReferenceKey and add it to our UnitLookup collection
        /// This is the preferred AddUnit() method, because it returns the instance
        /// with the correct type, but an AddUnit() overload is available if
        /// you have a UnitType
        /// </summary>
        /// <typeparam name="T">ACU, VCU, BIU, etc ...</typeparam>
        /// <param name="bus">optional bus to assign the unit</param>
        /// <returns>The unit that has just been created</returns>
        public T AddUnit<T>( Bus bus = null, int position = -1 ) where T : Unit
        {
            return this.AddUnit( typeof( T ), bus, position ) as T;
        }

        public Unit AddUnit( UnitType unitType, Bus bus = null )
        {
            return this.AddUnit( UnitMappings.DesignedUnitTypeFrom(unitType), bus );
        }

        public void AddUnitToRingBus( Unit designedUnit, int position = -1 )
        {
            bool addedOk = false;

            if ( designedUnit is PCU designedPCU )
            {
                this.RingBus.PropulsionSegment.PCUs.Add( designedPCU );
                this.RingBus.Cables.Add( new EightCoreCable( DesignedSystem.PropulsionSegmentCableIdentifier ) );
                addedOk = true;
            }
            else
            {
                if ( this.RingBus.CrossSegment.AddUnit( designedUnit, position ) )
                {
                    this.RingBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );
                    addedOk = true;
                }
            }

            if ( addedOk )
            {
                designedUnit.BusReference = new BusReference( this.RingBus );
            }
        }

        public void AddUnitToCrossBus( Unit designedUnit, int crossBusInstance, int position = -1 )
        {
            CrossBus crossBus = this.CrossBuses.Where( b => ( b.Instance == crossBusInstance ) ).FirstOrDefault();

            if ( ( crossBus != null ) &&
                 ( crossBus.CrossSegment.AddUnit( designedUnit, position ) ) )
            {
                crossBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );

                designedUnit.BusReference = new BusReference( crossBus );
            }
        }

        public bool RemoveUnitFromBus( Unit designedUnit, bool removeFromLookup = true )
        {
            bool removeOk = false;

            if ( designedUnit?.BusReference?.Item is RingBus ringBus )
            {
                bool? unitRemoved = ringBus?.CrossSegment.RemoveUnit( designedUnit );

                if ( unitRemoved == true )
                {
                    designedUnit.BusReference = null;
                    designedUnit.Position = -1;

                    if ( designedUnit is PCU )
                    {
                        ringBus?.RemoveCable( DesignedSystem.PropulsionSegmentCableIdentifier );
                    }
                    else
                    {
                        ringBus?.RemoveCable( DesignedSystem.CrossSegmentCableIdentifier );
                    }

                    removeOk = true;
                }
            }
            else if ( designedUnit?.BusReference?.Item is CrossBus crossBus )
            {
                bool? unitRemoved = crossBus?.CrossSegment.RemoveUnit( designedUnit );

                if ( unitRemoved == true )
                {
                    designedUnit.BusReference = null;
                    designedUnit.Position = -1;

                    crossBus?.RemoveCable();

                    removeOk = true;
                }
            }
            else if ( designedUnit?.BusReference?.Item is ExtensionBus extensionBus )
            {
                bool? unitRemoved = extensionBus?.NTUs.Remove( designedUnit as NTU );

                if ( unitRemoved == true )
                {
                    designedUnit.BusReference = null;
                    designedUnit.Position = -1;

                    extensionBus?.RemoveCable();

                    removeOk = true;
                }
            }
            else if ( designedUnit?.BusReference?.Item is BackupBus backupBus )
            {
                bool? unitRemoved = backupBus?.BIUs.Remove( designedUnit as BIU );

                if ( unitRemoved == true )
                {
                    designedUnit.BusReference = null;
                    designedUnit.Position = -1;

                    backupBus?.RemoveCable();

                    removeOk = true;
                }
            }
            else
            {
                // BusReference is either NULL, a PropulsionLineBus or an unknown
                // Bus derived class. These are not currently supported
                // for unit removal.
            }

            if ( removeOk && removeFromLookup )
            {
                Record.Info( $"Removing Reference Key: {designedUnit.ReferenceKey}", "DesignRef" );

                this.UnitLookup.Remove( designedUnit.ReferenceNumber );
            }

            return removeOk;
        }

        public CrossBus AddCrossBus()
        {
            CrossBus bus = new CrossBus( this.CrossBuses.Count );

            this.AssignNewReference( bus );
            this.CrossBuses.Add( bus );

            return bus;
        }

        public ExtensionBus AddExtensionBus( NetworkIdentifier network )
        {
            ExtensionBus bus = new ExtensionBus( network );

            this.AssignNewReference( bus );
            this.ExtensionBuses.Add( bus );

            return bus;
        }

        public PropulsionLineBus AddPropulsionLineBus( )
        {
            PropulsionLineBus bus = new PropulsionLineBus( );

            this.AssignNewReference( bus );
            this.PropulsionLineBuses.Add( bus );

            return bus;
        }

        public BackupBus AddBackupBus()
        {
            BackupBus bus = new BackupBus();

            this.AssignNewReference( bus );
            this.BackupBuses.Add( bus );

            return bus;
        }

        public void PopulateReferences()
        {
            // Populate CrossBus References
            foreach ( CrossBus crossBus in this.CrossBuses )
            {
                foreach ( UnitReference ntuReference in crossBus.NTUs )
                {
                    NTU designedNTU = this.FindNTU( ntuReference.Key );

                    if ( designedNTU != null )
                    {
                        designedNTU.CrossBus.Item = crossBus;
                        ntuReference.Item = designedNTU;

                        this.AddToUnitLookup( designedNTU );
                    }
                }

                foreach ( UnitReference ccuReference in crossBus.CCUs )
                {
                    CCU designedCCU = this.FindCCU( ccuReference.Key );

                    if ( designedCCU != null )
                    {
                        if ( designedCCU.CrossBus0.Key == crossBus.ReferenceKey )
                        {
                            designedCCU.CrossBus0.Item = crossBus;
                        }
                        else if ( designedCCU.CrossBus1.Key == crossBus.ReferenceKey )
                        {
                            designedCCU.CrossBus1.Item = crossBus;
                        }

                        ccuReference.Item = designedCCU;

                        this.AddToUnitLookup( designedCCU );
                    }
                }

                this.PopulateCrossSegmentReferences( crossBus.CrossSegment, crossBus );
            }

            // Populate ExtensionBus References
            foreach ( ExtensionBus extensionBus in this.ExtensionBuses )
            {
                VCU designedVCU = this.FindVCU( extensionBus.VCU.Key );

                if ( designedVCU != null )
                {
                    designedVCU.ExtensionBus.Item = extensionBus;
                    extensionBus.VCU.Item = designedVCU;
                }

                foreach ( NTU designedNTU in extensionBus.NTUs )
                {
                    designedNTU.BusReference.Item = extensionBus;
                }
            }

            // Populate RingBus References
            this.PopulateCrossSegmentReferences( this.RingBus.CrossSegment, this.RingBus );

            foreach ( VCU designedVCU in this.RingBus.VCUs )
            {
                this.AddToUnitLookup( designedVCU );
            }

            // Add CCUs to unit lookup table
            foreach ( CCU designedCCU in this.CCUs )
            {
                this.AddToUnitLookup( designedCCU );
            }

            // Populate PropulsionLineBus References
            foreach ( PropulsionLineBus propulsionLineBus in this.PropulsionLineBuses )
            {
                PCU designedPCU = this.FindPCU( propulsionLineBus.PCU.Key );

                if ( designedPCU != null )
                {
                    designedPCU.PropulsionLineBus.Item = propulsionLineBus;
                    propulsionLineBus.PCU.Item = designedPCU;

                    this.AddToUnitLookup( designedPCU );

                    if ( designedPCU.LCU != null )
                    {
                        this.AddToUnitLookup( designedPCU.LCU );
                    }
                }

                if ( propulsionLineBus.JCU != null )
                {
                    propulsionLineBus.JCU.BusReference.Item = propulsionLineBus;
                    this.AddToUnitLookup( propulsionLineBus.JCU );
                }
                else
                {
                    foreach ( var designedJCU in propulsionLineBus.JCUs )
                    {
                        designedJCU.BusReference.Item = propulsionLineBus;
                        this.AddToUnitLookup( designedJCU );
                    }
                }

                foreach ( var designedPCXU in propulsionLineBus.PCXUs )
                {
                    designedPCXU.BusReference.Item = propulsionLineBus;
                    this.AddToUnitLookup( designedPCXU );
                }

                foreach ( var designedESIU in propulsionLineBus.ESIUs )
                {
                    designedESIU.BusReference.Item = propulsionLineBus;
                    this.AddToUnitLookup( designedESIU );
                }

                foreach ( var designedDPIU in propulsionLineBus.DPIUs )
                {
                    designedDPIU.BusReference.Item = propulsionLineBus;
                    this.AddToUnitLookup( designedDPIU );
                }
            }

            // Populate BackupBus References
            foreach ( BackupBus backupBus in this.BackupBuses )
            {
                PCU pcu = this.FindPCU( backupBus.PCU.Key );

                if ( pcu != null )
                {
                    pcu.BackupBus.Item = backupBus;
                    backupBus.PCU.Item = pcu;
                }

                foreach ( BIU designedBIU in backupBus.BIUs )
                {
                    designedBIU.BusReference.Item = backupBus;

                    this.AddToUnitLookup( designedBIU );
                }
            }
        }

        public void UpdateEightWayCableIdentifiers()
        {
            foreach ( CrossBus crossBus in this.CrossBuses )
            {
                foreach ( Cable cable in crossBus.Cables )
                {
                    cable.Identifier = DesignedSystem.CrossSegmentCableIdentifier;
                }
            }

            // For RingBus assign cables as X then go through and set the propulsion segment cables to CTCM
            // based on the number of propulsion-lines
            foreach ( Cable cable in this.RingBus.Cables )
            {
                cable.Identifier = DesignedSystem.CrossSegmentCableIdentifier;
            }

            int propulsionSegmentCableCount = this.PropulsionLineBuses.Count + 1;

            if ( this.RingBus.Cables.Count >= propulsionSegmentCableCount )
            {
                for ( int i = 0; i < propulsionSegmentCableCount; i++ )
                {
                    this.RingBus.Cables.ElementAt( i ).Identifier = DesignedSystem.PropulsionSegmentCableIdentifier;
                }
            }

            foreach ( PropulsionLineBus propulsionLineBus in this.PropulsionLineBuses )
            {
                foreach ( Cable cable in propulsionLineBus.Cables )
                {
                    cable.Identifier = DesignedSystem.PropulsionLineBusCableIdentifier;
                }
            }
        }

        public BIU FindBIU( string referenceKey )
        {
            BIU foundBIU = null;

            foreach ( BackupBus backupBus in this.BackupBuses )
            {
                foundBIU = this.FindUnit<BIU>( referenceKey, backupBus.BIUs );

                if ( foundBIU != null )
                {
                    break;
                }
            }

            return foundBIU;
        }

        public BTCU FindBTCU( string referenceKey )
        {
            BTCU foundBTCU = this.FindUnit<BTCU>( referenceKey, this.RingBus.CrossSegment.BTCUs );

            if ( foundBTCU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundBTCU = this.FindUnit<BTCU>( referenceKey, crossBus.CrossSegment.BTCUs );

                    if ( foundBTCU != null )
                    {
                        break;
                    }
                }
            }

            return foundBTCU;
        }

        public CCU FindCCU( string referenceKey )
        {
            return this.FindUnit<CCU>( referenceKey, this.CCUs );
        }

        public DLU FindDLU( string referenceKey )
        {
            DLU foundDLU = this.FindUnit<DLU>( referenceKey, this.RingBus.CrossSegment.DLUs );

            if ( foundDLU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundDLU = this.FindUnit<DLU>( referenceKey, crossBus.CrossSegment.DLUs );

                    if ( foundDLU != null )
                    {
                        break;
                    }
                }
            }

            return foundDLU;
        }

        public DMIU FindDMIU( string referenceKey )
        {
            DMIU foundDMIU = this.FindUnit<DMIU>( referenceKey, this.RingBus.CrossSegment.DMIUs );

            if ( foundDMIU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundDMIU = this.FindUnit<DMIU>( referenceKey, crossBus.CrossSegment.DMIUs );

                    if ( foundDMIU != null )
                    {
                        break;
                    }
                }
            }

            return foundDMIU;
        }

        public DPIU FindDPIU( string referenceKey )
        {
            DPIU foundDPIU = null;

            foreach ( var propulsionLineBus in this.PropulsionLineBuses )
            {
                foreach ( var dpiu in propulsionLineBus.DPIUs )
                {
                    foreach ( var designedDPIU in propulsionLineBus.DPIUs )
                    {
                        if ( designedDPIU.ReferenceKey == referenceKey )
                        {
                            foundDPIU = designedDPIU;
                            break;
                        }
                    }

                    if ( foundDPIU != null )
                    {
                        break;
                    }
                }
            }

            return foundDPIU;
        }


        public HJU FindHJU( string referenceKey )
        {
            HJU foundHJU = this.FindUnit<HJU>( referenceKey, this.RingBus.CrossSegment.HJUs );

            if ( foundHJU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundHJU = this.FindUnit<HJU>( referenceKey, crossBus.CrossSegment.HJUs );

                    if ( foundHJU != null )
                    {
                        break;
                    }
                }
            }

            return foundHJU;
        }

        public HRIU FindHRIU( string referenceKey )
        {
            HRIU foundHRIU = this.FindUnit<HRIU>( referenceKey, this.RingBus.CrossSegment.HRIUs );

            if ( foundHRIU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundHRIU = this.FindUnit<HRIU>( referenceKey, crossBus.CrossSegment.HRIUs );

                    if ( foundHRIU != null )
                    {
                        break;
                    }
                }
            }

            return foundHRIU;
        }

        public SJU FindSJU( string referenceKey )
        {
            SJU foundSJU = this.FindUnit<SJU>( referenceKey, this.RingBus.CrossSegment.SJUs );

            if ( foundSJU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundSJU = this.FindUnit<SJU>( referenceKey, crossBus.CrossSegment.SJUs );

                    if ( foundSJU != null )
                    {
                        break;
                    }
                }
            }

            return foundSJU;
        }

        public HTU FindHTU( string referenceKey )
        {
            HTU foundHTU = this.FindUnit<HTU>( referenceKey, this.RingBus.CrossSegment.HTUs );

            if ( foundHTU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundHTU = this.FindUnit<HTU>( referenceKey, crossBus.CrossSegment.HTUs );

                    if ( foundHTU != null )
                    {
                        break;
                    }
                }
            }

            return foundHTU;
        }

        public HWU FindHWU( string referenceKey )
        {
            HWU foundHWU = this.FindUnit<HWU>( referenceKey, this.RingBus.CrossSegment.HWUs );

            if ( foundHWU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundHWU = this.FindUnit<HWU>( referenceKey, crossBus.CrossSegment.HWUs );

                    if ( foundHWU != null )
                    {
                        break;
                    }
                }
            }

            return foundHWU;
        }

        public JCU FindJCU( string referenceKey )
        {
            JCU foundJCU = null;

            foreach ( PropulsionLineBus propulsionLineBus in this.PropulsionLineBuses )
            {
                if ( propulsionLineBus.JCU != null )
                {
                    foundJCU = propulsionLineBus.JCU.ReferenceKey == referenceKey ? propulsionLineBus.JCU : null;
                }
                else
                {
                    foreach ( var designedJCU in propulsionLineBus.JCUs )
                    {
                        if ( designedJCU.ReferenceKey == referenceKey )
                        {
                            foundJCU = designedJCU;
                            break;
                        }
                    }
                }
                if ( foundJCU != null )
                {
                    break;
                }
            }

            return foundJCU;
        }

        public LCU FindLCU( string referenceKey )
        {
            LCU foundLCU = null;

            foreach ( PCU designedPCU in this.RingBus.PropulsionSegment.PCUs )
            {
                if ( ( designedPCU.LCU != null ) &&
                     ( designedPCU.LCU.ReferenceKey == referenceKey ) )
                {
                    foundLCU = designedPCU.LCU;
                    break;
                }
            }

            return foundLCU;
        }

        public MBU FindMBU(string referenceKey)
        {
            MBU foundMBU = this.FindUnit<MBU>( referenceKey, this.RingBus.CrossSegment.MBUs );

            if ( foundMBU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundMBU = this.FindUnit<MBU>( referenceKey, crossBus.CrossSegment.MBUs );

                    if ( foundMBU != null )
                    {
                        break;
                    }
                }
            }

            return foundMBU;
        }

        public MJU FindMJU( string referenceKey )
        {
            MJU foundMJU = this.FindUnit<MJU>( referenceKey, this.RingBus.CrossSegment.MJUs );

            if ( foundMJU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundMJU = this.FindUnit<MJU>( referenceKey, crossBus.CrossSegment.MJUs );

                    if ( foundMJU != null )
                    {
                        break;
                    }
                }
            }

            return foundMJU;
        }

        public SMJU FindSMJU( string referenceKey )
        {
            SMJU foundSMJU = this.FindUnit<SMJU>( referenceKey, this.RingBus.CrossSegment.SMJUs );

            if ( foundSMJU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundSMJU = this.FindUnit<SMJU>( referenceKey, crossBus.CrossSegment.SMJUs );

                    if ( foundSMJU != null )
                    {
                        break;
                    }
                }
            }

            return foundSMJU;
        }

        public NTU FindNTU( string referenceKey )
        {
            NTU foundNTU = null;

            foreach ( ExtensionBus extensionBus in this.ExtensionBuses )
            {
                foundNTU = this.FindUnit<NTU>( referenceKey, extensionBus.NTUs );

                if ( foundNTU != null )
                {
                    break;
                }
            }

            return foundNTU;
        }

        public PCU FindPCU( string referenceKey )
        {
            return this.FindUnit<PCU>( referenceKey, this.RingBus.PropulsionSegment.PCUs );
        }

        public PCXU FindPCXU( string referenceKey )
        {
            PCXU foundPCXU = null;

            foreach ( PropulsionLineBus propulsionLineBus in this.PropulsionLineBuses )
            {
                foundPCXU = this.FindUnit<PCXU>( referenceKey, propulsionLineBus.PCXUs );

                if ( foundPCXU != null )
                {
                    break;
                }
            }

            return foundPCXU;
        }

        public SDU FindSDU( string referenceKey )
        {
            SDU foundSDU = this.FindUnit<SDU>( referenceKey, this.RingBus.CrossSegment.SDUs );

            if ( foundSDU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundSDU = this.FindUnit<SDU>( referenceKey, crossBus.CrossSegment.SDUs );

                    if ( foundSDU != null )
                    {
                        break;
                    }
                }
            }

            return foundSDU;
        }

        public VCU FindVCU( string referenceKey )
        {
            return this.FindUnit<VCU>( referenceKey, this.RingBus.VCUs );
        }

        public VDRIU FindVDRIU( string referenceKey )
        {
            VDRIU foundVDRIU = this.FindUnit<VDRIU>( referenceKey, this.RingBus.CrossSegment.VDRIUs );

            if ( foundVDRIU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundVDRIU = this.FindUnit<VDRIU>( referenceKey, crossBus.CrossSegment.VDRIUs );

                    if ( foundVDRIU != null )
                    {
                        break;
                    }
                }
            }

            return foundVDRIU;
        }

        public FFCU FindFFCU( string referenceKey )
        {
            FFCU foundFFCU = this.FindUnit( referenceKey, this.RingBus.CrossSegment.FFCUs );

            if ( foundFFCU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundFFCU = this.FindUnit( referenceKey, crossBus.CrossSegment.FFCUs );

                    if ( foundFFCU != null )
                    {
                        break;
                    }
                }
            }

            return foundFFCU;
        }

        public ESIU FindESIU( string referenceKey )
        {
            ESIU foundESIU = this.FindUnit( referenceKey, this.RingBus.CrossSegment.ESIUs );

            if ( foundESIU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundESIU = this.FindUnit( referenceKey, crossBus.CrossSegment.ESIUs );

                    if ( foundESIU != null )
                    {
                        break;
                    }
                }
            }
            if ( foundESIU == null )
            {
                foreach ( PropulsionLineBus plineBus in this.PropulsionLineBuses )
                {
                    foundESIU = this.FindUnit( referenceKey, plineBus.ESIUs );

                    if ( foundESIU != null )
                    {
                        break;
                    }
                }
            }

            return foundESIU;
        }

        public XCIU FindXCIU( string referenceKey )
        {
            XCIU foundXCIU = this.FindUnit<XCIU>( referenceKey, this.RingBus.CrossSegment.XCIUs );

            if ( foundXCIU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundXCIU = this.FindUnit<XCIU>( referenceKey, crossBus.CrossSegment.XCIUs );

                    if ( foundXCIU != null )
                    {
                        break;
                    }
                }
            }

            return foundXCIU;
        }

        public XIU FindXIU( string referenceKey )
        {
            XIU foundXIU = this.FindUnit<XIU>( referenceKey, this.RingBus.CrossSegment.XIUs );

            if ( foundXIU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundXIU = this.FindUnit<XIU>( referenceKey, crossBus.CrossSegment.XIUs );

                    if ( foundXIU != null )
                    {
                        break;
                    }
                }
            }

            return foundXIU;
        }

        public ACU FindACU( string referenceKey )
        {
            ACU foundACU = this.FindUnit<ACU>( referenceKey, this.RingBus.CrossSegment.ACUs );

            if ( foundACU == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundACU = this.FindUnit<ACU>( referenceKey, crossBus.CrossSegment.ACUs );

                    if ( foundACU != null )
                    {
                        break;
                    }
                }
            }

            return foundACU;
        }

        public T FindCrossSegmentUnit<T>( string referenceKey, Collection<T> ringBusUnitCollection, Collection<T> crossBusUnitCollection )
            where T : Unit
        {
            T foundUnit = this.FindUnit<T>( referenceKey, ringBusUnitCollection );

            if ( foundUnit == null )
            {
                foreach ( CrossBus crossBus in this.CrossBuses )
                {
                    foundUnit = this.FindUnit<T>( referenceKey, crossBusUnitCollection );

                    if ( foundUnit != null )
                    {
                        break;
                    }
                }
            }

            return foundUnit;
        }

        public T FindUnit<T>( string referenceKey, Collection<T> collection )
            where T : Unit
        {
            T foundUnit = default(T);

            foreach ( T unit in collection )
            {
                if ( unit.ReferenceKey == referenceKey )
                {
                    foundUnit = unit;
                    break;
                }
            }

            return foundUnit;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private Unit AddUnit( Type type, Bus bus = null, int position = -1 )
        {
            // Create our class instance
            Unit unit = Activator.CreateInstance( type ) as Unit;

            int referenceNumber = this.AssignNewReference( unit );

            // Assign to bus, as required
            if ( bus != null )
            {
                unit.BusReference = new BusReference( bus );
                if ( bus is RingBus ringBus )
                {
                    this.AddUnitToRingBus( unit, position );
                }
                else if ( bus is CrossBus crossBus )
                {
                    // The unit is added to a CrossBus, so add to the CrossSegment too
                    if ( crossBus.CrossSegment.AddUnit( unit, position ) )
                    {
                        crossBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );
                    }
                }
            }

            // and finally, add the unit to our collection
            this.UnitLookup.Add( (uint)referenceNumber, unit );

            return unit;
        }

        /// <summary>
        /// Returns the first reference number (from 1 to 239 (inclusive))
        /// that is not currently in use by a Unit or a Bus
        /// </summary>
        private int GetNextReferenceNumber()
        {
            // Reference numbers between 1 and 239 can be assigned.
            // Reference numbers between 240 and 255 are reserved for template reference numbers.
            return Enumerable.Range( 1, 239 )
                             .Except( this.UnitLookup.Keys.Select( k => (int)k ) )
                             .Except( this.CrossBuses.Select( b => (int)b.ReferenceNumber ) )
                             .Except( this.ExtensionBuses.Select( b => (int)b.ReferenceNumber ) )
                             .Where( b => b != this.RingBus.ReferenceNumber )
                             .Except( this.PropulsionLineBuses.Select( b => (int)b.ReferenceNumber ) )
                             .Except( this.BackupBuses.Select( b => (int)b.ReferenceNumber ) )
                             .First();
        }

        private int AssignNewReference( ReferencedItem item )
        {
            // Add a new reference key (VCU_01, PCU_03, EXTENSIONBUS_02, PROPULSIONLINEBUS_05, ... etc)
            int referenceNumber = this.GetNextReferenceNumber();
            item.ReferenceKey = Reference.FormatKey( item.GetType(), referenceNumber );

            if ( _traceOn )
            {
                Record.Detail( $"New Reference Key: {item.ReferenceKey}", "DesignRef" );
            }

            return referenceNumber;
        }

        private void PopulateCrossSegmentReferences( CrossSegment crossSegment, Bus bus )
        {
            foreach( Unit designedUnit in crossSegment.Units )
            {
                this.AssignBusReference( designedUnit, bus );
                this.AddToUnitLookup( designedUnit );
            }
        }

        private void AssignBusReference( Unit designedUnit, Bus bus )
        {
            if ( designedUnit.BusReference == null )
            {
                designedUnit.BusReference = new BusReference( bus );
            }
            else
            {
                designedUnit.BusReference.Item = bus;
            }
        }

        private void AddToUnitLookup( Unit designedUnit )
        {
            Byte referenceNumber = designedUnit.ReferenceNumber;

            if ( !this.UnitLookup.ContainsKey( referenceNumber ) )
            {
                this.UnitLookup.Add( referenceNumber, designedUnit );
            }
        }
    }
}
