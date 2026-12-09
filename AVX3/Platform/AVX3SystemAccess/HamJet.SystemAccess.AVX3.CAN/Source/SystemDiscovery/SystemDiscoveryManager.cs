using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Linq;
using System.Threading;

using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3;
using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using HamJet.SystemAccess.AVX3.NetworkAccess;
using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.SystemAccess.AVX3.SystemDiscovery
{
    public class SystemDiscoveryManager
    {
        const bool _Trace = false;

        ////////////////////////////////////////////////////////////////////////
        // Private Fields
        ////////////////////////////////////////////////////////////////////////
        // Length of time (in ms) to wait without seeing any new heartbeats to
        // finish heartbeat discovery. Set to 2s because we expect heartbeats to be sent
        // every second, so this should let us see everything currently sending heartbeats,
        // with a small margin for delays.
        private const int _HeartbeatCountPollingTime = 2000;
        // Timeout in ms to end heartbeat discovery, even if new heartbeats are still being seen.
        // The timeout value is fairly arbitrary and may need to be tuned.
        private const int _HeartbeatDiscoveryTimeout = 15000;
        // Time to wait for recorded addresses retrievals to complete before timing out.
        // Set to 10s to allow for a few retries.
        private const int _RecordedAddressesRetrievalTimeout = 10000;

        // Time that the address allocation must be stable for before requesting Recorded Addresses.
        // Stable address allocation is determined by the time since an Address Claimed PG was seen.
        // This is set to the address expiry time in the AVX3 AddressRecorder (5 s) plus 2 s headroom.
        private const int _MinimumStableAddressesTime = 7000;
        // Time limit waiting for stable addresses - double the stable time
        private const int _StableAddressTimeout = 14000;

        private const int _VesselIdentityRetrievalMaxRetries = 3;
        private const int _RecordedAddressesRetrievalMaxRetries = 3;

        private const string _ModelConstructionCategory = "ModelConstruction";
        private const string _SystemDiscoveryCategory = "SystemDiscovery";
        private const string _DiscoveryCategory = "Discovery";

        private const uint _DefaultCCULocationRetrievalRetries = 5;
        private const int _CCULocationRetrievalFailureSleepInMilliseconds = 50;
        private bool _ccuLocationsDiscovered = false;

        private int _newHeartbeatCount;
        private readonly Timer _heartbeatCountPollingTimer;
        private readonly Stopwatch _heartbeatDiscoveryStopwatch;
        private readonly List<RecordedAddresses> _runningRecordedAddressesRetrievals;
        private readonly List<RecordedAddresses> _completedRecordedAddressesRetrievals;
        private HeartbeatMonitor _network0Monitor;
        private HeartbeatMonitor _network1Monitor;

        private readonly object _newlyVisibleNodesLock;
        private readonly List<DiscoveredNode> _newlyVisibleNodes;

        private int _heartbeatDiscoveryTaskId = -1;
        private int _unitContextDiscoveryTaskId = -1;

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<DiscoveredSystemChangedEventArgs> DiscoveryCycleCompleteHandler;
        public event EventHandler VesselIdentityRetrievedHandler;
        public event EventHandler<PropertyChangedEventArgs> NodePropertyChangedHandler;
        public event EventHandler SDUSupportNodeDetectedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemDiscoveryManager()
        {
            _heartbeatCountPollingTimer = new Timer( OnTimerTick, null, Timeout.Infinite, Timeout.Infinite );
            _newHeartbeatCount = 0;

            // Make and register heartbeat monitors, and connect callbacks
            _network0Monitor = new HeartbeatMonitor( NetworkIdentifier.Network0 );
            _network1Monitor = new HeartbeatMonitor( NetworkIdentifier.Network1 );
            NetworkAccessService.RegisterPGProcessor( _network0Monitor, _network0Monitor.CurrentAddress );
            NetworkAccessService.RegisterPGProcessor( _network1Monitor, _network1Monitor.CurrentAddress );
            _network0Monitor.HeartbeatReceivedHandler += this.HandleHeartbeatReceived;
            _network1Monitor.HeartbeatReceivedHandler += this.HandleHeartbeatReceived;

            _runningRecordedAddressesRetrievals = new List<RecordedAddresses>();
            _completedRecordedAddressesRetrievals = new List<RecordedAddresses>();

            _heartbeatDiscoveryStopwatch = new Stopwatch();

            this.DiscoveryCycleInProgress = false;
            this.IsActive = false;
            this.DiscoveryCount = 0;

            this.TimeLastSDUSupportNodeWasSeen = DateTime.MinValue;

            this.DiscoveredSystem = new DiscoveredSystem();
            this.NodeTable = new ConcurrentDictionary<HJTypes.GUID32, DiscoveredNode>();
            this.UnitTable = new ConcurrentDictionary<HJTypes.GUID28, DiscoveredUnit>();
            _newlyVisibleNodes = new List<DiscoveredNode>();
            _newlyVisibleNodesLock = new object();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public ConcurrentDictionary<HJTypes.GUID32, DiscoveredNode> NodeTable { get; private set; }

        public ConcurrentDictionary<HJTypes.GUID28, DiscoveredUnit> UnitTable { get; private set; }

        public DiscoveredSystem DiscoveredSystem { get; private set; }

        public bool IsActive { get; private set; }

        public bool DiscoveryCycleInProgress { get; private set; }

        public uint DiscoveryCount { get; private set; }

        public DateTime TimeLastSDUSupportNodeWasSeen { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void ResetHeartbeatMonitoring()
        {
            // Hold the thread while this reset occurs
            lock ( _newlyVisibleNodesLock )
            {
                // Set Discovery-relate items back to new
                this.Stop();
                this.DiscoveryCycleInProgress = false;
                this.IsActive = false;
                _newlyVisibleNodes.Clear();
                _newHeartbeatCount = 0;
                this.TimeLastSDUSupportNodeWasSeen = DateTime.MinValue;

                // Clear any recorded address retrieval
                _runningRecordedAddressesRetrievals.ForEach( retreival => retreival.RetrievalSucceededHandler -= this.HandleRecordedAddressesRetrieval );
                _runningRecordedAddressesRetrievals.ForEach( retreival => retreival.RetrievalFailedHandler -= this.HandleRecordedAddressesRetrievalFailure );
                _completedRecordedAddressesRetrievals.ForEach( retreival => retreival.RetrievalSucceededHandler -= this.HandleRecordedAddressesRetrieval );
                _completedRecordedAddressesRetrievals.ForEach( retreival => retreival.RetrievalFailedHandler -= this.HandleRecordedAddressesRetrievalFailure );

                _runningRecordedAddressesRetrievals.Clear();
                _completedRecordedAddressesRetrievals.Clear();

                // De - register and stop listening to existing monitors
                if ( _network0Monitor != null )
                {
                    NetworkAccessService.DeregisterPGProcessor( _network0Monitor );
                    _network0Monitor.HeartbeatReceivedHandler -= this.HandleHeartbeatReceived;
                }
                if ( _network1Monitor != null )
                {
                    NetworkAccessService.DeregisterPGProcessor( _network1Monitor );
                    _network1Monitor.HeartbeatReceivedHandler -= this.HandleHeartbeatReceived;
                }

                // Make and register new heartbeat monitors
                _network0Monitor = new HeartbeatMonitor( NetworkIdentifier.Network0 );
                _network1Monitor = new HeartbeatMonitor( NetworkIdentifier.Network1 );
                NetworkAccessService.RegisterPGProcessor( _network0Monitor, _network0Monitor.CurrentAddress );
                NetworkAccessService.RegisterPGProcessor( _network1Monitor, _network1Monitor.CurrentAddress );
                _network0Monitor.HeartbeatReceivedHandler += this.HandleHeartbeatReceived;
                _network1Monitor.HeartbeatReceivedHandler += this.HandleHeartbeatReceived;
            }
        }

        public void Start()
        {
            Record.Detail( "Starting SystemDiscoveryManager", _SystemDiscoveryCategory );

            this.IsActive = true;
            _heartbeatCountPollingTimer.Change( _HeartbeatCountPollingTime, _HeartbeatCountPollingTime );
        }

        public void Stop()
        {
            Record.Detail( "Stopping SystemDiscoveryManager", _SystemDiscoveryCategory );
            this.IsActive = false;
            _heartbeatCountPollingTimer.Change( Timeout.Infinite, Timeout.Infinite );

            if ( _heartbeatDiscoveryTaskId != -1 )
            {
                // Heartbeat Discovery was started but interrupted
                Alert.TaskEnd( _heartbeatDiscoveryTaskId );
                _heartbeatDiscoveryTaskId = -1;
            }

            if ( _unitContextDiscoveryTaskId != -1 )
            {
                // Unit Location Determination was started but interrupted
                Alert.TaskEnd( _unitContextDiscoveryTaskId );
                _unitContextDiscoveryTaskId = -1;
            }
        }

        public static void DumpUnitGUIDs( List<HJTypes.GUID28> unitGUIDList )
        {
            string unitGUIDListText = String.Empty;

            uint unitGUIDListCount = 0;

            foreach ( HJTypes.GUID28 designedUnitGUID in unitGUIDList )
            {
                unitGUIDListText += $"{designedUnitGUID.Value},";
                unitGUIDListCount += 1;
            }

            Record.Info( $"Discovered UnitGUIDList ({unitGUIDListCount}): {unitGUIDListText}", "Unit List" );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Properties
        ////////////////////////////////////////////////////////////////////////
        private bool HeartbeatDiscoveryInProgress => _heartbeatDiscoveryStopwatch.IsRunning;

        private bool HeartbeatDiscoveryTimedOut => HeartbeatDiscoveryInProgress && ( _heartbeatDiscoveryStopwatch.ElapsedMilliseconds > _HeartbeatDiscoveryTimeout );

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void OnTimerTick( object state )
        {
            if ( this.HeartbeatDiscoveryInProgress )
            {
                // The purpose of this lock is to prevent a race-condition with the heartbeat handler
                // which increments _newHeartbeatCount and decides whether or not to start heartbeat listening
                // based on if we are currently listening
                lock ( _heartbeatDiscoveryStopwatch )
                {
                    if ( _newHeartbeatCount == 0 )
                    {
                        Record.Detail( $"No new heartbeats seen for {_HeartbeatCountPollingTime} ms: heartbeat discovery cycle complete",
                                       _SystemDiscoveryCategory, outputToDebug: _Trace );

                        this.StopHeartbeatDiscovery();

                        if ( _newlyVisibleNodes.Count == 0 )
                        {
                            // Should never happen, but just in case...
                            this.DiscoveryCycleInProgress = false;
                            Record.Error( "Heartbeat discovery completed but NO new nodes!", _SystemDiscoveryCategory, outputToDebug: _Trace );
                        }
                    }
                    else if ( this.HeartbeatDiscoveryTimedOut )
                    {
                        Record.Error( $"Heartbeat discovery cycle timed out (i.e. we've been going {_HeartbeatDiscoveryTimeout}ms and we're STILL seeing new heartbeats)!",
                                      _SystemDiscoveryCategory, outputToDebug: _Trace );

                        if ( !_newlyVisibleNodes.Any() )
                        {
                            // Should never happen, but just in case...
                            this.DiscoveryCycleInProgress = false;
                            Record.Error( "Heartbeat discovery completed but NO new nodes!", _SystemDiscoveryCategory, outputToDebug: _Trace );
                        }
                    }
                    _newHeartbeatCount = 0;
                }
            }

            // Process the discovered system whenever new nodes are seen (this includes nodes that were invisible
            // but are now visible), so long as heartbeat discovery is not in progress. If heartbeat discovery is
            // in progress we'll wait till next time.
            if ( ( !this.HeartbeatDiscoveryInProgress ) && ( _newlyVisibleNodes.Count > 0 ) )
            {
                _unitContextDiscoveryTaskId = Alert.TaskStart( "Determining unit location...", _DiscoveryCategory );

                Record.Detail( "Processing Discovered System", _SystemDiscoveryCategory, outputToDebug: _Trace );

                // Pause the polling timer until we're done processing
                _heartbeatCountPollingTimer.Change( Timeout.Infinite, Timeout.Infinite );

                // Copy & clear the newly-visible nodes list
                var nodesToProcess = new List<DiscoveredNode>();
                lock ( _newlyVisibleNodesLock )
                {
                    nodesToProcess.AddRange( _newlyVisibleNodes );
                    _newlyVisibleNodes.Clear();
                }

                bool processedOk = this.ProcessDiscoveredSystem( nodesToProcess );
                Record.Detail( $"Processed DiscoveredSystem OK? {processedOk}", _SystemDiscoveryCategory, outputToDebug: _Trace );

                if ( !processedOk )
                {
                    // Didn't process OK - add these nodes back to the newly visible list to process next time
                    lock ( _newlyVisibleNodesLock )
                    {
                        _newlyVisibleNodes.AddRange( nodesToProcess );
                    }
                }

                this.DiscoveryCycleInProgress = false;
                this.DiscoveryCount += 1;

                if ( this.DiscoveryCycleCompleteHandler != null )
                {
                    Record.Detail( "Calling DiscoveryCycleCompleteHandler", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    this.DiscoveryCycleCompleteHandler( this, new DiscoveredSystemChangedEventArgs( nodesToProcess ) );
                    Alert.TaskEnd( _unitContextDiscoveryTaskId, doDefaultAutoClose: true );
                    _unitContextDiscoveryTaskId = -1;

                    SystemDiscoveryManager.DumpUnitGUIDs( this.DiscoveredSystem.UnitGUIDList );
                }
                else
                {
                    Record.Detail( "Not calling DiscoveryCycleCompleteHandler - is NULL!", _SystemDiscoveryCategory, outputToDebug: _Trace );
                }

                // Start polling again
                _heartbeatCountPollingTimer.Change( _HeartbeatCountPollingTime, _HeartbeatCountPollingTime );
            }
        }

        private bool UpdateNodeAddress( HJTypes.GUID28 guid, HJTypes.NodeNumber sourceNodeNumber, NodeAddress sourceNodeAddress )
        {
            var key = HJTypes.Convert.ToNodeGUID( guid, sourceNodeNumber );

            if ( !this.NodeTable.Keys.Contains( key ) )
            {
                Record.Detail( $"Attempting to update a node address for a node not in node list: {guid}.{sourceNodeNumber}",
                               _SystemDiscoveryCategory );

                return false;
            }

            DiscoveredNode node = this.NodeTable[key];
            NetworkInterface networkInterface = node.GetNetworkInterface( sourceNodeAddress.Network );

            if ( networkInterface == null )
            {
                Record.Error( $"Node {guid}.{sourceNodeNumber} has a null network interface", _SystemDiscoveryCategory );
                return false;
            }
            else
            {
                var oldAddress = networkInterface.CurrentAddress.ToString();
                var newAddress = sourceNodeAddress.ToString();
                var nodeNumber = node.NodeNumber;
                var nodeUnitType = node.Unit.UnitType;
                var nodeType = node.GetType().ToString();
                var network = sourceNodeAddress.Network.ToString();

                if ( networkInterface.CurrentAddress.Address != sourceNodeAddress.Address )
                {
                    Record.Detail( $"Node changed address: OldAddress={oldAddress}, NewAddress={newAddress}, " +
                                   $"GUID={guid}.{nodeNumber},UnitType={nodeUnitType}, NodeType={nodeType}",
                                   _SystemDiscoveryCategory, network );
                }
                else if ( !networkInterface.IsVisibleOnNetwork.Value )
                {
                    Record.Detail( $"Node became visible: OldAddress={oldAddress}, NewAddress={newAddress}, " +
                                   $"GUID={guid}.{nodeNumber}, UnitType={nodeUnitType}, NodeType={nodeType}",
                                   _SystemDiscoveryCategory, network );
                }


                // Deregister any existing PGProcessors against this network interface at the old address
                var existingPGProcessor = NetworkAccessService.GetPGProcessor( networkInterface.CurrentAddress );
                if ( existingPGProcessor == networkInterface )
                {
                    NetworkAccessService.DeregisterPGProcessor( networkInterface.CurrentAddress );
                    networkInterface.PropertyChanged -= this.OnIsVisiblePropertyChanged;
                }

                // Deregister any existing PGProcessors against the new address. There can only be ONE PGProcessor per address,
                // and since we've seen a  heartbeat from this node right now, it is currently the best candidate so anyone else
                // can bugger off.
                NetworkAccessService.DeregisterPGProcessor( sourceNodeAddress );

                if ( !NetworkAccessService.RegisterPGProcessor( networkInterface, sourceNodeAddress ) )
                {
                    Record.Error( $"Failed to register PGProcessor for node {node} at address {newAddress}",
                                  _SystemDiscoveryCategory, network );
                }

                bool wasVisible = node.IsVisible;

                networkInterface.PropertyChanged += this.OnIsVisiblePropertyChanged;
                networkInterface.HeartbeatReceived( sourceNodeAddress );

                if ( !wasVisible )
                {
                    if ( node is VCUControlNode )
                    {
                        this.RetrieveVesselIdentity( node as VCUControlNode );
                    }
                    else if ( node is CCUControlNode )
                    {
                        this.RetrieveVesselIdentity( node as CCUControlNode );
                    }
                    else
                    {
                        // Do nothing
                    }
                }
            }

            return true;
        }

        private void OnIsVisiblePropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            if ( ( sender is NetworkInterface ) && ( args.PropertyName == nameof( NetworkInterface.IsVisibleOnNetwork ) ) )
            {
                var networkInterface = sender as NetworkInterface;
                if ( !networkInterface.IsVisibleOnNetwork.Value )
                {
                    // Node went invisible - deregister PG Processor
                    if ( NetworkAccessService.GetPGProcessor( networkInterface.CurrentAddress ) == ( networkInterface as PGProcessor ) )
                    {
                        NetworkAccessService.DeregisterPGProcessor( networkInterface.CurrentAddress );
                        networkInterface.PropertyChanged -= this.OnIsVisiblePropertyChanged;
                    }
                }
                else
                {
                    bool nodeBecameVisible = false;
                    // Network Interface became visible
                    if ( networkInterface.ParentNode is DualNetworkNode )
                    {
                        var dualNetworkNode = ( networkInterface.ParentNode as DualNetworkNode );

                        if ( !( dualNetworkNode.Network0Interface.IsVisibleOnNetwork.Value &&
                                dualNetworkNode.Network1Interface.IsVisibleOnNetwork.Value ) )
                        {
                            // The other interface is still invisible, so this node must just have become visible
                            nodeBecameVisible = true;
                        }

                    }
                    else if ( networkInterface.ParentNode is SingleNetworkNode )
                    {
                        // Node MUST have been invisible before
                        nodeBecameVisible = true;
                    }
                    else
                    {
                        // Unknown node type!
                        Record.Error( $"Unknown node type {networkInterface.ParentNode.GetType()}", _SystemDiscoveryCategory );
                        // Let's assume it became visible to be on the safe side
                        nodeBecameVisible = true;
                    }

                    if ( nodeBecameVisible )
                    {
                        lock ( _newlyVisibleNodesLock )
                        {
                            _newlyVisibleNodes.Add( networkInterface.ParentNode );
                        }
                    }
                }
            }
        }

        private void RetrieveVesselIdentity( DualNetworkNode vesselControlProvider )
        {
            if ( vesselControlProvider is VCUControlNode vcuControlNode )
            {
                vcuControlNode.VesselIdentity.RetrievalSucceededHandler += this.OnVesselIdentityRetrievalSucceeded;

                NetworkAccessService.Retrieve( vcuControlNode.VesselIdentity, vcuControlNode.VisibleNetworkInterface?.CurrentAddress,
                                               null, maxRetryCount: _VesselIdentityRetrievalMaxRetries );
            }
            else if ( vesselControlProvider is CCUControlNode ccuControlNode )
            {
                ccuControlNode.VesselIdentity.RetrievalSucceededHandler += this.OnVesselIdentityRetrievalSucceeded;

                NetworkAccessService.Retrieve( ccuControlNode.VesselIdentity, ccuControlNode.VisibleNetworkInterface?.CurrentAddress,
                                               null, maxRetryCount: _VesselIdentityRetrievalMaxRetries );
            }
            else
            {
                // Shouldn't be calling this with other node types - do nothing
                return;
            }
        }

        private void OnVesselIdentityRetrievalSucceeded( object sender, EventArgs args )
        {
            this.VesselIdentityRetrievedHandler?.Invoke( sender, args );
        }

        private void OnNodePropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            this.NodePropertyChangedHandler?.Invoke( sender, args );
        }

        private void AddUnit( HJTypes.GUID28 guid, AVX3Types.UnitType type, HJTypes.NodeNumber sourceNodeNumber, NodeAddress sourceNodeAddress )
        {
            if ( this.UnitTable.ContainsKey( guid ) )
            {
                // Already have this unit
                Record.Detail( $"Already have {type}: {guid}.{sourceNodeNumber} (address {sourceNodeAddress})", _ModelConstructionCategory );
            }
            else
            {
                var networkIDText = sourceNodeAddress.Network.ToString();

                switch ( type )
                {
                    case AVX3Types.UnitType.ACU:
                        this.AddDiscoveredUnit( new DiscoveredACU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.BIU:
                        this.AddDiscoveredUnit( new DiscoveredBIU( guid ), networkIDText );
                        break;

                    case AVX3Types.UnitType.BTCU:
                        this.AddDiscoveredUnit( new DiscoveredBTCU( guid ), networkIDText );
                        break;

                    case AVX3Types.UnitType.CCU:
                        {
                            var discoveredCCU = new DiscoveredCCU( guid, sourceNodeNumber, sourceNodeAddress.Network );
                            this.AddDiscoveredUnit( discoveredCCU, networkIDText, false );

                            string successDetail = this.DiscoveredSystem.CCUs.AddUnit( discoveredCCU ) ? "CCU added" : "CCU NOT added";
                            Record.Detail( ( successDetail + $" to DiscoveredSystem {guid}" ), _ModelConstructionCategory, networkIDText );
                        }
                        break;

                    case AVX3Types.UnitType.DLU:
                        this.AddDiscoveredUnit( new DiscoveredCIU<DLUConsoleNode>( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.DPIU:
                        this.AddDiscoveredUnit( new DiscoveredDPIU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.ESIU:
                        this.AddDiscoveredUnit( new DiscoveredESIU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.FFCU:
                        this.AddDiscoveredUnit( new DiscoveredFFCU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.HJU:
                        this.AddDiscoveredUnit( new DiscoveredCIU<HJUConsoleNode>( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.HRIU:
                        this.AddDiscoveredUnit( new DiscoveredHRIU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.HRJU:
                        this.AddDiscoveredUnit( new DiscoveredHRJU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.HTU:
                        this.AddDiscoveredUnit( new DiscoveredCIU<HTUConsoleNode>( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.HWU:
                        this.AddDiscoveredUnit( new DiscoveredCIU<HWUConsoleNode>( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.JCU:
                        this.AddDiscoveredUnit( new DiscoveredJCU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.LCU:
                        this.AddDiscoveredUnit( new DiscoveredLCU( guid ), networkIDText );
                        break;

                    case AVX3Types.UnitType.MBU:
                        this.AddDiscoveredUnit( new DiscoveredMBU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.MJU:
                        this.AddDiscoveredUnit( new DiscoveredMJU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.SMJU:
                        this.AddDiscoveredUnit( new DiscoveredSMJU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.NTU:
                        this.AddDiscoveredUnit( new DiscoveredNTU( guid ), networkIDText );
                        break;

                    case AVX3Types.UnitType.PCU:
                        this.AddDiscoveredUnit( new DiscoveredPCU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.PCXU:
                        this.AddDiscoveredUnit( new DiscoveredPCXU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.SJU:
                        this.AddDiscoveredUnit( new DiscoveredSJU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.SDU:
                        this.AddDiscoveredUnit( new DiscoveredSDU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.VCU:
                        {
                            var discoveredVCU = new DiscoveredVCU( guid, sourceNodeAddress.Network );
                            this.AddDiscoveredUnit( discoveredVCU, networkIDText, false );

                            string successDetail = this.DiscoveredSystem.RingBus.VCUs.AddUnit( discoveredVCU ) ? "VCU added" : "VCU NOT added";
                            Record.Detail( ( successDetail + $" to DiscoveredSystem {guid}" ), _ModelConstructionCategory, networkIDText );
                        }
                        break;

                    case AVX3Types.UnitType.VDRIU:
                        this.AddDiscoveredUnit( new DiscoveredVDRIU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.XCIU:
                        this.AddDiscoveredUnit( new DiscoveredXCIU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    case AVX3Types.UnitType.XIU:
                        this.AddDiscoveredUnit( new DiscoveredXIU( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;

                    default:
                        Record.Detail( $"Unknown UnitType {type} from address {sourceNodeAddress.Network}.{sourceNodeAddress.Address}",
                                       _SystemDiscoveryCategory, networkIDText );

                        this.AddDiscoveredUnit( new DiscoveredUnknownUnit( guid, sourceNodeNumber, sourceNodeAddress.Network ), networkIDText );
                        break;
                }
            }
        }

        private void NewHeartbeatSeen()
        {
            // The purpose of this lock is to prevent a race-condition when the
            // OnTimerTick method is using _newHeartbeatCount to decide whether to stop the
            // discovery cycle
            lock ( _heartbeatDiscoveryStopwatch )
            {
                if ( !this.HeartbeatDiscoveryInProgress )
                {
                    // We've seen a new unit!
                    // Commencing a discovery cycle
                    this.StartHeartbeatDiscovery();
                }
                _newHeartbeatCount++;
            }
        }

        private void StartHeartbeatDiscovery()
        {
            _heartbeatDiscoveryTaskId = Alert.TaskStart( "Detecting Units...", _DiscoveryCategory );

            this.DiscoveryCycleInProgress = true;
            _heartbeatDiscoveryStopwatch.Reset();
            _heartbeatDiscoveryStopwatch.Start();
            Record.Detail( "** Start Heartbeat Discovery **", _SystemDiscoveryCategory );
        }

        private void StopHeartbeatDiscovery()
        {
            _heartbeatDiscoveryStopwatch.Stop();
            _heartbeatDiscoveryStopwatch.Reset();
            Record.Detail( "** Stop Heartbeat Discovery **", _SystemDiscoveryCategory );

            Alert.TaskEnd( _heartbeatDiscoveryTaskId, doDefaultAutoClose: true );
            _heartbeatDiscoveryTaskId = -1;
        }


        /// <summary>
        ///  Retrieve any additional RecordedAddresses needed to build the system model
        ///  RecordedAddresses are automatically retrieved from CCUs, PCUs, NTUs and VCUs the first
        ///  time they are seen, however it is necessary to request them again if a new unit is later discovered.
        /// </summary>
        /// <returns></returns>

        //////////////////////////////////////////////////////////////////////////
        // Private Recorded Address Retrieval & Processing Routines
        //////////////////////////////////////////////////////////////////////////
        private bool StartRecordedAddressesRetrieval( DiscoveredNode node, NetworkInterface networkInterface, int targetPort, int portIndex = -1 )
        {
            // Check for port index is required only if assigned other than default.
            bool match( RecordedAddresses recordedAddresses ) => ( ( recordedAddresses.Parent == node ) &&
                                                                   ( recordedAddresses.PortNumber.Value == (ulong)targetPort ) &&
                                                                   ( ( portIndex == -1 ) || ( recordedAddresses.PortIndex.Value == (ulong)portIndex ) ) &&
                                                                   ( recordedAddresses.RetrievalNetwork == networkInterface.CurrentAddress.Network ) );

            if ( ( networkInterface == null ) || ( !networkInterface.IsVisibleOnNetwork.Value ) )
            {
                Record.Error( $"Unable to start Recorded Address Retrieval to node {node} as network interface is null, or is not visible on network",
                              _SystemDiscoveryCategory, outputToDebug: _Trace );
                return false;
            }
            else if ( ( _runningRecordedAddressesRetrievals.Find( match ) != null ) ||
                      ( _completedRecordedAddressesRetrievals.Find( match ) != null ) )
            {
                Record.Detail( $"Not starting Recorded Address Retrieval to node {node} retrieval is already in process or complete",
                               _SystemDiscoveryCategory, outputToDebug: _Trace );
                return false;

            }
            else
            {
                var fields = new PGFieldList
                {
                    new PGValueField(AVX3Protocol.RecordedAddresses.PortNumberMetadata, targetPort)
                };

                var recordedAddresses = new RecordedAddresses( node, (uint)HamJet.Protocols.AVX3Protocol.PGNumber.PGNRecordedAddresses,
                                                               networkInterface.CurrentAddress.Network );
                recordedAddresses.PortNumber.Value = (ulong)targetPort;

                // Add in port index field if required.
                if ( portIndex != -1 )
                {
                    fields.Add( new PGValueField( AVX3Protocol.RecordedAddresses.PortIndexMetadata, portIndex ) );
                    recordedAddresses.PortIndex.Value = (ulong)portIndex;
                }

                recordedAddresses.RetrievalSucceededHandler += HandleRecordedAddressesRetrieval;
                recordedAddresses.RetrievalFailedHandler += HandleRecordedAddressesRetrievalFailure;

                PGNBasedOperationResult result = NetworkAccessService.Retrieve( recordedAddresses, networkInterface.CurrentAddress,
                                                                                fields, maxRetryCount: _RecordedAddressesRetrievalMaxRetries );

                bool success = ( result == PGNBasedOperationResult.Started || result == PGNBasedOperationResult.Successful );
                if ( result == PGNBasedOperationResult.Started )
                {
                    lock ( _runningRecordedAddressesRetrievals )
                    {
                        _runningRecordedAddressesRetrievals.Add( recordedAddresses );
                    }
                }
                return success;
            }
        }

        private bool RetrieveRecordedAddresses( List<DiscoveredNode> newNodes )
        {
            bool success = true;

            bool retrieveFromNTUs = false;
            bool retrieveFromVCUs = false;
            bool retrieveFromCCUs = false;
            bool retrieveFromPCUPropulsionLines = false;
            bool retrieveFromPCUBackups = false;
            bool retrieveFromHRIUs = false;

            foreach ( var node in newNodes )
            {
                switch ( node.Unit.UnitType )
                {
                    case AVX3Types.UnitType.ACU:
                    case AVX3Types.UnitType.BTCU:
                    case AVX3Types.UnitType.DLU:
                    case AVX3Types.UnitType.FFCU:
                    case AVX3Types.UnitType.HJU:
                    case AVX3Types.UnitType.HRIU:
                    case AVX3Types.UnitType.HTU:
                    case AVX3Types.UnitType.HWU:
                    case AVX3Types.UnitType.MBU:
                    case AVX3Types.UnitType.MJU:
                    case AVX3Types.UnitType.SMJU:
                    case AVX3Types.UnitType.SDU:
                    case AVX3Types.UnitType.SJU:
                    case AVX3Types.UnitType.VDRIU:
                    case AVX3Types.UnitType.XCIU:
                    case AVX3Types.UnitType.XIU:
                        // Cross Segment Unit. Need to query VCUs, NTUs, and CCUs to find out where it is
                        retrieveFromVCUs = true;
                        retrieveFromNTUs = true;
                        retrieveFromCCUs = true;
                        break;
                    case AVX3Types.UnitType.VCU:
                        // New VCU - we need to retrieve recorded addresses from ALL NTUs and VCUs to figure out what is where
                        // This isn't strictly necessary but it makes the code much simpler
                        retrieveFromNTUs = true;
                        retrieveFromVCUs = true;
                        break;
                    case AVX3Types.UnitType.NTU:
                        // New NTU - we need to retrieve recorded addresses from ALL NTUs and VCUs to figure out what is where
                        // This isn't strictly necessary but it makes the code much simpler
                        retrieveFromNTUs = true;
                        retrieveFromVCUs = true;
                        break;
                    case AVX3Types.UnitType.CCU:
                        retrieveFromCCUs = true;
                        break;
                    case AVX3Types.UnitType.JCU:
                    case AVX3Types.UnitType.LCU:
                    case AVX3Types.UnitType.PCXU:
                    case AVX3Types.UnitType.DPIU:
                        // JCU, PCXU, DPIU & LCU - Need to query PCUPropulsionLines to find out where it is
                        retrieveFromPCUPropulsionLines = true;
                        break;
                    case AVX3Types.UnitType.BIU:
                        // BIU - Need to query PCUBackupControls to find out where it is
                        retrieveFromPCUBackups = true;
                        break;
                    case AVX3Types.UnitType.PCU:
                        // New PCU. Technically only need to retrieve from the VCU and the new PCU
                        retrieveFromPCUBackups = true;
                        retrieveFromPCUPropulsionLines = true;
                        retrieveFromVCUs = true;
                        break;
                    case AVX3Types.UnitType.HRJU:
                        // HRJU - need to retrieve from HRIU
                        retrieveFromHRIUs = true;
                        break;
                    case AVX3Types.UnitType.ESIU:
                        // ESIUs can crop up anywhere in the system!
                        retrieveFromPCUPropulsionLines = true;
                        retrieveFromVCUs = true;
                        retrieveFromNTUs = true;
                        retrieveFromCCUs = true;
                        break;
                    case AVX3Types.UnitType.Unknown:
                    case AVX3Types.UnitType.Invalid:
                        // Don't expect to see these in NewUnits!
                        Record.Error( $"Unit with type {node.Unit.UnitType} in NewUnits! Don't know what to do",
                                      _SystemDiscoveryCategory, outputToDebug: _Trace );
                        break;
                    default:
                        Record.Error( $"Unhandled unit type {node.Unit.UnitType} in RetrieveAdditionalRecordedAddresses!",
                                      _SystemDiscoveryCategory, outputToDebug: _Trace );
                        break;
                }
            }

            if ( retrieveFromNTUs )
            {
                foreach ( var ntuMonitorNode in this.NodeTable.Values.OfType<NTUMonitorNode>() )
                {
                    success &= this.RetrieveRecordedAddresses( ntuMonitorNode );
                }
            }

            if ( retrieveFromVCUs )
            {
                foreach ( var vcuControlNode in this.NodeTable.Values.OfType<VCUControlNode>() )
                {
                    // Only retrieve RecordedAddresses from the VCU on the network that it is directly connected to
                    NetworkInterface networkInterface = DetermineDirectlyConnectedNetwork( vcuControlNode );

                    if ( networkInterface == null )
                    {
                        Record.Error( $"Unable to determine which network VCU Control {vcuControlNode.UnitGUID}.{vcuControlNode.NodeNumber} is " +
                                      $"directly connected to, so NOT starting Recorded Address Retrieval",
                                      _SystemDiscoveryCategory, outputToDebug: _Trace );
                    }
                    else
                    {
                        success &= this.RetrieveRecordedAddresses( vcuControlNode, networkInterface );
                    }
                }
            }

            if ( retrieveFromCCUs )
            {
                foreach ( var ccuControlNode in this.NodeTable.Values.OfType<CCUControlNode>() )
                {

                    // Each CCUControl node is only connected to the CAN cross bus directly on its Network 0, which may be what we call
                    // Network 0 or Network 1. However (since Edison) it will only reply to Recorded Addresses requests
                    // made on what it calls Network 0. So we attempt to retrieve on both networks, knowing that one will fail,
                    // then the network we receive a response on is the one that the addresses are valid for.
                    success &= this.RetrieveRecordedAddresses( ccuControlNode, ccuControlNode.Network0Interface );
                    success &= this.RetrieveRecordedAddresses( ccuControlNode, ccuControlNode.Network1Interface );
                }
            }

            if ( retrieveFromPCUPropulsionLines )
            {
                foreach ( var pcuPropulsionLineNode in this.NodeTable.Values.OfType<PCUPropulsionLineNode>() )
                {
                    // Each PCU Propulsion-Line node is only connected to Nodes belonging to Units that are on its Propulsion-Line Bus (Network 0),
                    // Which could be either our Network 0 or 1 - but we only want one, to avoid confusing units with nodes
                    // with the same address on different networks ie, 0.42 and 1.42.
                    success &= RetrieveRecordedAddresses( pcuPropulsionLineNode, pcuPropulsionLineNode.Network0Interface );
                }
            }

            if ( retrieveFromPCUBackups )
            {
                foreach ( var pcuBackupControlNode in this.NodeTable.Values.OfType<PCUBackupControlNode>() )
                {
                    // The PCU Backup node responds with addresses claimed on the same network as the
                    // request came from. We only really need to request on one network as BIUs are (pseudo) Dual Network nodes,
                    // but no harm in requesting on both
                    success &= this.RetrieveRecordedAddresses( pcuBackupControlNode, pcuBackupControlNode.Network0Interface );
                    success &= this.RetrieveRecordedAddresses( pcuBackupControlNode, pcuBackupControlNode.Network1Interface );
                }
            }

            if ( retrieveFromHRIUs )
            {
                foreach ( var node in this.NodeTable.Values.Where( node => node is HRIURemoteInterfaceNode ) )
                {
                    var hriuRemoteInterfaceNode = node as HRIURemoteInterfaceNode;
                    success &= this.RetrieveRecordedAddresses( hriuRemoteInterfaceNode, hriuRemoteInterfaceNode.NetworkInterface );
                }
            }

            return success;
        }

        private static NetworkInterface DetermineDirectlyConnectedNetwork( VCUControlNode vcuControlNode )
        {
            NetworkInterface networkInterface = null;

            NetworkInterface network0Interface = vcuControlNode.GetNetworkInterface( NetworkIdentifier.Network0 );
            NetworkInterface network1Interface = vcuControlNode.GetNetworkInterface( NetworkIdentifier.Network1 );

            VCUGateKeeperNode gatekeeper = ( vcuControlNode.Unit as DiscoveredVCU ).GateKeeperNode;

            if ( gatekeeper.IsVisible )
            {
                // If we can see the VCUGatekeeper, we know that the VCUControl node is directly connected
                // to the network that the VCUGatekeeper is NOT connected to.
                NetworkIdentifier gatekeeperNetwork = gatekeeper.NetworkInterface.CurrentAddress.Network;
                networkInterface = ( gatekeeperNetwork == NetworkIdentifier.Network0 ) ?
                                    network1Interface : network0Interface;
            }
            else if ( ( network0Interface.IsVisibleOnNetwork.Value ) && ( !network1Interface.IsVisibleOnNetwork.Value ) )
            {
                // Can't see the VCUGatekeeper and can only see the VCUControl on one network,
                // so this must be the one it is directly connected to
                networkInterface = network0Interface;

            }
            else if ( ( network1Interface.IsVisibleOnNetwork.Value ) && ( !network0Interface.IsVisibleOnNetwork.Value ) )
            {
                // Can't see the VCUGatekeeper and can only see the VCUControl on one network,
                // so this must be the one it is directly connected to
                networkInterface = network1Interface;

            }
            else
            {
                // Can see the VCUControl on both networks, but can't see the VCUGatekeeper !?
                // Can't determine directly connected network - leave as null
            }
            return networkInterface;
        }

        private bool RetrieveRecordedAddresses( NTUMonitorNode ntuNode )
        {
            // PENDING: Port number should come from HAL
            // 1 = CrossBus
            int port = 1;
            var guid = ntuNode.UnitGUID.Value;
            var currentAddress = ntuNode.NetworkInterface.CurrentAddress;

            Record.Detail( $"Starting RecordedAddresses retrieval from NTUMonitorNode {guid} {currentAddress} on port {port}",
                           _SystemDiscoveryCategory, currentAddress.Network.ToString() );

            // Move all visible units from the cross segment to UnitsWithUnknownBus as it really simplifies
            // getting the model correct, because it means we don't have to worry about removing units
            // that were previously on a different cross-segment from their old location, while still allowing units to be on
            // two cross segments for cross buses that aren't linked yet. The logic is much simpler if we just start with a clean slate.
            // However, we don't move units that are not currently visible, as we want these to stay in their last visible position.
            this.MoveAllVisibleUnitsToUnitsWithUnknownBus( ( ntuNode.Unit as DiscoveredNTU ).CrossBus.CrossSegment );

            return StartRecordedAddressesRetrieval( ntuNode, ntuNode.NetworkInterface, port );
        }

        private bool RetrieveRecordedAddresses( PCUPropulsionLineNode pcuPropulsionLineNode, NetworkInterface networkInterface )
        {
            // PENDING: Port number should come from HAL
            // 0 = PropulsionLineBus
            // 5 = LocalControlBus

            int port = 0;
            int localPort = 5;
            var guid = pcuPropulsionLineNode.UnitGUID.Value;
            var nodeNumber = pcuPropulsionLineNode.NodeNumber;
            var currentAddress = networkInterface.CurrentAddress;

            Record.Detail( $"Starting RecordedAddresses retrieval from PCUPropulsionLineNode {guid}.{nodeNumber} {currentAddress} on port {port}",
                           _SystemDiscoveryCategory, currentAddress.Network.ToString() );

            return ( this.StartRecordedAddressesRetrieval( pcuPropulsionLineNode, networkInterface, port ) &&
                     this.StartRecordedAddressesRetrieval( pcuPropulsionLineNode, networkInterface, localPort ) );
        }

        private bool RetrieveRecordedAddresses( PCUBackupControlNode pcuBackupNode, NetworkInterface networkInterface )
        {
            // PENDING: Port number should come from HAL
            // 0 = BackupBus
            int port = 0;
            var guid = pcuBackupNode.UnitGUID.Value;
            var nodeNumber = pcuBackupNode.NodeNumber;
            var currentAddress = networkInterface.CurrentAddress;

            Record.Detail( $"Starting RecordedAddresses retrieval from PCUBackupNode {guid}.{nodeNumber} {currentAddress} on port {port}",
                           _SystemDiscoveryCategory, currentAddress.Network.ToString(), outputToDebug: _Trace );

            return this.StartRecordedAddressesRetrieval( pcuBackupNode, networkInterface, port );
        }

        private bool RetrieveRecordedAddresses( VCUControlNode vcuNode, NetworkInterface networkInterface )
        {
            bool success = true;

            // PENDING: Port number should come from HAL
            // 0 = ExtensionBus
            int port = 0;
            var guid = vcuNode.UnitGUID.Value;
            var currentAddress = networkInterface.CurrentAddress;

            Record.Detail( $"Starting RecordedAddresses retrieval from VCUControlNode {guid} {currentAddress} on port {port}",
                           _SystemDiscoveryCategory, currentAddress.Network.ToString(), outputToDebug: _Trace );

            success &= this.StartRecordedAddressesRetrieval( vcuNode, networkInterface, port );

            // PENDING: Port number should come from HAL
            // 1 = RingBus
            port = 1;

            Record.Detail( $"Starting RecordedAddresses retrieval from VCUControlNode {guid} {currentAddress} on port {port}",
                           _SystemDiscoveryCategory, currentAddress.Network.ToString(), outputToDebug: _Trace );


            success &= this.StartRecordedAddressesRetrieval( vcuNode, networkInterface, port );

            // Move all units from the cross segment to UnitsWithUnknownBus as it really simplifies the
            // model building if we do this (see comment in RetrieveRecordedAddresses( NTUMonitorNode ntuNode )).
            this.MoveAllVisibleUnitsToUnitsWithUnknownBus( this.DiscoveredSystem.RingBus.CrossSegment );

            return success;
        }

        private bool RetrieveRecordedAddresses( CCUControlNode ccuControlNode, NetworkInterface networkInterface )
        {
            bool success = true;

            var discoveredCCU = ccuControlNode.Unit as DiscoveredCCU;

            // We need recorded addresses from Single/Centre CCUs, and StarboardOuter CCUs
            if ( ( discoveredCCU.PropulsionLineLocation == HJTypes.PropulsionLineLocation.Centre ) ||
                 ( discoveredCCU.PropulsionLineLocation == HJTypes.PropulsionLineLocation.StarboardOuter ) )
            {
                // PENDING: Port number should come from HAL
                // Crossbus = 0
                int port = 0;
                var guid = ccuControlNode.UnitGUID.Value;
                var currentAddress = networkInterface.CurrentAddress;

                Record.Detail( $"Starting RecordedAddresses retrieval from CCUControlNode {guid} {currentAddress} on port {port}",
                               _SystemDiscoveryCategory, currentAddress.Network.ToString(), outputToDebug: _Trace );

                // Ask for index 0 and 1 on this port
                success &= this.StartRecordedAddressesRetrieval( ccuControlNode, networkInterface, port, 0 );
                success &= this.StartRecordedAddressesRetrieval( ccuControlNode, networkInterface, port, 1 );

                // Move all units from the cross segment to UnitsWithUnknownBus as it really simplifies the
                // model building if we do this (see comment in RetrieveRecordedAddresses( NTUMonitorNode ntuNode )).
                this.MoveAllVisibleUnitsToUnitsWithUnknownBus( ( discoveredCCU ).CrossBus0.CrossSegment );
            }

            return success;
        }

        private bool RetrieveRecordedAddresses( HRIURemoteInterfaceNode hriuRemoteInterfaceNode, NetworkInterface networkInterface )
        {
            // PENDING: Port number should come from HAL
            // HandHeldRemote bus
            int port = 1;
            var guid = hriuRemoteInterfaceNode.UnitGUID.Value;
            var currentAddress = networkInterface.CurrentAddress;

            Record.Detail( $"Starting RecordedAddresses retrieval from HRIURemoteInterfaceNode {guid} {currentAddress} on port {port}",
                           _SystemDiscoveryCategory, currentAddress.Network.ToString(), outputToDebug: _Trace );

            return this.StartRecordedAddressesRetrieval( hriuRemoteInterfaceNode, networkInterface, port );
        }

        private void ProcessRecordedAddresses( RecordedAddresses recordedAddresses )
        {
            var recorderNode = (DiscoveredNode)recordedAddresses.Parent;
            var network = recordedAddresses.RetrievalNetwork;
            var recorderUnitType = recorderNode.Unit.UnitType;
            var recordedGuid = recorderNode.UnitGUID.Value;
            var nodeNumber = recorderNode.NodeNumber;
            var portNumber = recordedAddresses.PortNumber.Value;
            var portIndex = recordedAddresses.PortIndex.Value;
            var recordedAddressesCount = recordedAddresses.Addresses.Count;

            Record.Detail( $"Processing RecordedAddresses from {recorderUnitType} {recordedGuid}.{nodeNumber} port {portNumber} index {portIndex} " +
                           $"on network {network} - got {recordedAddressesCount}",
                           _SystemDiscoveryCategory, network.ToString(), outputToDebug: _Trace );

            string addressListText = String.Empty;

            foreach ( UnsignedIntegerDataValue addressData in recordedAddresses.Addresses )
            {

                addressListText = ( addressListText == String.Empty ) ? $"{network}.{ addressData.Value}" :
                                                                        $"{addressListText},{network}.{addressData.Value}";
            }

            Record.Detail( addressListText, _SystemDiscoveryCategory, network.ToString() );

            DiscoveredUnit recorderUnit = recorderNode.Unit;
            if ( recorderUnit == null )
            {
                Record.Error( $"Null unit! node {recorderNode}", _SystemDiscoveryCategory, "??" );
                return;
            }

            // For each recorded address, find the corresponding unit in this.NodeTable,
            // then process depending on the type of the recorder unit.
            foreach ( var address in recordedAddresses.Addresses )
            {
                DiscoveredUnit recordedUnit = null;
                DiscoveredUnit invisibleRecordedUnit = null;
                foreach ( var node in this.NodeTable.Values )
                {
                    NetworkInterface port = node.GetNetworkInterface( network );
                    if ( ( port != null ) &&
                         ( port.CurrentAddress.Network == network ) &&
                         ( port.CurrentAddress.Address == (byte)address.Value ) )
                    {
                        if ( port.IsVisibleOnNetwork.Value )
                        {
                            recordedUnit = node.Unit;
                            break;
                        }
                        else
                        {
                            // Not visible on network - keep going to see if we find anything better
                            invisibleRecordedUnit = node.Unit;
                        }
                    }
                }

                if ( ( recordedUnit == null ) && ( invisibleRecordedUnit != null ) )
                {
                    // No visible unit matched, but an invisible one did, so use that
                    recordedUnit = invisibleRecordedUnit;
                }

                if ( recordedUnit == null )
                {
                    Record.Detail( $"{recorderUnitType} {recordedGuid} recorded an address {network}.{address.Value} which we didn't discover from heartbeats",
                                   _SystemDiscoveryCategory, network.ToString() );

                    if ( NetworkAccessService.IsLocalAddress( network, address.Value ) )
                    {
                        Record.Info( $"Recorded address {network}.{address.Value} is OUR ADDRESS", _SystemDiscoveryCategory );
                    }
                }
                else
                {
                    if ( ( recorderUnitType == AVX3Types.UnitType.NTU ) && ( recorderNode is NTUMonitorNode ) )
                    {
                        this.ProcessRecordedAddress( recorderUnit as DiscoveredNTU, recordedUnit, (byte)address.Value, network );
                    }
                    else if ( ( recorderUnitType == AVX3Types.UnitType.HRIU ) && ( recorderNode is HRIURemoteInterfaceNode ) )
                    {
                        this.ProcessRecordedAddress( recorderUnit as DiscoveredHRIU, recordedUnit, (byte)address.Value, network );
                    }
                    else if ( recorderUnitType == AVX3Types.UnitType.PCU )
                    {
                        if ( recorderNode is PCUPropulsionLineNode )
                        {
                            this.ProcessRecordedAddress( recorderUnit as DiscoveredPCU,
                                                         recordedUnit,
                                                         (byte)address.Value, network );
                        }
                        else if ( recorderNode is PCUBackupControlNode )
                        {
                            this.ProcessBackupRecordedAddress( recorderUnit as DiscoveredPCU,
                                                               recordedUnit,
                                                               (byte)address.Value, network );
                        }
                        else
                        {
                            // We didn't order this - ignore
                        }
                    }
                    else if ( ( recorderUnitType == AVX3Types.UnitType.VCU ) && ( recorderNode is VCUControlNode ) )
                    {
                        this.ProcessRecordedAddress( recorderUnit as DiscoveredVCU, recordedUnit, (byte)address.Value, network,
                                                     (int)recordedAddresses.PortNumber.Value );
                    }
                    else if ( ( recorderUnitType == AVX3Types.UnitType.CCU ) && ( recorderNode is CCUControlNode ) )
                    {
                        this.ProcessRecordedAddress( recorderUnit as DiscoveredCCU, nodeNumber, recordedUnit, (byte)address.Value, network,
                                                     (int)recordedAddresses.PortIndex.Value );
                    }
                    else
                    {
                        // Do nothing
                    }
                }
            }
        }

        private void ProcessRecordedAddress( DiscoveredVCU recorderVCU, DiscoveredUnit recordedUnit, byte address, NetworkIdentifier network, int port )
        {
            var recordedUnitType = recordedUnit.UnitType;
            var recordedGuid = recordedUnit.UnitGUID;
            var recorderGuid = recorderVCU.UnitGUID;

            if ( port == 0 )
            {
                // Extension-Bus port
                if ( recordedUnitType != AVX3Types.UnitType.NTU )
                {
                    // Not an NTU - don't care. This happens as the NTU bridges traffic from its cross-bus.
                }
                else if ( recorderVCU.ExtensionBus.NTUs.Exists( recordedUnit.UnitGUID ) )
                {
                    // We already added this - no need to do it again
                }
                else
                {

                    Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the discovered extension-bus of VCU {recorderGuid}",
                                 _ModelConstructionCategory, network.ToString() );

                    // Associate the NTU with the recorder VCU
                    var recordedNTU = recordedUnit as DiscoveredNTU;

                    if ( recordedNTU != null )
                    {
                        recordedNTU.AssociatedVCU = recorderVCU;
                    }

                    recorderVCU.ExtensionBus.AddUnit( recordedUnit );

                    // Remove unit from UnitsWithUnknownBus, if it is there
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                    {
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                    }
                    else
                    {
                        // May have been on a different VCU before
                        bool removed = false;
                        foreach ( var vcuUnit in this.DiscoveredSystem.RingBus.VCUs.Items )
                        {
                            if ( vcuUnit != recorderVCU )
                            {
                                var vcu = vcuUnit as DiscoveredVCU;
                                if ( vcu.ExtensionBus.NTUs.Exists( recordedNTU.UnitGUID ) )
                                {
                                    vcu.ExtensionBus.RemoveUnit( recordedNTU );
                                    removed = true;
                                    break;
                                }
                            }
                        }

                        if ( !removed )
                        {
                            Record.Error( $"Added {recordedUnitType} {recordedGuid} with address {network}.{address} to the " +
                                          $"extension-bus of VCU {recorderGuid}, " +
                                          $"but it doesn't exist in UnitsWithUnknownBus and was not associated with another VCU",
                                          _ModelConstructionCategory, network.ToString() );
                        }
                    }
                }
            }
            else if ( port == 1 )
            {
                // Ring-bus port

                if ( recordedUnitType == AVX3Types.UnitType.VCU )
                {
                    // The other VCU - no action needed
                }
                else if ( recordedUnitType == AVX3Types.UnitType.NTU )
                {
                    // An NTU - shouldn't happen!
                    Record.Error( $"Saw NTU {recordedGuid} with address {network}.{address} on port 1 of VCU {recorderGuid}",
                                  _ModelConstructionCategory, network.ToString() );
                }
                else if ( recordedUnitType == AVX3Types.UnitType.JCU )
                {
                    // A JCU - ignore this - it is not part of the ring bus
                }
                else if ( recordedUnitType == AVX3Types.UnitType.BIU )
                {
                    // A BIU - ignore this - it is not part of the ring bus
                }
                else if ( recordedUnitType == AVX3Types.UnitType.LCU )
                {
                    // A LCU - ignore this - it is not part of the ring bus
                }
                else if ( recordedUnitType == AVX3Types.UnitType.PCXU )
                {
                    // A PCXU - ignore this - it is not part of the ring bus
                }
                else if ( recordedUnitType == AVX3Types.UnitType.DPIU )
                {
                    // A DPIU - ignore this - it is not part of the ring bus
                }
                else if ( recordedUnitType == AVX3Types.UnitType.PCU )
                {
                    // PCU - add to propulsion segment. We can't actually tell it's on the propulsion
                    // segment not the cross segment, but at least we know it's in the ring.
                    Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} " +
                                 $"to the propulsion-segment of the ring-bus",
                                 _ModelConstructionCategory, network.ToString() );

                    this.AddUnitToPropulsionSegment( recordedUnit );
                }
                else
                {
                    // Not an NTU, VCU, JCU, BIU, LCU, PCXU, DPIU, or PCU
                    bool addToCrossSegment = true;

                    if ( recordedUnitType == AVX3Types.UnitType.ESIU )
                    {
                        // ESIU - check it's not already on a propulsion-line bus
                        bool alreadyOnPropulsionLineBus = this.DiscoveredSystem.RingBus.PropulsionSegment.PCUs.Items.Any( ( unit ) =>
                        {
                            if ( unit is DiscoveredPCU pcu )
                            {
                                return pcu.PropulsionLineBus.ESIUs.Items.Contains( recordedUnit );
                            }
                            return false;
                        } );
                        addToCrossSegment = !alreadyOnPropulsionLineBus;
                    }

                    if ( addToCrossSegment )
                    {
                        Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the cross-segment of the ring-bus",
                                     _ModelConstructionCategory, network.ToString() );
                        this.AddUnitToCrossSegment( recordedUnit, this.DiscoveredSystem.RingBus.CrossSegment );
                    }
                }
            }
            else
            {
                // Unknown port!
                Record.Detail( $"Received recorded addresses from PCU on an unexpected port {port}!",
                               _ModelConstructionCategory, network.ToString() );
            }
        }

        private void ProcessRecordedAddress( DiscoveredNTU recorderNTU, DiscoveredUnit recordedUnit, byte address, NetworkIdentifier network )
        {
            if ( recorderNTU.CrossBus.CrossSegment.HasUnit( recordedUnit ) )
            {
                // We already added this - no need to do it again
            }
            else
            {
                var recordedUnitType = recordedUnit.UnitType;
                var recordedGuid = recordedUnit.UnitGUID;
                var recorderGuid = recorderNTU.UnitGUID;

                Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the cross-bus of NTU {recorderGuid}",
                             _ModelConstructionCategory, network.ToString() );
                this.AddUnitToCrossSegment( recordedUnit, recorderNTU.CrossBus.CrossSegment );
            }
        }

        private void ProcessRecordedAddress( DiscoveredCCU recorderCCU, HJTypes.NodeNumber nodeNumber, DiscoveredUnit recordedUnit,
                                             byte address, NetworkIdentifier network, int portIndex )
        {
            if ( recordedUnit is DiscoveredCCU )
            {
                // It's just the other CCU. Do nothing.
                Record.Detail( $"CCUControl address {network}.{address} is not part of the cross segment - no action needed.",
                               _ModelConstructionCategory );
                return;
            }

            DiscoveredCrossBus relevantCrossBus = null;

            // Currently we will only ask StarboardOuter or Single Jet CCUControl nodes for recorded addresses.
            // This will only work for Single and Dual CCU systems
            if ( nodeNumber.Value == 0 )
            {
                if ( portIndex == 0 )
                {
                    relevantCrossBus = recorderCCU.CrossBus0;
                }
                else if ( portIndex == 1 )
                {
                    relevantCrossBus = recorderCCU.CrossBus1;
                }
                else
                {
                    // Do nothing.
                }

            }
            // No need to Process Node 1 for Single - It's the same CrossBus so we already recorded these addresses when we processed Node 0
            else if ( ( recorderCCU.PropulsionLineLocation == HJTypes.PropulsionLineLocation.StarboardOuter ) &&
                      ( nodeNumber.Value == 1 ) )
            {
                // It does not matter which port index goes to which cross bus,
                // as long as they are in the opposite order between node 0 and 1.
                if ( portIndex == 0 )
                {
                    relevantCrossBus = recorderCCU.CrossBus1;
                }
                else if ( portIndex == 1 )
                {
                    relevantCrossBus = recorderCCU.CrossBus0;
                }
                else
                {
                    // Do nothing.
                }
            }

            if ( relevantCrossBus != null )
            {
                if ( relevantCrossBus.CrossSegment.HasUnit( recordedUnit ) )
                {
                    // We already added this - no need to do it again
                }
                else
                {
                    var recordedUnitType = recordedUnit.UnitType;
                    var recordedGuid = recordedUnit.UnitGUID;
                    var recorderGuid = recorderCCU.UnitGUID;

                    Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the CrossBus{relevantCrossBus} of CCU {recorderGuid}",
                                 _ModelConstructionCategory, network.ToString() );

                    this.AddUnitToCrossSegment( recordedUnit, relevantCrossBus.CrossSegment );
                }
            }
            else
            {
                Record.Error( $"Cannot determine unit location of node {network}.{address} - seen from CCU {recorderCCU.UnitGUID} port index {portIndex}",
                              _ModelConstructionCategory, network.ToString() );
            }
        }

        private void ProcessRecordedAddress( DiscoveredHRIU recorderHRIU, DiscoveredUnit recordedUnit, byte address, NetworkIdentifier network )
        {
            var recordedUnitType = recordedUnit.UnitType;
            var recordedGuid = recordedUnit.UnitGUID;
            var recorderGuid = recorderHRIU.UnitGUID;

            // It's an HRJU, and that's what we're looking for
            if ( recordedUnitType == AVX3Types.UnitType.HRJU )
            {
                // Remove unit from UnitsWithUnknownBus, if it is there
                if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedUnit.UnitGUID ) )
                {
                    this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedUnit.UnitGUID ), out _ );
                }
                else
                {
                    // Unit must have been associated with a different HRIU before => remove
                    bool removed = false;

                    foreach ( var crossbus in this.DiscoveredSystem.CrossBuses )
                    {
                        foreach ( var discoveredUnit in crossbus.CrossSegment.HRIUs.Items )
                        {
                            if ( ( discoveredUnit is DiscoveredHRIU discoveredHRIU ) && ( discoveredHRIU.HRJU == recordedUnit ) )
                            {
                                removed = true;
                                discoveredHRIU.DisconnectHRJU( discoveredHRIU.HRJU );
                                break;
                            }
                        }
                    }

                    if ( !removed )
                    {
                        // Unit wasn't in UnitsWithUnknownBus OR associated with a HRIU!
                        Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus or associated with a HRIU!",
                                      _ModelConstructionCategory );
                    }
                }

                // Now add/re-add the HRJU - even if it's the same HRJU, we want to know if it's been disconnected and reconnected
                Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the discovered HRIU {recorderGuid}",
                             _ModelConstructionCategory, network.ToString() );

                DiscoveredHRJU hrju = ( recordedUnit as DiscoveredHRJU );

                recorderHRIU.SetConnectedHRJU( hrju );
            }
            else
            {
                // Not an HRJU!
                Record.Error( $"HRIU {recorderGuid} recorded seeing a {recordedUnitType} with address {network}.{address}, GUID {recordedGuid}",
                              _ModelConstructionCategory, network.ToString() );
            }
        }

        private void ProcessRecordedAddress( DiscoveredPCU recorderPCU, DiscoveredUnit recordedUnit, byte address, NetworkIdentifier network )
        {
            var recordedUnitType = recordedUnit.UnitType;
            var recordedGuid = recordedUnit.UnitGUID;
            var recorderGuid = recorderPCU.UnitGUID;

            Record.Detail( $"Processing Recorded Addresses for PCU GUID={recorderGuid}, recorded GUID = {recordedGuid}", _DiscoveryCategory );

            if ( recordedUnitType == AVX3Types.UnitType.JCU )
            {
                // Check all the exiting JCUs to see if they're still visible - the old single-JCU code used to do this
                // and I'm not really certain if it's still required - so I'm leaving it in...
                CollectionOfDiscoveredUnit jcusToRemove = new CollectionOfDiscoveredUnit();

                foreach ( DiscoveredJCU discoveredJCU in recorderPCU.PropulsionLineBus.JCUs.Items.OfType<DiscoveredJCU>() )
                {
                    if ( discoveredJCU != recordedUnit as DiscoveredJCU )
                    {
                        if ( !discoveredJCU.ControlNodeA.IsVisible && !discoveredJCU.ControlNodeB.IsVisible )
                        {
                            jcusToRemove.Items.Add( discoveredJCU );
                        }
                    }
                }

                foreach ( DiscoveredJCU bogusJCU in jcusToRemove.Items.OfType<DiscoveredJCU>() )
                {
                    // There was already a different JCU on this propulsion line, but it's not visible any more
                    // Demote it to 'UnitsWithUnknownBus'
                    Record.Info( $"PCU {recorderGuid} already had JCU {bogusJCU.UnitGUID} on its " +
                                 $"propulsion line, but it's not visible so bumping to UnitsWithUnknownBus",
                                 _ModelConstructionCategory, network.ToString() );

                    this.DiscoveredSystem.UnitsWithUnknownBus.AddUnit( bogusJCU );
                    recorderPCU.PropulsionLineBus.RemoveUnit( bogusJCU );
                }

                if ( !recorderPCU.PropulsionLineBus.JCUs.Exists( recordedGuid ) )
                {
                    // Remove unit from 'UnitsWithUnknownBus', if it is there...
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                    {
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                    }
                    else
                    {
                        // Unit must have been associated with a different propulsion line bus before (i.e. a different PCU) => remove
                        bool removed = false;

                        foreach ( var pcuUnit in this.DiscoveredSystem.RingBus.PropulsionSegment.PCUs.Items )
                        {
                            var pcu = pcuUnit as DiscoveredPCU;
                            if ( pcu.PropulsionLineBus.JCUs.Exists( recordedGuid ) )
                            {
                                removed = true;
                                pcu.PropulsionLineBus.RemoveUnit( recordedUnit );
                                break;
                            }
                        }

                        if ( !removed )
                        {
                            // Unit wasn't in 'UnitsWithUnknownBus OR associated with a Propulsion-Line bus!
                            Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus " +
                                          $"or associated with a PropulionLine Bus!",
                                          _ModelConstructionCategory );
                        }
                    }

                    Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the " +
                                 $"discovered Propulsion-Line bus of PCU {recorderGuid}",
                                 _ModelConstructionCategory, network.ToString() );

                    recorderPCU.PropulsionLineBus.AddUnit( recordedUnit );
                }
                else
                {
                    // We already added this - no need to do it again
                }
            }
            else if ( recordedUnitType == AVX3Types.UnitType.LCU )
            {
                if ( recorderPCU.LCU != recordedUnit as DiscoveredLCU )
                {
                    bool moveToPCU = true;
                    if ( recorderPCU.LCU != null )
                    {
                        if ( recorderPCU.LCU.LocalControlNode.IsVisible )
                        {
                            // There's already a LCU linked to this PCU, and it's still visible!
                            moveToPCU = false;
                            Record.Info( $"PCU {recorderGuid} already had a LCU {recorderPCU.LCU.UnitGUID} " +
                                         $"on it local link bus and it's still visible so NOT adding LCU {recordedGuid}",
                                         _ModelConstructionCategory, network.ToString() );
                        }
                        else
                        {
                            // There was already a LCU linked to this PCU, but it's not visible
                            // Demote it to UnitsWithUnknownBus
                            Record.Info( $"PCU {recorderGuid} already had a linked LCU {recorderPCU.LCU.UnitGUID}, " +
                                         $"but it's not visible so bumping to UnitsWithUnknownBus and adding LCU {recordedGuid}",
                                         _ModelConstructionCategory, network.ToString() );

                            this.DiscoveredSystem.UnitsWithUnknownBus.AddUnit( recorderPCU.LCU );
                            recorderPCU.RemoveLCU( recorderPCU.LCU );
                        }
                    }
                    else
                    {
                        // No LCU on this propulsion line yet - all good
                    }

                    if ( moveToPCU )
                    {
                        // Remove unit from UnitsWithUnknownBus, if it is there
                        if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                        {
                            this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                        }
                        else
                        {
                            // Unit must have been associated with a different propulsion line bus before (i.e. a different PCU) => remove
                            bool removed = false;

                            foreach ( var pcuUnit in this.DiscoveredSystem.RingBus.PropulsionSegment.PCUs.Items )
                            {
                                var pcu = pcuUnit as DiscoveredPCU;
                                if ( pcu.LCU == recordedUnit )
                                {
                                    removed = true;
                                    pcu.LCU = null;
                                    break;
                                }
                            }

                            if ( !removed )
                            {
                                // Unit wasn't in UnitsWithUnknownBus OR associated with a PCU!
                                Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus or associated with a PCU!",
                                              _ModelConstructionCategory );
                            }
                        }
                        Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the discovered PCU {recorderGuid}",
                                     _ModelConstructionCategory, network.ToString() );

                        recorderPCU.AddLCU( recordedUnit as DiscoveredLCU );
                    }
                }
                else
                {
                    // We already added this - no need to do it again
                }
            }
            else if ( recordedUnitType == AVX3Types.UnitType.ESIU )
            {
                if ( !recorderPCU.PropulsionLineBus.ESIUs.Exists( recordedUnit.UnitGUID ) )
                {
                    bool found = true;
                    // Remove unit from UnitsWithUnknownBus, if it is there
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                    {
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );

                    }
                    else if ( this.DiscoveredSystem.RingBus.CrossSegment.ESIUs.Exists( recordedGuid ) )
                    {
                        // Have already been (incorrectly) added to the Ring Bus, so steal it from there.
                        // If the VCU reports seeing this unti after this method is called, that's OK as it won't steal it from the Propulsion-Line Bus
                        this.DiscoveredSystem.RingBus.CrossSegment.ESIUs.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                    }
                    else
                    {
                        found = false;
                        Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus or associated with the Ring Bus Cross-Segment!",
                                      _ModelConstructionCategory );
                    }

                    if ( found )
                    {
                        recorderPCU.PropulsionLineBus.AddUnit( recordedUnit );
                        Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the Propulsion-Line Bus for discovered PCU {recorderGuid}",
                                     _ModelConstructionCategory, network.ToString() );
                    }
                }
                else
                {
                    // We already added this - no need to do it again
                }
            }
            else if ( recordedUnitType == AVX3Types.UnitType.PCXU )
            {
                if ( !recorderPCU.PropulsionLineBus.PCXUs.Exists( recordedUnit.UnitGUID ) )
                {
                    bool removed = false;
                    // Remove unit from UnitsWithUnknownBus, if it is there
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                    {
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                        removed = true;
                    }
                    else
                    {
                        // Unit must have been associated with a different propulsion line bus before (i.e. a different PCU) => remove
                        foreach ( var pcuUnit in this.DiscoveredSystem.RingBus.PropulsionSegment.PCUs.Items )
                        {
                            var pcu = pcuUnit as DiscoveredPCU;
                            if ( pcu.PropulsionLineBus.PCXUs.Exists( recordedGuid ) )
                            {
                                removed = true;
                                pcu.PropulsionLineBus.RemoveUnit( recordedUnit );
                                break;
                            }
                        }
                    }

                    if ( removed )
                    {
                        recorderPCU.PropulsionLineBus.AddUnit( recordedUnit );
                        Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the discovered Propulsion-Line Bus of PCU {recorderGuid}",
                                     _ModelConstructionCategory, network.ToString() );
                    }
                    else
                    {
                        Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus or associated with a PropulionLine Bus!",
                                      _ModelConstructionCategory );
                    }
                }
                else
                {
                    // We already added this - no need to do it again
                }
            }
            else if ( recordedUnitType == AVX3Types.UnitType.DPIU )
            {
                if ( !recorderPCU.PropulsionLineBus.DPIUs.Exists( recordedUnit.UnitGUID ) )
                {
                    bool removed = false;
                    // Remove unit from UnitsWithUnknownBus, if it is there
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                    {
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                        removed = true;
                    }
                    else
                    {
                        // Unit must have been associated with a different propulsion line bus before (i.e. a different PCU) => remove
                        foreach ( var pcuUnit in this.DiscoveredSystem.RingBus.PropulsionSegment.PCUs.Items )
                        {
                            var pcu = pcuUnit as DiscoveredPCU;
                            if ( pcu.PropulsionLineBus.DPIUs.Exists( recordedGuid ) )
                            {
                                removed = true;
                                pcu.PropulsionLineBus.RemoveUnit( recordedUnit );
                                break;
                            }
                        }
                    }

                    if ( removed )
                    {
                        recorderPCU.PropulsionLineBus.AddUnit( recordedUnit );
                        Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the discovered Propulsion-Line Bus of PCU {recorderGuid}",
                                     _ModelConstructionCategory, network.ToString() );
                    }
                    else
                    {
                        Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus or associated with a PropulionLine Bus!",
                                      _ModelConstructionCategory );
                    }
                }
                else
                {
                    // We already added this - no need to do it again
                }
            }
            else
            {
                // Not a JCU, LCU, ESIU, PCXU, or DPIU!
                Record.Error( $"PCU {recorderGuid} recorded seeing a {recordedUnitType} with address {network}.{address}," +
                              $" GUID {recordedGuid} on its Propulsion-Line bus!",
                              _ModelConstructionCategory, network.ToString() );
            }
        }

        private void ProcessBackupRecordedAddress( DiscoveredPCU recorderPCU, DiscoveredUnit recordedUnit, byte address, NetworkIdentifier network )
        {
            var recordedUnitType = recordedUnit.UnitType;
            var recordedGuid = recordedUnit.UnitGUID;
            var recorderGuid = recorderPCU.UnitGUID;

            if ( recordedUnitType != AVX3Types.UnitType.BIU )
            {
                // Not a BIU!
                Record.Error( $"PCU {recorderGuid} recorded seeing a {recordedUnitType} with address {network}.{address}, " +
                              $"GUID {recordedGuid} on its backup bus!",
                              _ModelConstructionCategory, network.ToString() );
            }
            else if ( recorderPCU.BackupBus.Contains( recordedUnit ) )
            {
                // Recorded unit is already part of the recorder PCU's backup bus
            }
            else
            {

                // Remove unit from UnitsWithUnknownBus, if it is there
                if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( recordedGuid ) )
                {
                    this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( recordedGuid ), out _ );
                }
                else
                {
                    // Unit must have been associated with a different backup bus before (i.e. a different PCU) => remove
                    bool removed = false;

                    foreach ( var pcuUnit in this.DiscoveredSystem.RingBus.PropulsionSegment.PCUs.Items )
                    {
                        var pcu = pcuUnit as DiscoveredPCU;
                        if ( pcu.BackupBus.Contains( recordedUnit ) )
                        {
                            removed = true;
                            pcu.BackupBus.RemoveUnit( recordedUnit );
                            break;
                        }

                    }

                    if ( !removed )
                    {
                        // Unit wasn't in UnitsWithUnknownBus OR associated with a cross bus!
                        Record.Error( $"Unit {recordedUnitType} {recordedGuid} not in UnitsWithUnknownBus or associated with a Backup Bus!",
                                      _ModelConstructionCategory );
                    }
                }

                Record.Info( $"Adding {recordedUnitType} {recordedGuid} with address {network}.{address} to the discovered backup bus of PCU {recorderGuid}",
                             _ModelConstructionCategory, network.ToString() );

                recorderPCU.BackupBus.AddUnit( recordedUnit );
            }
        }

        //////////////////////////////////////////////////////////////////////////
        // Private System Model Construction Routines
        //////////////////////////////////////////////////////////////////////////

        private void AddDiscoveredUnit( DiscoveredUnit discoveredUnit, string networkIDText, bool addToUnitsWithUnknownBus = true )
        {
            Record.Detail( $"ADDING {discoveredUnit.UnitType} {discoveredUnit.UnitGUID}", _ModelConstructionCategory, networkIDText );

            foreach ( var node in discoveredUnit.DiscoveredNodes )
            {
                this.AddNode( discoveredUnit.UnitGUID, node );
            }

            this.AddUnitToLookupTable( discoveredUnit );

            if ( addToUnitsWithUnknownBus )
            {
                this.AddUnitWithUnknownBus( discoveredUnit );
            }
        }

        private bool ProcessDiscoveredSystem( List<DiscoveredNode> newNodes )
        {
            if ( !this.WaitForStableAddressAllocation() )
            {
                // Didn't get stable addresses. Best not to try and process now as
                // the Recorded Addresses may return incorrect information which
                // would cause an incorrect model to be built. This happens when nodes are changing
                // address, which will kick off a new discovery cycle which will call ProcessDiscoveredSystem
                // again.
                return false;
            }

            // Need to get CCU Locations so we know which CCU To ask for RecordedAddresses
            if ( this.DiscoveredSystem.CCUs.Count > 0 && !_ccuLocationsDiscovered )
            {
                this.DiscoverCCULocations();
            }
            else
            {
                Record.Info( $"CCU Location Discovery not required - skipping", _DiscoveryCategory, outputToDebug: _Trace );
            }

            this.RetrieveRecordedAddresses( newNodes );

            this.WaitForRecordedAddressRetrievals();

            List<RecordedAddresses> recordedAddressesToProcess;
            lock ( _completedRecordedAddressesRetrievals )
            {
                recordedAddressesToProcess = new List<RecordedAddresses>( _completedRecordedAddressesRetrievals );
                _completedRecordedAddressesRetrievals.Clear();
            }

            bool duplicatesExist = this.CheckForDuplicateAddresses( recordedAddressesToProcess );

            bool success = false;
            if ( duplicatesExist )
            {
                // Duplicates exist - try again, hopefully things will be quieter this time
                Record.Detail( "Re-attempting ProcessDiscoveredSystem", _DiscoveryCategory, outputToDebug: _Trace );
                success = ProcessDiscoveredSystem( newNodes );
            }
            else
            {
                Record.Detail( "No Duplicate Recorded Addresses seen - processing...", _DiscoveryCategory, outputToDebug: _Trace );
                foreach ( var recordedAddresses in recordedAddressesToProcess )
                {
                    this.ProcessRecordedAddresses( recordedAddresses );
                }

                if ( !this.DiscoveredSystem.UsesCombinedControl )
                {
                    Record.Info( "Aligning discovered cross-buses.", "ModelContruction" );
                    success = LinkNTUs();
                }
                else
                {
                    // CCUs don't need to be linked
                    success = true;
                }
            }

            return success;
        }

        private bool CheckForDuplicateAddresses( List<RecordedAddresses> recordedAddressesToProcess )
        {
            bool duplicatesExist = false;
            Record.Info( $"Checking for duplicate Recorded Addresses", _DiscoveryCategory, outputToDebug: true );

            // Each address should appear in at most TWO cross segments
            var crossBusRecordedAddresses = recordedAddressesToProcess.Where( ( addresses ) =>
                                                                              ( addresses.Parent is NTUMonitorNode ) ||
                                                                              ( addresses.Parent is VCUGateKeeperNode ) ||
                                                                              ( addresses.Parent is CCUControlNode ) );

            var crossBusAddressCounts = new Dictionary<string, int>();

            foreach ( var addresses in crossBusRecordedAddresses )
            {
                foreach ( var address in addresses.Addresses )
                {
                    var nodeAddress = $"{addresses.RetrievalNetwork}.{address.Value}";
                    if ( !crossBusAddressCounts.Keys.Contains( nodeAddress ) )
                    {
                        crossBusAddressCounts[nodeAddress] = 0;
                    }
                    crossBusAddressCounts[nodeAddress]++;
                }
            }

            if ( crossBusAddressCounts.Values.Any( count => count > 1 ) )
            {
                // ERROR saw duplicates! This can occur if a node changes address within 5 seconds of us starting
                // the Recorded Address Retrievals. This is sometimes triggered by the Support Tool claiming
                // an address
                duplicatesExist = true;

                string duplicates = crossBusAddressCounts.Where( ( address, count ) => count > 2 )
                                                         .Select( ( address, count ) => $"{address}({count})" )
                                                         .Aggregate( ( head, tail ) => $"{head},{tail}" );

                Record.Error( $"DUPLICATE RECORDED ADDRESSES. Addresses seen on more than two cross buses: {duplicates}", _DiscoveryCategory, outputToDebug: true );
            }
            // Each address should appear in at most ONE Propulsion-Line
            var propulsionLineRecordedAddresses = recordedAddressesToProcess.Where( ( addresses ) => addresses.Parent is PCUPropulsionLineNode );
            var propulsionLineAddressCounts = new Dictionary<NodeAddress, int>();

            foreach ( var addresses in propulsionLineRecordedAddresses )
            {
                foreach ( var address in addresses.Addresses )
                {
                    var nodeAddress = new NodeAddress( addresses.RetrievalNetwork, (byte)address.Value );
                    if ( !propulsionLineAddressCounts.Keys.Contains( nodeAddress ) )
                    {
                        propulsionLineAddressCounts[nodeAddress] = 0;
                    }
                    propulsionLineAddressCounts[nodeAddress]++;
                }
            }

            if ( propulsionLineAddressCounts.Values.Any( count => count > 1 ) )
            {
                // ERROR saw duplicates! This can occur if a node changes address within 5 seconds of us starting
                // the Recorded Address Retrievals. This is sometimes triggered by the Support Tool claiming
                // an address
                duplicatesExist = true;

                string duplicates = propulsionLineAddressCounts.Where( ( address, count ) => count > 1 )
                                                               .Select( ( address, count ) => $"{address}({count})" )
                                                               .Aggregate( ( head, tail ) => $"{head},{tail}" );

                Record.Error( $"DUPLICATE RECORDED ADDRESSES. Addresses seen on more than Propulsion-Lines: {duplicates}", _DiscoveryCategory, outputToDebug: true );
            }

            return duplicatesExist;
        }

        private void WaitForRecordedAddressRetrievals()
        {
            Stopwatch retrievalTimeout = new Stopwatch();
            retrievalTimeout.Start();
            Record.Detail( "Waiting for RecordedAddresses retrievals to complete", _SystemDiscoveryCategory, outputToDebug: _Trace );

            while ( ( _runningRecordedAddressesRetrievals.Count > 0 ) &&
                    ( retrievalTimeout.ElapsedMilliseconds < _RecordedAddressesRetrievalTimeout ) )
            {
                Thread.Sleep( 100 );
            }
            if ( retrievalTimeout.ElapsedMilliseconds >= _RecordedAddressesRetrievalTimeout )
            {
                Record.Error( "Timed out waiting for RecordedAddresses retrieval to complete", _SystemDiscoveryCategory, outputToDebug: _Trace );
            }
            else
            {
                Record.Detail( "All RecordedAddresses retrievals complete", _SystemDiscoveryCategory, outputToDebug: _Trace );
            }
        }

        private bool WaitForStableAddressAllocation()
        {
            Stopwatch stableAddressTimeout = new Stopwatch();
            Record.Detail( "Waiting for addresses to stabilise", _SystemDiscoveryCategory, outputToDebug: _Trace );
            while ( ( NetworkAccessService.AddressClaimConflictExists ) ||
                    ( ( DateTime.Now - NetworkAccessService.LastAddressClaimedReceivedTime ) <
                       TimeSpan.FromMilliseconds( _MinimumStableAddressesTime ) ) )
            {
                if ( stableAddressTimeout.ElapsedMilliseconds < _StableAddressTimeout )
                {
                    Thread.Sleep( 100 );
                }
                else
                {
                    // Give up
                    Record.Error( "Timed out waiting for stable address allocation", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    return false;
                }
            }

            Record.Detail( "Address allocation stable", _SystemDiscoveryCategory, outputToDebug: _Trace );
            return true;
        }

        private bool LinkNTUs()
        {
            IEnumerable<DiscoveredUnit> visibleVCUs = this.DiscoveredSystem.RingBus.VCUs.Items.Where( unit => unit.IsVisibleOnNetwork );

            if ( visibleVCUs.Count() != 2 )
            {
                // Not enough or too many VCUs. Do nothing.
                Record.Error( $"Found {visibleVCUs.Count()} VCUs in the system! Won't attempt to pair NTUs unless there are exactly two VCUs in the system.",
                              _ModelConstructionCategory, "Both" );
                return false;
            }

            // Loop over all pairs of NTUs, and identify any that have cross buses with the same units attached
            var toPairA = new List<DiscoveredNTU>();
            var toPairB = new List<DiscoveredNTU>();
            foreach ( var unitA in ( visibleVCUs.ElementAt( 0 ) as DiscoveredVCU ).ExtensionBus.NTUs.Items )
            {
                var ntuA = unitA as DiscoveredNTU;
                foreach ( var unitB in ( visibleVCUs.ElementAt( 1 ) as DiscoveredVCU ).ExtensionBus.NTUs.Items )
                {
                    var ntuB = unitB as DiscoveredNTU;

                    // Do these two cross buses share enough units to be considered the same?
                    Record.Detail( $"Checking match between NTUs {ntuA.UnitGUID}<->{ntuB.UnitGUID}", _ModelConstructionCategory, "Both" );

                    if ( CrossBusesMatch( ntuA.CrossBus, ntuB.CrossBus ) )
                    {
                        toPairA.Add( ntuA );
                        toPairB.Add( ntuB );
                    }
                }
            }

            // Check for any NTUs duplicated in toPairA
            for ( var i = 0; i < toPairA.Count; i++ )
            {
                for ( var j = i + 1; j < toPairA.Count; j++ )
                {
                    if ( toPairA[i] == toPairA[j] )
                    {
                        Record.Error( $"Attempting to pair the same NTU in two pairs: {toPairA[i].UnitGUID}<->{toPairB[i].UnitGUID} and " +
                                      $"{toPairA[j].UnitGUID}<->{toPairB[j].UnitGUID}",
                                      _ModelConstructionCategory, "Both" );

                        if ( ( !toPairA[i].IsVisibleOnNetwork ) || ( !toPairB[i].IsVisibleOnNetwork ) )
                        {
                            // First pairing contains an invisible NTU - dump
                            toPairA.RemoveAt( i );
                            toPairB.RemoveAt( i );
                            i--;
                        }
                        else
                        {
                            // Remove the second pairing (it may or may not have an invisible pairing),
                            // but we have to pick one
                            toPairA.RemoveAt( j );
                            toPairB.RemoveAt( j );
                            j--;
                        }
                    }
                }
            }

            // Check for any NTUs duplicated in toPairB
            for ( var i = 0; i < toPairB.Count; i++ )
            {
                for ( var j = i + 1; j < toPairB.Count; j++ )
                {
                    if ( toPairB[i] == toPairB[j] )
                    {
                        Record.Error( $"Attempting to pair the same NTU in two pairs: {toPairA[i].UnitGUID}<->{toPairB[i].UnitGUID} and " +
                                      $"{toPairA[j].UnitGUID}<->{toPairB[j].UnitGUID}",
                                      _ModelConstructionCategory, "Both" );

                        if ( ( !toPairA[i].IsVisibleOnNetwork ) || ( !toPairB[i].IsVisibleOnNetwork ) )
                        {
                            // First pairing contains an invisible NTU - dump
                            toPairA.RemoveAt( i );
                            toPairB.RemoveAt( i );
                            i--;
                        }
                        else
                        {
                            // Remove the second pairing (it may or may not have an invisible pairing),
                            // but we have to pick one
                            toPairA.RemoveAt( j );
                            toPairB.RemoveAt( j );
                            j--;
                        }
                    }
                }
            }

            // Do the pairing
            for ( var i = 0; i < toPairA.Count; i++ )
            {
                var busA = toPairA[i].CrossBus;
                var busB = toPairB[i].CrossBus;

                // Check if the cross-bus owned by each NTU is the same.
                // During the initial discovery the cross-buses referenced by each NTU are different
                // and it is necessary to merge the units into cross-bus A and discard cross-bus B.
                // When doing a re-discovery the NTUs reference the same cross-bus so there is no
                // need to manipulate the units. In fact doing so will remove the units from the
                // cross-bus so that it will be empty.
                if ( busA.Identifier != busB.Identifier )
                {
                    // Add any units on B but not A to A, and remove units from B
                    foreach ( var unit in busB.CrossSegment.AllUnits.ToList() )
                    {
                        if ( !busA.CrossSegment.HasUnit( unit ) )
                        {
                            busA.CrossSegment.AddUnit( unit );
                        }
                        busB.RemoveUnit( unit );
                    }
                    // Hook NTU B up to the CrossBus of NTU A
                    toPairB[i].CrossBus = busA;

                    // Bus B is now garbage
                    Record.Detail( $"Linked NTUs by shared cross-bus: {toPairA[i].UnitGUID}<->{toPairB[i].UnitGUID}",
                                   _ModelConstructionCategory, "Both" );
                }
            }

            return true;
        }


        private bool CrossBusesMatch( DiscoveredCrossBus busA, DiscoveredCrossBus busB )
        {
            var busBUnits = busB.CrossSegment.AllUnits;
            var busAUnits = busA.CrossSegment.AllUnits;

            int nShared = busAUnits.Intersect( busBUnits ).Count();
            int nA = busAUnits.Count();
            int nB = busBUnits.Count();
            int nNonShared = nA + nB - 2 * nShared;

            // PENDING - could restrict the maximum non-shared units
            bool match = nShared > 0;

            Record.Detail( $"Matching buses nA={nA}, nB={nB}, nShared={nShared}, nNonShared={nNonShared}, match? {match}",
                           _ModelConstructionCategory, "Both" );

            if ( nShared > 0 && nNonShared > 0 )
            {
                // This is not a situation that should occur ... bug somewhere? ... dump the unit GUIDs to assist our future selves
                var aUnits = string.Join( ", ", busAUnits.Select( u => u.UnitGUID ) );
                Record.Detail( $"Bus A units = {aUnits}", _ModelConstructionCategory );

                var bUnits = string.Join( ", ", busBUnits.Select( u => u.UnitGUID ) );
                Record.Detail( $"Bus B units = {bUnits}", _ModelConstructionCategory );
            }

            return match;
        }

        private void AddNode( UInt32 unitGUID, DiscoveredNode node )
        {
            var key = HJTypes.Convert.ToNodeGUID( unitGUID, node.NodeNumber );

            Record.Detail( $"{key}", _ModelConstructionCategory );

            if ( !this.NodeTable.ContainsKey( key ) )
            {
                this.NodeTable[key] = node;
            }

            node.PropertyChanged += OnNodePropertyChanged;
            Record.Detail( $"NodeList count: {this.NodeTable.Count}", _ModelConstructionCategory );
        }

        // Add a unit to the model, with (currently) unknown bus
        // All units are added in this way apart from VCUs.
        // We will figure out later where they belong in the model
        private void AddUnitWithUnknownBus( DiscoveredUnit unit )
        {
            Record.Detail( $"ADDING Unit {unit.UnitType} {unit.UnitGUID} to UnitsWithUnknownBus", _ModelConstructionCategory );

            this.DiscoveredSystem.UnitsWithUnknownBus.AddUnit( unit );
        }

        // Move a unit to the ring-bus propulsion segment.
        // Will do nothing if it is already there.
        // If the unit is not in units with unknown bus and not already in the propulsion segment
        // will do nothing and record an error
        private void AddUnitToPropulsionSegment( DiscoveredUnit unit )
        {
            if ( this.DiscoveredSystem.RingBus.PropulsionSegment.HasUnit( unit ) )
            {
                // Already there - do nothing
                Record.Detail( $"Unit {unit.UnitType} {unit.UnitGUID} was already in propulsion segment - no action needed.",
                               _ModelConstructionCategory );
            }
            else
            {
                if ( !this.DiscoveredSystem.UnitsWithUnknownBus.Exists( unit.UnitGUID ) )
                {
                    // Unit is not in units with unknown bus, or this segment -
                    // it must have already been added somewhere else.
                    // Refuse to do anything and log an error
                    Record.Error( $"Trying to add {unit.UnitType} {unit.UnitGUID} to propulsion segment but it doesn't exist in UnitsWithUnknownBus",
                                  _ModelConstructionCategory, "None" );
                }
                else
                {
                    Record.Detail( $"ADDING {unit.UnitType} {unit.UnitGUID} to propulsion segment",
                                   _ModelConstructionCategory );

                    this.DiscoveredSystem.RingBus.AddUnit( unit );

                    // Remove from unknown bus, if there
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( unit.UnitGUID ) )
                    {
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( unit.UnitGUID ), out _ );
                    }
                }
            }
        }

        // Add a unit to a cross segment.
        // Will do nothing if it is already there.
        // If the unit is not in units with unknown bus and this move is to the ring bus cross segment,
        // do nothing and record an error.
        // If the unit is not in units with unknown bus and this move is to another cross segment
        // do the add as we expect to see units on two cross segments during discovery, until we have merged the
        // pairs of cross segments
        private void AddUnitToCrossSegment( DiscoveredUnit unit, DiscoveredCrossSegment segment )
        {
            if ( segment.HasUnit( unit ) )
            {
                // Already there - do nothing
                Record.Detail( $"Unit {unit.UnitType} {unit.UnitGUID} was already in the cross segment of bus " +
                               $"{segment.ParentBus.BusType} {segment.ParentBus.Identifier} - no action needed.",
                               _ModelConstructionCategory );
            }
            else
            {
                if ( ( segment == this.DiscoveredSystem.RingBus.CrossSegment ) &&
                     !this.DiscoveredSystem.UnitsWithUnknownBus.Exists( unit.UnitGUID ) )
                {
                    // Trying to add to the ring bus, but this unit isn't in units with unknown bus,
                    // so it must have already been added somewhere else.
                    // Refuse to do anything and log an error
                    Record.Error( $"Trying to add {unit.UnitType} {unit.UnitGUID } to ring cross segment, but it doesn't exist in UnitsWithUnknownBus",
                                  _ModelConstructionCategory, "None" );
                }
                else
                {
                    if ( this.DiscoveredSystem.UnitsWithUnknownBus.Exists( unit.UnitGUID ) )
                    {
                        // Unit was in UnitsWithUnknownBus => remove
                        this.DiscoveredSystem.UnitsWithUnknownBus.TryRemove( CollectionOfDiscoveredUnit.GetKeyFromGuid( unit.UnitGUID ), out unit );
                    }
                    else
                    {
                        // Unit was not in UnitsWithUnknownBus.
                        // We removed all units from all cross segments before starting recorded addresses retrievals and put
                        // them back on UnitsWithUnknownBus, so if they're not in UnitsWithUnknownBus they must already have
                        // been put onto a cross segment.
                        // This happens if the unit is on a cross segment where the NTUs haven't been linked yet
                        // as the cross segment is duplicated, so we need to add the unit to both cross segments in order to
                        // know which cross segments to link.
                    }
                    // Do the add
                    Record.Detail( $"ADDING {unit.UnitType} {unit.UnitGUID} to cross segment of bus {segment.ParentBus.BusType} {segment.ParentBus.Identifier}",
                                   _ModelConstructionCategory );
                    segment.AddUnit( unit );
                }
            }
        }

        private void AddUnitToLookupTable( DiscoveredUnit unit )
        {
            Record.Detail( $"ADDING {unit.UnitType} {unit.UnitGUID } to UnitLookupTable", _ModelConstructionCategory );

            this.UnitTable[unit.UnitGUID] = unit;

            if ( !this.DiscoveredSystem.UnitLookupTable.AddUnit( unit ) )
            {
                Record.Detail( $"FAILED TO ADD {unit.UnitType} {unit.UnitGUID} to UnitLookupTable", _ModelConstructionCategory );
            }

            this.DiscoveredSystem.UnitLookupTable.Dump();

            Record.Detail( $"LookupTable count: {this.DiscoveredSystem.UnitLookupTable.Count}", _ModelConstructionCategory );

        }

        private void MoveAllVisibleUnitsToUnitsWithUnknownBus( DiscoveredCrossSegment crossSegment )
        {
            List<DiscoveredUnit> units = new List<DiscoveredUnit>( crossSegment.DLUs.Items );

            units.AddRange( crossSegment.ACUs.Items );
            units.AddRange( crossSegment.BTCUs.Items );
            units.AddRange( crossSegment.ESIUs.Items );
            units.AddRange( crossSegment.FFCUs.Items );
            units.AddRange( crossSegment.HJUs.Items );
            units.AddRange( crossSegment.HRIUs.Items );
            units.AddRange( crossSegment.HTUs.Items );
            units.AddRange( crossSegment.HWUs.Items );
            units.AddRange( crossSegment.MBUs.Items );
            units.AddRange( crossSegment.MJUs.Items );
            units.AddRange( crossSegment.SMJUs.Items );
            units.AddRange( crossSegment.SDUs.Items );
            units.AddRange( crossSegment.SJUs.Items );
            units.AddRange( crossSegment.XIUs.Items );

            foreach ( var unit in units )
            {
                if ( unit.DiscoveredNodes.Any( node => ( node.VisibleNetworkInterface == null ) ) )
                {
                    // Unit is not visible. Don't remove as we won't see this unit in any recorded addresses
                    // so won't be able to place it correctly, but want to leave it in the last place it was seen.
                }
                else
                {
                    crossSegment.RemoveUnit( unit );
                    this.DiscoveredSystem.UnitsWithUnknownBus.AddUnit( unit );
                }
            }
        }

        private void DiscoverCCULocations()
        {
            Record.Info( $"Attempting to retrieve Propulsion Line Locations from any visible CCU Control Nodes", _DiscoveryCategory, outputToDebug: _Trace );

            bool allLocationsRetrieved = true;

            foreach ( var discoveredCCU in this.DiscoveredSystem.CCUs.Items.OfType<DiscoveredCCU>() )
            {
                List<CCUControlNode> ccuNodes = new List<CCUControlNode>() { discoveredCCU.ControlNodeA, discoveredCCU.ControlNodeB };

                foreach ( var discoveredCCUControlNode in discoveredCCU.DiscoveredNodes.OfType<CCUControlNode>() )
                {
                    // The node should always be a CCUControlNode in a DiscoveredCCU, or we've done something wrong
                    if ( this.RetrieveCCULocationWithRetries( discoveredCCUControlNode ) )
                    {
                        Record.Info( $"Retrieved UnitContext for CCU {discoveredCCUControlNode.UnitGUID.ValueText}:{discoveredCCUControlNode.NodeNumber.Value}", _DiscoveryCategory, outputToDebug: _Trace );
                    }
                    else
                    {
                        Record.Error( $"Unable to retrieve UnitContext for CCU {discoveredCCUControlNode.UnitGUID.ValueText}:{discoveredCCUControlNode.NodeNumber.Value}", _DiscoveryCategory, outputToDebug: _Trace );
                        allLocationsRetrieved = false;
                    }
                }
            }

            Record.Info( $"CCU Control Nodes Propulsion Line Locations Retrieved successfully: {allLocationsRetrieved}", _DiscoveryCategory, outputToDebug: _Trace );
            _ccuLocationsDiscovered = allLocationsRetrieved;
        }

        private bool RetrieveCCULocationWithRetries( CCUControlNode discoveredCCUControlNode, uint retries = _DefaultCCULocationRetrievalRetries )
        {
            bool success = false;

            for ( uint retrievalAttempts = 0; retrievalAttempts < retries; retrievalAttempts++ )
            {
                Record.Info( $"Retrieving UnitContext for CCU {discoveredCCUControlNode.UnitGUID.ValueText}:{discoveredCCUControlNode.NodeNumber.Value}", _DiscoveryCategory, outputToDebug: _Trace );

                var addressToRequest = discoveredCCUControlNode.VisibleNetworkInterface?.CurrentAddress;

                if ( addressToRequest != null )
                {
                    var systemContext = discoveredCCUControlNode.UnitSystemContext;

                    var result = NetworkAccessService.Retrieve( systemContext, addressToRequest, null, blockCaller: true, priority: NetworkOperationQueue.HighestPriority );

                    if ( result == PGNBasedOperationResult.Successful )
                    {
                        success = true;
                        Record.Info( $"Retrieved UnitContext for CCU {discoveredCCUControlNode.UnitGUID.ValueText}:{discoveredCCUControlNode.NodeNumber}", _DiscoveryCategory, outputToDebug: _Trace );
                        break;
                    }
                }
                else
                {
                    Record.Error( $"No Visible network interface to retrieve UnitContext for CCU {discoveredCCUControlNode.UnitGUID}:{discoveredCCUControlNode.NodeNumber}", _DiscoveryCategory );
                }

                Thread.Sleep( _CCULocationRetrievalFailureSleepInMilliseconds );

                if ( !this.IsActive )
                {
                    Record.Info( $"InActive: Stopped retrieving UnitContext for CCU {discoveredCCUControlNode.UnitGUID.ValueText}:{discoveredCCUControlNode.NodeNumber.Value}", _DiscoveryCategory, outputToDebug: _Trace );
                    // Made inactive - give up
                    retrievalAttempts = retries;
                }
            }

            return success;
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void HandleHeartbeatReceived( object sender, HeartbeatReceivedEventArgs heartbeatArgs )
        {
            if ( ( heartbeatArgs != null ) && ( this.IsActive ) )
            {
                if ( heartbeatArgs.NodeType == Types.AVX3Types.NodeType.SDUSupport )
                {
                    this.TimeLastSDUSupportNodeWasSeen = DateTime.Now;
                    this.SDUSupportNodeDetectedHandler?.Invoke( this, EventArgs.Empty );
                }
                else if ( heartbeatArgs.NodeType == Types.AVX3Types.NodeType.Support )
                {
                    Record.Error( $"Detected another Support Node connected at {heartbeatArgs.Address}", _SystemDiscoveryCategory, outputToDebug: true );
                    // PENDING - some sort of alert/popup - Interact won't be able to function correctly with two Interacts connected
                    return;
                }
                // else - carry on

                HJTypes.GUID32 nodeID = HJTypes.Convert.ToNodeGUID( heartbeatArgs.UnitGUID, heartbeatArgs.NodeNumber );
                if ( this.NodeTable.ContainsKey( nodeID ) )
                {
                    // Node exists in NodeList. Must be a unit we've seen before.

                    // Does the address match what we expect, and is the node visible at present?
                    var networkInterface = this.NodeTable[nodeID].GetNetworkInterface( heartbeatArgs.Address.Network );
                    if ( ( networkInterface != null ) &&
                         ( networkInterface.CurrentAddress.Address == heartbeatArgs.Address.Address ) &&
                         ( networkInterface.IsVisibleOnNetwork.Value ) )
                    {
                        // Address hasn't changed
                        // No action needed - the node's NetworkInterface will handle the PG
                    }
                    else
                    {
                        // Address has changed, or the node has just become visible again
                        // Count this as a new heartbeat to trigger a new discovery cycle
                        NewHeartbeatSeen();

                        // Action needed - the node's NetworkInterface will NOT handle the PG because
                        // it only handles messages on the OLD address (or not at all if it was invisible).
                        this.UpdateNodeAddress( heartbeatArgs.UnitGUID, heartbeatArgs.NodeNumber, heartbeatArgs.Address );
                    }
                }
                else
                {
                    AVX3Types.UnitType unitType = AVX3Types.Convert.ToUnitType( heartbeatArgs.NodeType );
                    AVX3Types.AppType appType = AVX3Types.Convert.ToAppType( heartbeatArgs.NodeType );

                    if ( !this.UnitTable.ContainsKey( heartbeatArgs.UnitGUID ) )
                    {
                        // New node --> new unit (because we create entries for all expected nodes of a unit when we see the first one)
                        Record.Detail( $"HEARTBEAT from a new unit {heartbeatArgs.Address}: - GUID={heartbeatArgs.UnitGUID}." +
                                       $"{heartbeatArgs.NodeNumber}, UnitType={unitType}, AppType={appType}",
                                       _SystemDiscoveryCategory, heartbeatArgs.Address.Network.ToString() );

                        NewHeartbeatSeen();

                        this.AddUnit( heartbeatArgs.UnitGUID, unitType, heartbeatArgs.NodeNumber, heartbeatArgs.Address );
                    }
                    else
                    {
                        Record.Error( $"HEARTBEAT from a node that does not exist in the NodeTable but has an associated unit {heartbeatArgs.Address} " +
                                      $"in the UnitTable: - GUID={heartbeatArgs.UnitGUID}.{heartbeatArgs.NodeNumber}, UnitType={unitType}, AppType={appType}",
                                      _SystemDiscoveryCategory, heartbeatArgs.Address.Network.ToString() );
                    }

                    this.UpdateNodeAddress( heartbeatArgs.UnitGUID, heartbeatArgs.NodeNumber, heartbeatArgs.Address );
                }

            }
        }

        private void HandleRecordedAddressesRetrieval( object sender, EventArgs args )
        {

            if (!(sender is RecordedAddresses recordedAddresses))
            {
                return;
            }

            lock ( _runningRecordedAddressesRetrievals )
            {
                _runningRecordedAddressesRetrievals.Remove( recordedAddresses );
            }
            lock ( _completedRecordedAddressesRetrievals )
            {
                // Store the recorded addresses for processing later
                _completedRecordedAddressesRetrievals.Add( recordedAddresses );
            }
        }

        private void HandleRecordedAddressesRetrievalFailure( object sender, EventArgs args )
        {
            var recordedAddresses = sender as RecordedAddresses;
            lock ( _runningRecordedAddressesRetrievals )
            {
                _runningRecordedAddressesRetrievals.Remove( recordedAddresses );
            }
            // No need to record an error here - PGNBasedRetrieval already did
        }

    }
}
