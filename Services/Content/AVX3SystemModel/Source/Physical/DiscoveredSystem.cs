using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using System.Linq;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredSystem" )]
    public class DiscoveredSystem : ModelItem
    {
        public const uint InvalidLayoutIdentifier = 0;

        private uint _storedLayoutIdentifier;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DiscoveredSystem()
        {
            _storedLayoutIdentifier = InvalidLayoutIdentifier;

            this.UnitLookupTable = new CollectionOfDiscoveredUnit();

            this.UnitsWithUnknownBus = new CollectionOfDiscoveredUnit();

            this.RingBus = new DiscoveredRingBus();

            this.CCUs = new CollectionOfDiscoveredUnit();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "StoredLayoutIdentifier" )]
        public uint StoredLayoutIdentifier
        {
            get
            {
                if ( _storedLayoutIdentifier == InvalidLayoutIdentifier )
                {
                    if ( this.UsesCombinedControl )
                    {
                        // Find the first CCU with a LayoutIdentifier and use it
                        foreach ( var discoveredUnit in this.CCUs.Items )
                        {
                            if ( discoveredUnit is DiscoveredCCU discoveredCCU )
                            {
                                bool nodeAIsNull = ( discoveredCCU.ControlNodeA == null );
                                bool nodeBIsNull = ( discoveredCCU.ControlNodeB == null );

                                bool layoutIdentifierSet = false;

                                if ( !nodeAIsNull && !nodeBIsNull )
                                {
                                    if ( discoveredCCU.ControlNodeA.LayoutIdentifier == discoveredCCU.ControlNodeB.LayoutIdentifier )
                                    {
                                        _storedLayoutIdentifier = discoveredCCU.ControlNodeA.LayoutIdentifier;
                                        layoutIdentifierSet = true;
                                    }
                                }
                                else if ( !nodeAIsNull && nodeBIsNull )
                                {
                                    _storedLayoutIdentifier = discoveredCCU.ControlNodeA.LayoutIdentifier;
                                    layoutIdentifierSet = true;
                                }
                                else if ( nodeAIsNull && !nodeBIsNull )
                                {
                                    _storedLayoutIdentifier = discoveredCCU.ControlNodeB.LayoutIdentifier;
                                    layoutIdentifierSet = true;
                                }
                                else
                                {
                                    // Do nothing
                                }

                                if ( layoutIdentifierSet )
                                {
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        DiscoveredVCU discoveredVCU0 = null;
                        DiscoveredVCU discoveredVCU1 = null;

                        if ( this.RingBus.VCUs.Count > 0 )
                        {
                            discoveredVCU0 = this.RingBus.VCUs.Items.ElementAt( 0 ) as DiscoveredVCU;
                        }

                        if ( this.RingBus.VCUs.Count > 1 )
                        {
                            discoveredVCU1 = this.RingBus.VCUs.Items.ElementAt( 1 ) as DiscoveredVCU;
                        }

                        bool vcu0ControlNodeIsNull = ( discoveredVCU0?.ControlNode == null );
                        bool vcu1ControlNodeIsNull = ( discoveredVCU1?.ControlNode == null );

                        if ( !vcu0ControlNodeIsNull && !vcu1ControlNodeIsNull )
                        {
                            if ( discoveredVCU0.ControlNode.LayoutIdentifier == discoveredVCU1.ControlNode.LayoutIdentifier )
                            {
                                _storedLayoutIdentifier = discoveredVCU0.ControlNode.LayoutIdentifier;
                            }
                        }
                        else if ( vcu0ControlNodeIsNull && !vcu1ControlNodeIsNull )
                        {
                            _storedLayoutIdentifier = discoveredVCU1.ControlNode.LayoutIdentifier;
                        }
                        else if ( vcu1ControlNodeIsNull && !vcu0ControlNodeIsNull )
                        {
                            _storedLayoutIdentifier = discoveredVCU0.ControlNode.LayoutIdentifier;
                        }
                        else
                        {
                            // Do nothing
                        }
                    }
                }

                return _storedLayoutIdentifier;
            }

            set { _storedLayoutIdentifier = value; }
        }

        // PENDING: This commented out cause it is causing serialisation problems when an Unknown unit is in the
		// collection. Need to handle that case.
        //[XmlElement( "UnitsWithUnknownBus" )]
        [XmlIgnore()]
        public CollectionOfDiscoveredUnit UnitsWithUnknownBus { get; set; }

        [XmlElement( "RingBus" )]
        public DiscoveredRingBus RingBus { get; set; }

        [XmlIgnore()]
        public Collection<DiscoveredCrossBus> CrossBuses
        {
            get
            {
                var discoveredCrossBusCollection = new Collection<DiscoveredCrossBus>();

                if ( this.UsesCombinedControl )
                {
                    foreach ( DiscoveredCCU discoveredCCU in this.CCUs.Items )
                    {
                        if ( ( ( discoveredCCU.PropulsionLineLocation == PropulsionLineLocation.StarboardOuter ) ||
                               ( discoveredCCU.PropulsionLineLocation == PropulsionLineLocation.Centre ) ) && !discoveredCrossBusCollection.Contains( discoveredCCU.CrossBus0 ) )
                        {
                            Record.Detail( $"ADDING CROSSBUS: {discoveredCCU.UnitGUID}: {discoveredCCU.CrossBus0.Identifier}", "Other" );
                            discoveredCrossBusCollection.Add( discoveredCCU.CrossBus0 );
                        }

                        // Only need to add both CrossBuses if we're Starboard Outer - if it's single CCU Crossbus 0 is Crossbus 1
                        if ( ( discoveredCCU.PropulsionLineLocation == PropulsionLineLocation.StarboardOuter ) &&
                             ( !discoveredCrossBusCollection.Contains( discoveredCCU.CrossBus1 ) ) )
                        {
                            Record.Detail( $"ADDING CROSSBUS: {discoveredCCU.UnitGUID}: {discoveredCCU.CrossBus1.Identifier}", "Other" );
                            discoveredCrossBusCollection.Add( discoveredCCU.CrossBus1 );
                        }
                    }
                }
                else
                {
                    foreach ( DiscoveredVCU discoveredVCU in this.RingBus.VCUs.Items )
                    {
                        foreach ( DiscoveredNTU discoveredNTU in discoveredVCU.ExtensionBus.NTUs.Items )
                        {
                            if ( !discoveredCrossBusCollection.Contains( discoveredNTU.CrossBus ) )
                            {
                                Record.Detail( $"ADDING CROSSBUS: {discoveredNTU.CrossBus.Identifier}", "Other" );
                                discoveredCrossBusCollection.Add( discoveredNTU.CrossBus );
                            }
                        }
                    }
                }
                return discoveredCrossBusCollection;
            }
        }

        [XmlElement( "CCUs" )]
        public CollectionOfDiscoveredUnit CCUs { get; set; }

        [XmlIgnore()]
        public CollectionOfDiscoveredUnit UnitLookupTable { get; set; }

        [XmlIgnore()]
        public IEnumerable<DiscoveredNode> DiscoveredNodes => this.UnitLookupTable.Items.SelectMany( unit => unit.DiscoveredNodes );

        [XmlIgnore()]
        public DualNetworkNode ActiveVesselControllerNode
        {
            get
            {
                DualNetworkNode activeVesselControllerNode = null;

                if ( this.UsesCombinedControl )
                {
                    DiscoveredCCU activeCCU = null;
                    byte maximumTrustingMemberCount = 0;

                    foreach ( DiscoveredCCU discoveredCCU in this.CCUs.Items )
                    {
                        if ( ( discoveredCCU.ActiveControlNode != null ) &&
                             ( discoveredCCU.ActiveControlNode.TrustingMemberCount >= maximumTrustingMemberCount ) )
                        {
                            activeCCU = discoveredCCU;
                            maximumTrustingMemberCount = discoveredCCU.ActiveControlNode.TrustingMemberCount;
                        }
                    }

                    if ( activeCCU?.ActiveControlNode != null )
                    {
                        activeVesselControllerNode = activeCCU.ActiveControlNode;
                    }
                }
                else
                {
                    DiscoveredVCU activeVCU = null;
                    byte maximumTrustingMemberCount = 0;

                    foreach ( DiscoveredVCU discoveredVCU in this.RingBus.VCUs.Items )
                    {
                        if ( ( discoveredVCU.ControlNode.LeadershipState.Value == HamJet.Types.AVX3Types.LeadershipState.Active ) &&
                             ( discoveredVCU.ControlNode.TrustingMemberCount >= maximumTrustingMemberCount ) )
                        {
                            activeVCU = discoveredVCU;
                            maximumTrustingMemberCount = discoveredVCU.ControlNode.TrustingMemberCount;
                        }
                    }

                    if ( activeVCU?.ControlNode != null )
                    {
                        activeVesselControllerNode = activeVCU.ControlNode;
                    }
                }

                return activeVesselControllerNode;
            }
        }

        [XmlIgnore()]
        public ActiveDiscoveredVesselControlProviderItems ActiveVesselControlProviderItems
        {
            get
            {
                var activeVesselControlProviderItems = new ActiveDiscoveredVesselControlProviderItems();

                var activeVesselControllerNode = this.ActiveVesselControllerNode;

                if ( activeVesselControllerNode != null )
                {
                    activeVesselControlProviderItems.ControlNodeIsVisible = activeVesselControllerNode.IsVisible;
                    activeVesselControlProviderItems.PackageVersion = activeVesselControllerNode.PackageVersion;
                    activeVesselControlProviderItems.SystemKey = activeVesselControllerNode.SystemKey;
                    activeVesselControlProviderItems.VisibleNetworkInterface = activeVesselControllerNode.VisibleNetworkInterface;

                    if ( activeVesselControllerNode is VCUControlNode vcuControlNode )
                    {
                        activeVesselControlProviderItems.UnitGUID = (uint)vcuControlNode.UnitGUID.BaseValue;
                        activeVesselControlProviderItems.ControlMode = vcuControlNode.ControlMode;
                        activeVesselControlProviderItems.ActiveParameterKey = vcuControlNode.ActiveParameterKey;
                        activeVesselControlProviderItems.RegistrationStatus = vcuControlNode.RegistrationStatus;

                    }
                    else if ( activeVesselControllerNode is CCUControlNode ccuControlNode )
                    {
                        activeVesselControlProviderItems.UnitGUID = (uint)ccuControlNode.UnitGUID.BaseValue;
                        activeVesselControlProviderItems.ControlMode = ccuControlNode.ControlMode;
                        activeVesselControlProviderItems.ActiveParameterKey = ccuControlNode.ActiveParameterKey;
                        activeVesselControlProviderItems.RegistrationStatus = ccuControlNode.RegistrationStatus;
                    }
                }
                return activeVesselControlProviderItems;
            }
        }

        [XmlIgnore()]
        public DiscoveredACU ActiveACU => this.UnitLookupTable.Items.OfType<DiscoveredACU>().FirstOrDefault();

        [XmlIgnore()]
        public Dictionary<PropulsionLineLocation, DiscoveredNode> FirstVisiblePropulsionControllerNodes
        {
            get
            {
                var firstVisiblePropulsionControllerNodes = new Dictionary<PropulsionLineLocation, DiscoveredNode>();

                if ( this.UsesCombinedControl )
                {
                    foreach ( DiscoveredCCU discoveredCCU in this.CCUs.Items )
                    {
                        if ( discoveredCCU.PropulsionLineLocation != PropulsionLineLocation.Unknown )
                        {
                            if ( ( discoveredCCU.ControlNodeA != null ) && discoveredCCU.ControlNodeA.IsVisible )
                            {
                                if ( !firstVisiblePropulsionControllerNodes.TryAdd( discoveredCCU.PropulsionLineLocation, discoveredCCU.ControlNodeA ) )
                                {
                                    Record.Error( $"Unable to add {discoveredCCU.ControlNodeA.GetType().Name} as a visible propulson control node " +
                                                  $"for {discoveredCCU.PropulsionLineLocation} - node already added", $"{nameof(this.FirstVisiblePropulsionControllerNodes)}" );
                                }
                            }
                            else if ( ( discoveredCCU.ControlNodeB != null ) && discoveredCCU.ControlNodeB.IsVisible )
                            {
                                if ( !firstVisiblePropulsionControllerNodes.TryAdd( discoveredCCU.PropulsionLineLocation, discoveredCCU.ControlNodeB ) )
                                {
                                    Record.Error( $"Unable to add {discoveredCCU.ControlNodeB.GetType().Name} as a visible propulson control node " +
                                                  $"for {discoveredCCU.PropulsionLineLocation} - node already added", $"{nameof(this.FirstVisiblePropulsionControllerNodes)}" );
                                }
                            }
                            // else add nothing
                        }
                    }
                }
                else
                {
                    foreach ( DiscoveredPCU discoveredPCU in this.RingBus.PropulsionSegment.PCUs.Items )
                    {
                        if ( discoveredPCU.Location != PropulsionLineLocation.Unknown )
                        {
                            if ( ( discoveredPCU.PropulsionLineNodeA != null ) && discoveredPCU.PropulsionLineNodeA.IsVisible )
                            {
                                if ( !firstVisiblePropulsionControllerNodes.TryAdd( discoveredPCU.Location, discoveredPCU.PropulsionLineNodeA ) )
                                {
                                    Record.Error( $"Unable to add {discoveredPCU.PropulsionLineNodeA.GetType().Name} as a visible propulson control node " +
                                                  $"for {discoveredPCU.Location} - node already added", $"{nameof(this.FirstVisiblePropulsionControllerNodes)}" );
                                }
                            }
                            else if ( ( discoveredPCU.PropulsionLineNodeB != null ) && discoveredPCU.PropulsionLineNodeB.IsVisible )
                            {
                                if ( !firstVisiblePropulsionControllerNodes.TryAdd( discoveredPCU.Location, discoveredPCU.PropulsionLineNodeB ) )
                                {
                                    Record.Error( $"Unable to add {discoveredPCU.PropulsionLineNodeA.GetType().Name} as a visible propulson control node " +
                                                  $"for {discoveredPCU.Location} - node already added", $"{nameof(this.FirstVisiblePropulsionControllerNodes)}" );
                                }
                            }
                            // else add nothing
                        }
                    }
                }

                return firstVisiblePropulsionControllerNodes;
            }
        }

        [XmlIgnore()]
        public BTCUControlNode FirstVisibleBowThrusterNode
        {
            get
            {
                foreach ( DiscoveredNode node in this.DiscoveredNodes )
                {
                    if ( node is BTCUControlNode btcuControlNode )
                    {
                        if ( btcuControlNode.IsVisible )
                        {
                            return btcuControlNode;
                        }
                    }
                }

                return null;
            }
        }

        [XmlIgnore()]
        public PackageVersion SoftwarePackage => this.ActiveVesselControlProviderItems.PackageVersion;

        [XmlIgnore()]
        public ushort SoftwarePackageSet => (this.ActiveVesselControlProviderItems.PackageVersion?.Set ?? 0);

        [XmlIgnore()]
        public byte SoftwarePackagePatchLevel => (this.ActiveVesselControlProviderItems.PackageVersion?.PatchLevel ?? 0);

        [XmlIgnore()]
        public List<GUID28> UnitGUIDList
        {
            get
            {
                // When updating this, ensure that it also matches the equivalent Property in DesignedSystemViewModel.cs, otherwise we will
                // Bind a system with one set of RegistrationData, and then attempt to Register with another set.
                // See http://hamctl/trac/ticket/8501 for an example.
                var unitGUIDList = new List<GUID28>();

                // Find Bound AVX-Express Cross bus units
                foreach ( DiscoveredCCU discoveredCCU in this.CCUs.Items.Where( unit => unit.HasDesignReference ) )
                {
                    unitGUIDList.Add( new GUID28( discoveredCCU.UnitGUID ) );

                    if ( discoveredCCU.CrossBus0 != null )
                    {
                        this.AddCrossSegmentUnits( unitGUIDList, discoveredCCU.CrossBus0.CrossSegment );
                    }
                    if ( discoveredCCU.CrossBus1 != null )
                    {
                        this.AddCrossSegmentUnits( unitGUIDList, discoveredCCU.CrossBus1.CrossSegment );
                    }
                }

                // Find Bound Ring bus units
                foreach ( DiscoveredVCU discoveredVCU in this.RingBus.VCUs.Items.Where( unit => unit.HasDesignReference ) )
                {
                    unitGUIDList.Add( new GUID28( discoveredVCU.UnitGUID ) );

                    // Find Bound Extension bus units
                    foreach ( DiscoveredNTU discoveredNTU in discoveredVCU.ExtensionBus.NTUs.Items.Where( unit => unit.HasDesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( discoveredNTU.UnitGUID ) );
                    }
                }

                this.AddCrossSegmentUnits( unitGUIDList, this.RingBus.CrossSegment );

                // Find Bound Cross bus units
                // Get a single VCU so that we don't double count cross-bus units
                DiscoveredVCU discoveredVCU0 = null;

                if ( this.RingBus.VCUs.Count > 0 )
                {
                    discoveredVCU0 = this.RingBus.VCUs.Items.ElementAt( 0 ) as DiscoveredVCU;
                }

                if ( discoveredVCU0 != null )
                {
                    foreach ( DiscoveredNTU discoveredNTU in discoveredVCU0.ExtensionBus.NTUs.Items )
                    {
                        // Find Bound Units on Cross buses
                        this.AddCrossSegmentUnits( unitGUIDList, discoveredNTU.CrossBus.CrossSegment );
                    }
                }

                // Find Bound Propulsion-line units
                foreach ( DiscoveredPCU discoveredPCU in this.RingBus.PropulsionSegment.PCUs.Items.Where( unit => unit.HasDesignReference ) )
                {
                    unitGUIDList.Add( new GUID28( discoveredPCU.UnitGUID ) );

                    if ( !string.IsNullOrEmpty( discoveredPCU.LCU?.DesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( discoveredPCU.LCU.UnitGUID ) );
                    }

                    foreach ( DiscoveredJCU discoveredJCU in discoveredPCU.PropulsionLineBus.JCUs.Items.Where( unit => unit.HasDesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( discoveredJCU.UnitGUID ) );
                    }

                    foreach ( DiscoveredBIU discoveredBIU in discoveredPCU.BackupBus.BIUs.Items.Where( unit => unit.HasDesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( discoveredBIU.UnitGUID ) );
                    }

                    foreach ( DiscoveredESIU discoveredESIU in discoveredPCU.PropulsionLineBus.ESIUs.Items.Where( unit => unit.HasDesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( discoveredESIU.UnitGUID ) );
                    }

                    foreach ( var pcxu in discoveredPCU.PropulsionLineBus.PCXUs.Items.Where( unit => unit.HasDesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( pcxu.UnitGUID ) );
                    }

                    foreach ( var dpiu in discoveredPCU.PropulsionLineBus.DPIUs.Items.Where( unit => unit.HasDesignReference ) )
                    {
                        unitGUIDList.Add( new GUID28( dpiu.UnitGUID ) );
                    }
                }

                if ( !unitGUIDList.Any() )
                {
                    Record.Info( "DiscoveredSystem Unit GUID List is Empty.", "Other" );
                }

                return unitGUIDList.OrderBy( unitGUID => unitGUID.BaseValue ).Distinct().ToList();
            }
        }

        public bool UsesCombinedControl => ( this.RingBus?.VCUs.Count == 0 );

        public int PropulsionLineCount => this.UsesCombinedControl ? this.CCUs.Count : this.RingBus.PropulsionSegment.PCUs.Count;

        public bool BTCUExists => this.DiscoveredNodes.OfType<BTCUControlNode>().Any();

        public bool ACUExists => this.DiscoveredNodes.OfType<ACUControlNode>().Any();

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        // This is intended for use post-deserialization, when NTUs linked by a cross-bus
        // will have references to different but identical DiscoveredCrossBus objects.
        // This method simply loops over all pairs of NTUs and checks for cross-bus objects with
        // the same Identifier, and if these are found changes the second" NTU to refer to the same bus
        // as the first NTU.
        public void RemoveDuplicateCrossBuses()
        {
            if ( this.RingBus.VCUs.Count != 2 )
            {
                // Only attempt this if there are two VCUs
                return;
            }

            foreach ( var unitA in ( this.RingBus.VCUs.Items[0] as DiscoveredVCU ).ExtensionBus.NTUs.Items )
            {
                var ntuA = unitA as DiscoveredNTU;
                foreach ( var unitB in ( this.RingBus.VCUs.Items[1] as DiscoveredVCU ).ExtensionBus.NTUs.Items )
                {
                    var ntuB = unitB as DiscoveredNTU;
                    if ( ntuB.CrossBus.Identifier == ntuA.CrossBus.Identifier )
                    {
                        ntuB.CrossBus = ntuA.CrossBus;
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void AddCrossSegmentUnits( List<GUID28> unitGUIDList,
                                           DiscoveredCrossSegment crossSegment )
        {
            foreach ( DiscoveredACU discoveredACU in crossSegment.ACUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredACU.UnitGUID ) );
            }
            foreach ( DiscoveredBTCU discoveredBTCU in crossSegment.BTCUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredBTCU.UnitGUID ) );
            }
            foreach ( DiscoveredCIU<DLUConsoleNode> discoveredDLU in crossSegment.DLUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredDLU.UnitGUID ) );
            }
            foreach ( DiscoveredCIU<HJUConsoleNode> discoveredHJU in crossSegment.HJUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredHJU.UnitGUID ) );
            }
            foreach ( DiscoveredHRIU discoveredHRIU in crossSegment.HRIUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredHRIU.UnitGUID ) );
            }
            foreach ( DiscoveredCIU<HTUConsoleNode> discoveredHTU in crossSegment.HTUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredHTU.UnitGUID ) );
            }
            foreach ( DiscoveredCIU<HWUConsoleNode> discoveredHWU in crossSegment.HWUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredHWU.UnitGUID ) );
            }
            foreach ( DiscoveredESIU discoveredESIU in crossSegment.ESIUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredESIU.UnitGUID ) );
            }
            foreach ( var ffcu in crossSegment.FFCUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( ffcu.UnitGUID ) );
            }
            foreach ( DiscoveredSJU discoveredSJU in crossSegment.SJUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredSJU.UnitGUID ) );
            }
            foreach ( DiscoveredMBU discoveredMBU in crossSegment.MBUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredMBU.UnitGUID ) );
            }
            foreach ( DiscoveredMJU discoveredMJU in crossSegment.MJUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredMJU.UnitGUID ) );
            }
            foreach ( DiscoveredSMJU discoveredSMJU in crossSegment.SMJUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredSMJU.UnitGUID ) );
            }
            foreach ( DiscoveredSDU discoveredSDU in crossSegment.SDUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredSDU.UnitGUID ) );
            }
            foreach ( DiscoveredXCIU discoveredXCIU in crossSegment.XCIUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredXCIU.UnitGUID ) );
            }
            foreach ( DiscoveredXIU discoveredXIU in crossSegment.XIUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredXIU.UnitGUID ) );
            }
            foreach ( DiscoveredVDRIU discoveredVDRIU in crossSegment.VDRIUs.Items.Where( unit => unit.HasDesignReference ) )
            {
                unitGUIDList.Add( new GUID28( discoveredVDRIU.UnitGUID ) );
            }
        }

    }
}
