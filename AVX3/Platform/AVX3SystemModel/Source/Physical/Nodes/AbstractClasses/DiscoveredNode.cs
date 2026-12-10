using System;
using System.Xml.Serialization;
using System.ComponentModel;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;

using HamJet.Models.SystemModels.AVX3.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class DiscoveredNode : ObservableModelItem, INode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DiscoveredNode()
        {
            // Status
            this.OperatingCondition = new EnumDataValue<OperatingCondition>( HamJet.Types.AVX3Types.OperatingCondition.NonFunctional );
            this.IsOverrideable = new BooleanDataValue( false );
            this.IsOverridden = new BooleanDataValue( false );
            this.IsStopped = new BooleanDataValue( false );
            this.LeadershipState = new EnumDataValue<LeadershipState>( HamJet.Types.AVX3Types.LeadershipState.Uninitialised );
            this.MuxState = new EnumDataValue<HJTypes.Discrete>( HJTypes.Discrete.NotFitted );

            this.IsStopped.PropertyChanged += this.OnIsStoppedChanged;
            this.IsOverridden.PropertyChanged += this.OnIsOverriddenChanged;
            this.LeadershipState.PropertyChanged += this.OnIsLeadershipStateChanged;

            // Credentials
            this.SystemKey = new NumericDataValue<Key32, Key32.Values>( Key32.Values.None );
            this.DesignReferenceNumber = new NumericDataValue<DesignReference, DesignReference.Values>( DesignReference.Values.Invalid );

            // Properties
            this.UnitGUID = new NumericDataValue<GUID28, GUID28.Values>();
            this.UnitPartNumber = new Label( this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNLabel, HamJet.Types.HJTypes.LabelType.IdentityUnitPartNumber );
            this.UnitSerialNumber = new Label(this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNLabel, HamJet.Types.HJTypes.LabelType.IdentityUnitSerialNumber);
            this.UnitRevision = new Label(this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNLabel, HamJet.Types.HJTypes.LabelType.IdentityUnitRevision);
            this.SubAssemblyPartNumber = new Label(this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNLabel, HamJet.Types.HJTypes.LabelType.IdentitySubAssemblyPartNumber);
            this.SubAssemblySerialNumber = new Label(this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNLabel, HamJet.Types.HJTypes.LabelType.IdentitySubAssemblySerialNumber);
            this.SubAssemblyRevision = new Label(this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNLabel, HamJet.Types.HJTypes.LabelType.IdentitySubAssemblyRevision);
            this.BootloaderVersion = new BootloaderVersion( this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNBootloaderVersion );
            this.SoftwareVersion = new SoftwareVersion( this, (uint)HamJet.Protocols.AVX3Protocol.PGNumber.PGNSoftwareVersion );
            this.PackageVersion = new PackageVersion( this, (uint)HamJet.Protocols.HJProtocol.PGNumber.PGNPackageVersion );
            this.AddressClaimNameData = new AddressClaimNameData( this, (uint)HamJet.Protocols.ISO11783Protocol.PGNumber.PGNAddressClaimed );

            this.Properties = new Collection<PGNBasedDataItem>
            {
                this.PackageVersion,
                this.BootloaderVersion,
                this.SoftwareVersion,
                this.UnitPartNumber,
                this.UnitSerialNumber,
                this.UnitRevision,
                this.SubAssemblyPartNumber,
                this.SubAssemblySerialNumber,
                this.SubAssemblyRevision
            };

            this.Measurements = new Collection<PGNBasedDataItem>();

            this.Adjustments = new Collection<PGNBasedDataItem>();

            this.NodeRecord = new NodeRecord( this, (uint) PGNumber.PGNNodeRecord );

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public string Label => $"{this.Unit.UnitType} {this.UnitGUID.ValueText}.{this.NodeNumber}";

        [XmlElement( "NodeRecord" )]
        public NodeRecord NodeRecord { get; set; }

        [XmlIgnore()]
        public DiscoveredUnit Unit { get; set; }

        [XmlIgnore()]
        public HJTypes.NodeNumber NodeNumber { get; set; }

        [XmlIgnore()]
        public abstract NetworkInterface VisibleNetworkInterface { get; }

        [XmlIgnore()]
        INetworkInterface INode.VisibleNetworkInterface => this.VisibleNetworkInterface;

        // Status
        //
        [XmlElement( "OperatingCondition" )]
        public EnumDataValue<OperatingCondition> OperatingCondition { get; set; }

        [XmlElement( "IsOverrideable" )]
        public BooleanDataValue IsOverrideable { get; set; }

        [XmlElement( "IsOverridden" )]
        public BooleanDataValue IsOverridden { get; set; }

        [XmlElement( "IsStopped" )]
        public BooleanDataValue IsStopped { get; set; }

        [XmlElement( "LeadershipState" )]
        public EnumDataValue<LeadershipState> LeadershipState { get; set; }

        [XmlIgnore()]
        public byte TrustingMemberCount { get; set; }

        [XmlElement( "MuxState" )]
        public EnumDataValue<HJTypes.Discrete> MuxState { get; set; }

        [XmlIgnore()]
        public abstract bool IsVisible { get; }

        // Credentials
        //
        [XmlElement( "SystemKey" )]
        public NumericDataValue<Key32, Key32.Values> SystemKey { get; set; }

        [XmlElement( "DesignReferenceNumber" )]
        public NumericDataValue<DesignReference, DesignReference.Values> DesignReferenceNumber { get; set; }

        // Properties
        //
        [XmlElement( "UnitGUID" )]
        public NumericDataValue<GUID28, GUID28.Values> UnitGUID { get; set; }

        [XmlElement( "UnitPartNumber" )]
        public Label UnitPartNumber { get; set; }

        [XmlElement( "UnitSerialNumber" )]
        public Label UnitSerialNumber { get; set; }

        [XmlElement("UnitRevision")]
        public Label UnitRevision { get; set; }

        [XmlElement( "SubAssemblyPartNumber" )]
        public Label SubAssemblyPartNumber { get; set; }

        [XmlElement("SubAssemblySerialNumber")]
        public Label SubAssemblySerialNumber { get; set; }

        [XmlElement("SubAssemblyRevision")]
        public Label SubAssemblyRevision { get; set; }

        [XmlElement( "BootloaderVersion" )]
        public BootloaderVersion BootloaderVersion { get; set; }

        [XmlElement( "SoftwareVersion" )]
        public SoftwareVersion SoftwareVersion { get; set; }

        [XmlElement( "PackageVersion" )]
        public PackageVersion PackageVersion { get; set; }

        //[XmlElement( "AddressClaimNameData" )]
        [XmlIgnore()]
        public AddressClaimNameData AddressClaimNameData { get; set; }

        [XmlIgnore()]
        public Collection<PGNBasedDataItem> Properties { get; private set; }

        [XmlIgnore()]
        public Collection<PGNBasedDataItem> Adjustments { get; private set; }

        //PENDING: CAP - Remove this
        [XmlIgnore()]
        public Collection<PGNBasedDataItem> Measurements { get; private set; }

        // Diagnostics
        [XmlIgnore()]
        public virtual NodeDiagnostics Diagnostics { get; set; }

        // Faults
        //
        [XmlIgnore()]
        public Faults Faults { get; set; }

        public string FaultSummaryValue
        {
            get
            {
                string faultSummaryValue = "Unknown";

                // PENDING: NCF: Need to check if the fault summary has been
                //               retrieved or not to keep the Unknown state

                if ( this.Faults.AreSet )
                {
                    faultSummaryValue = $"{this.Faults.Count} Fault{( ( this.Faults.Count > 1 ) ? "s" : "" )}";
                }
                else
                {
                    faultSummaryValue = "OK";
                }

                return faultSummaryValue;
            }
        }

        public string FaultSummaryStatus => this.DetermineFaultSummaryStatus();

        // Sources
        //

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public virtual void LinkToDataItems()
        {
            if ( this.Diagnostics != null )
            {
                // Assign a reference to this node to diagnostics so that they can
                // used it to communicate over CAN to retrieve and deliver their values
                this.Diagnostics.ParentNode = this;
            }
        }

        public virtual void OnPGNRetrieved( uint PGN )
        {
        }

        public abstract NetworkInterface GetNetworkInterface(NetworkIdentifier network);

        public static DiscoveredNode FindMuxOwningNode( DiscoveredNode nodeA, DiscoveredNode nodeB )
        {
            DiscoveredNode muxOwner = null;

            if ( ( nodeA?.VisibleNetworkInterface != null ) &&
                 ( nodeA?.MuxState.Value == Discrete.On ) )
            {
                muxOwner = nodeA;
            }
            else if ( ( nodeB?.VisibleNetworkInterface != null ) &&
                      ( nodeB?.MuxState.Value == Discrete.On ) )
            {
                muxOwner = nodeB;
            }
            else
            {
                // No visible node owns the MUX.
            }

            return muxOwner;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected virtual string DetermineFaultSummaryStatus()
        {
            return "N/A";
        }

        protected virtual void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is Heartbeat heartbeat )
            {
                bool changed = ( this.IsOverridden.Value != heartbeat.IsOverridden ) ||
                               ( this.IsStopped.Value != heartbeat.IsStopped ) ||
                               ( this.LeadershipState.Value != heartbeat.LeadershipState );

                this.UnitGUID.AssignRetrievedValue( heartbeat.UnitGUID );
                this.OperatingCondition.AssignRetrievedValue( heartbeat.OperatingCondition );
                this.IsOverrideable.AssignRetrievedValue( heartbeat.IsOverrideable );
                this.IsOverridden.AssignRetrievedValue( heartbeat.IsOverridden );
                this.IsStopped.AssignRetrievedValue( heartbeat.IsStopped );
                this.LeadershipState.AssignRetrievedValue( heartbeat.LeadershipState );
                this.MuxState.AssignRetrievedValue( heartbeat.MuxState );
                if ( heartbeat.DesignReference.IsValid() )
                {
                    this.DesignReferenceNumber.AssignRetrievedValue( heartbeat.DesignReference );
                }
                if ( changed )
                {
                    base.SignalPropertyChanged( nameof( this.IsOverridden ) );
                    base.SignalPropertyChanged( nameof( this.IsStopped ) );
                    base.SignalPropertyChanged( nameof( this.LeadershipState ) );
                }
            }
            else if ( parameterGroup is SystemCredentials credentials )
            {
                this.SystemKey.AssignRetrievedValue( credentials.SystemKey );
            }
            else if ( parameterGroup is DEPRECATEDSystemCredentials deprecatedCredentials )
            {
                this.SystemKey.AssignRetrievedValue( deprecatedCredentials.SystemKey );
                this.DesignReferenceNumber.AssignRetrievedValue( deprecatedCredentials.DesignReference );
            }
            else if ( parameterGroup is NodeFaults nodeFaults )
            {
                this.Faults?.AssignPGValue( nodeFaults.FaultFlags );

                base.SignalPropertyChanged( nameof( this.FaultSummaryValue ) );
                base.SignalPropertyChanged( nameof( this.FaultSummaryStatus ) );
            }
            else if ( parameterGroup is ExtendedNodeFaults extendedNodeFaults )
            {
                this.Faults?.AssignPGValueExtended( extendedNodeFaults.FaultFlags );

                base.SignalPropertyChanged( nameof( this.FaultSummaryValue ) );
                base.SignalPropertyChanged( nameof( this.FaultSummaryStatus ) );
            }
            else if ( parameterGroup is LeadershipStatus leadershipStatus )
            {
                bool changed = ( this.TrustingMemberCount != leadershipStatus.TrustingMemberCount );
                this.TrustingMemberCount = leadershipStatus.TrustingMemberCount;

                if ( changed )
                {
                    this.SignalPropertyChanged( nameof( this.TrustingMemberCount ) );
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        protected void OnIsVisibleOnNetworkPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            base.SignalPropertyChanged( nameof( this.IsVisible ) );
        }

        protected void OnIsOverriddenChanged(object sender, PropertyChangedEventArgs e)
        {
            if ( e.PropertyName == nameof(BooleanDataValue.Value) )
            {
                base.SignalPropertyChanged( nameof(this.IsOverridden) );
            }
        }

        protected void OnIsStoppedChanged(object sender, PropertyChangedEventArgs e)
        {
            if ( e.PropertyName == nameof( BooleanDataValue.Value) )
            {
                base.SignalPropertyChanged( nameof(this.IsStopped) );
            }
        }

        protected void OnIsLeadershipStateChanged(object sender, PropertyChangedEventArgs e)
        {
            if ( e.PropertyName == nameof(EnumDataValue<LeadershipState>.Value) )
            {
                base.SignalPropertyChanged( nameof(this.LeadershipState) );
            }
        }
    }
}
