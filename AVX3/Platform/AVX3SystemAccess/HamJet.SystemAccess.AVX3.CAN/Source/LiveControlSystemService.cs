using System;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.ComponentModel;

using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;
using HamJet.Models.SystemModels.AVX3;
using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.SystemAccess.AVX3.NetworkAccess;
using HamJet.SystemAccess.AVX3.NetworkDiscovery;
using HamJet.SystemAccess.AVX3.SystemDiscovery;

using HJProtocol = HamJet.Protocols.HJProtocol;
using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

namespace HamJet.SystemAccess.AVX3
{
    public class DiscoveredSystemChangedEventArgs : EventArgs
    {
        public DiscoveredSystemChangedEventArgs( List<DiscoveredNode> newlyVisibleNodes )
        {
            this.NewlyVisibleNodes = newlyVisibleNodes;
        }

        public List<DiscoveredNode> NewlyVisibleNodes { get; }
    }

    public class PackageVersionRetrievedEventArgs : EventArgs
    {
        public PackageVersionRetrievedEventArgs( PackageVersion packageVersion )
        {
            this.PackageVersion = packageVersion;
        }

        public PackageVersion PackageVersion { get; }
    }

    public static class LiveControlSystemService
    {
        private static readonly bool _Trace = false;

        private const string _StartCategory = "Start";
        private const string _StopCategory = "Stop";
        private const string _NodeRecordRetrievalCategory = "NodeRecordRetrieval";
        private const int _NodeRecordRetrievalMaxAttempts = 3;
        private const string _SystemDiscoveryCategory = "SystemDiscovery";
        private const string _ClearNonVolatileCategory = "ClearNonVolatile";
        private const string _DiscoveryCategory = "Discovery";

        // PENDING: Currently supporting 2xVCUs or 1/2xCCUs
        private const int _MaxVesselControlProviderCount = 2;

        private static readonly VesselIdentifier[] _vesselIdentifiers = new VesselIdentifier[_MaxVesselControlProviderCount];

        private static readonly SupportNode _stuSupportNode = new SupportNode();
        private static Guid? _vesselIdentifier;
        private static string _vesselName;
        private static string _vesselName0;
        private static string _vesselName1;

        private static SystemDiscoveryManager _systemDiscoveryManager;

        private static bool _threeAxisControlSetIsInControl = false;

        // PENDING: These values need to be reviewed and tweaked
        // - Was found that setting too low can cause a lot of failed retrievals/commands when entering setup and trying to poll axes or shaft speed
        public const int OperationPeriodStopped = 50;
        public const int OperationPeriodNotStopped = 100;

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public static event EventHandler<DiscoveredSystemChangedEventArgs> DiscoveryCycleCompleteHandler;
        public static event EventHandler VisibleNodeCountChangedHandler;
        public static event EventHandler VesselIdentityRetrievedHandler;
        public static event EventHandler NodeIsOverriddenChangedHandler;
        public static event EventHandler NodeIsStoppedChangedHandler;
        public static event EventHandler ControlModeChangedHandler;
        public static event EventHandler NodeRecordRetrievedHandler;
        public static event EventHandler SDUSupportNodeDetectedHandler;
        public static event EventHandler STUSupportNodeStateChangedHandler;
        public static event EventHandler<PackageVersionRetrievedEventArgs> SystemPackageVersionRetrievedHandler;
        public static event EventHandler EnteredStoppedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public static bool AllowNonParticipatingNodes { get; set; } = false;

        public static bool DiscoveryCycleHasCompleted { get; private set; }

        public static bool ServiceIsActive { get; private set; }

        public static Guid? StoredVesselIdentifier
        {
            get
            {
                if ( _vesselIdentifier == null )
                {
                    LiveControlSystemService.UpdateVesselIdentifierState();
                }

                return _vesselIdentifier;
            }
        }

        public static Guid? StoredVesselIdentifier0
        {
            get
            {
                if ( _vesselIdentifiers[0].IsNull )
                {
                    LiveControlSystemService.UpdateVesselIdentifierState();
                }

                return _vesselIdentifiers[0].Value;
            }
        }

        public static Guid? StoredVesselIdentifier1
        {
            get
            {
                if ( _vesselIdentifiers[1].IsNull )
                {
                    LiveControlSystemService.UpdateVesselIdentifierState();
                }

                return _vesselIdentifiers[1].Value;
            }
        }

        public static string StoredVesselName
        {
            get
            {
                if ( _vesselIdentifier == null )
                {
                    LiveControlSystemService.UpdateVesselIdentifierState();
                }

                return _vesselName;
            }
        }

        public static string StoredVesselName0
        {
            get
            {
                if ( _vesselIdentifiers[0].IsNull )
                {
                    LiveControlSystemService.UpdateVesselIdentifierState();
                }

                return _vesselName0;
            }
        }

        public static string StoredVesselName1
        {
            get
            {
                if ( _vesselIdentifiers[1].IsNull )
                {
                    LiveControlSystemService.UpdateVesselIdentifierState();
                }

                return _vesselName1;
            }
        }

        public static VesselIdentifierState VesselIdentifierState { get; private set; }

        public static IEnumerable<decimal> PackageVersions => _systemDiscoveryManager.NodeTable
                                                                                     .Values
                                                                                     .Where( n => n.PackageVersion.IsRetrieved )
                                                                                     .Select( n => n.PackageVersion.AsDecimal() );

        public static bool MismatchedPackageVersions => PackageVersions.Distinct().Count() > 1;

        // Note you should only use this if you've checked MismatchedPackageVersions != true,
        // as if there are mismatches present, this could return any of the values
        public static decimal SystemPackageVersion => PackageVersions.FirstOrDefault();

        public static UInt32 EncodedPackageVersion
        {
            get
            {
                if ( LiveControlSystemService.PackageVersion != null )
                {
                    return (UInt32)( ( (UInt32)LiveControlSystemService.PackageVersion.Set << 20 ) |
                                     ( ( LiveControlSystemService.PackageVersion.Build & 0xFFFF ) << 4 ) |
                                     ( (UInt32)LiveControlSystemService.PackageVersion.Stage & 0x0F ) );
                }
                else
                {
                    return 0;
                }
            }
        }

        public static PackageVersion PackageVersion
        {
            get
            {
                var packageVersion = new PackageVersion();

                if ( _systemDiscoveryManager?.DiscoveredSystem != null )
                {
                    if ( _systemDiscoveryManager.DiscoveredSystem.ActiveVesselControlProviderItems.PackageVersion != null )
                    {
                        var activeVesselControlProviderPackageVersion = _systemDiscoveryManager.DiscoveredSystem.ActiveVesselControlProviderItems.PackageVersion;

                        if ( ( activeVesselControlProviderPackageVersion.Text.Value != PackageVersion.UnknownText ) &&
                             ( activeVesselControlProviderPackageVersion.Text.Value != PackageVersion.UnavailableText ) )
                        {
                            packageVersion = activeVesselControlProviderPackageVersion;
                        }
                        else
                        {
                            // Active vessel controller has unknown or unavailable package version - leave as Unknown
                        }
                    }
                    else
                    {
                        // No active vessel controller - leave as Unknown
                    }
                }
                else
                {
                    // No discovered system - leave as Unknown
                }

                return packageVersion;
            }
        }

        public static bool IsOnline => ServiceIsActive && ( AccessMonitor?.State == SystemAccessState.SystemOnline );

        public static bool IsOffline => !IsOnline;

        public static HJTypes.ControlMode ControlMode
        {
            get
            {
                var controlMode = HJTypes.ControlMode.Invalid;

                if ( ( DiscoveredSystem.ActiveVesselControlProviderItems.ControlMode != null ) &&
                     ( DiscoveredSystem.ActiveVesselControlProviderItems.ControlNodeIsVisible ) )
                {
                    controlMode = DiscoveredSystem.ActiveVesselControlProviderItems.ControlMode.Value;
                }

                return controlMode;
            }
        }

        public static bool IsInAdvancedControlExternalMode => ( ControlMode == HJTypes.ControlMode.AdvancedControlExternal );

        public static bool IsInThreeAxisExternalMode => ( ControlMode == HJTypes.ControlMode.ThreeAxisExternal );

        public static bool HasDroppedOut => ServiceIsActive ? ( AccessMonitor.State == SystemAccessState.SystemDroppedOut ) : true;

        public static bool IsProtected
        {
            get
            {
                Collection<DiscoveredNode> stoppedNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Stopped );
                Collection<DiscoveredNode> overriddenNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Overridden );

                Record.Detail( $"Stopped node count: {stoppedNodes.Count}  Overridden node count: {overriddenNodes.Count}", "Other" );

                return ( ( stoppedNodes.Count == 0 ) && ( overriddenNodes.Count == 0 ) );
            }
        }

        public static bool IsOverridden
        {
            get
            {
                if ( LiveControlSystemService.AllowNonParticipatingNodes )
                {
                    return LiveControlSystemService.IsOverriddenWithNonParticipatingNodes;
                }
                else if ( LiveControlSystemService.VisibleNodeCount > 0 )
                {
                    Collection<DiscoveredNode> notOverriddenNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.NotOverridden );

                    return ( notOverriddenNodes.Count == 0 );
                }
                else
                {
                    return false;
                }
            }
        }

        public static bool IsStopped
        {
            get
            {
                if ( LiveControlSystemService.AllowNonParticipatingNodes )
                {
                    return LiveControlSystemService.IsStoppedWithNonParticipatingNodes;
                }
                if ( LiveControlSystemService.VisibleNodeCount > 0 )
                {
                    Collection<DiscoveredNode> notStoppedNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.NotStopped );

                    return ( notStoppedNodes.Count == 0 );
                }
                else
                {
                    return false;
                }
            }
        }

        public static bool IsOverriddenWithNonParticipatingNodes => IsInModeWithNonParticipatingNodes( LiveControlSystemService.Overridden, LiveControlSystemService.NotOverridden );

        public static bool IsStoppedWithNonParticipatingNodes => IsInModeWithNonParticipatingNodes( LiveControlSystemService.Stopped, LiveControlSystemService.NotStopped );

        public static bool HasNoFunctionalVesselController
        {
            get
            {
                Collection<DiscoveredNode> visibleNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Visible );

                return !visibleNodes.Any( node => ( ( node.Unit.UnitType == Types.AVX3Types.UnitType.VCU ) ||
                                                    ( node.Unit.UnitType == Types.AVX3Types.UnitType.CCU ) ) &&
                                                  ( node.OperatingCondition.Value != OperatingCondition.NonFunctional ) );
            }
        }

        public static bool HasNonParticipatingNodes
        {
            get
            {
                return LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Visible )
                                               .Any( node => ( node.OperatingCondition.Value == OperatingCondition.NonParticipating ) );
            }
        }

        public static bool RequestingStopped => _stuSupportNode.IsStopped;

        public static bool RequestingOverridden => ( _stuSupportNode.IsOverridden || _stuSupportNode.IsStopped );

        public static bool IsBound
        {
            get
            {
                Collection<DiscoveredNode> visibleNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.VisibleBindableNodes );
                Collection<DiscoveredNode> trustedNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Trusted );

                Record.Detail( $"Visible node count: {visibleNodes.Count}", "Binding" );
                Record.Detail( $"Trusted node count: {trustedNodes.Count}", "Binding" );

                return ( ( visibleNodes.Count == trustedNodes.Count ) && ( visibleNodes.Count > 0 ) );
            }
        }

        public static Collection<DiscoveredNode> NotStoppedNodes => LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.NotStopped );

        public static bool VesselLeaderIsStopped
        {
            get
            {
                Collection<DiscoveredNode> visibleNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.VisibleBindableNodes );
                Collection<DiscoveredNode> leaderNodes = new Collection<DiscoveredNode>();

                foreach ( DiscoveredNode node in visibleNodes )
                {
                    if ( node.Unit.UnitType == AVX3Types.UnitType.VCU || node.Unit.UnitType == AVX3Types.UnitType.CCU )
                    {
                        leaderNodes.Add( node );
                    }
                }

                if ( leaderNodes.Count == 0 )
                {
                    return false;
                }
                else
                {
                    foreach ( DiscoveredNode node in leaderNodes )
                    {
                        if ( !node.IsStopped.Value )
                        {
                            return false;
                        }
                    }
                }

                return true;

            }
        }

        public static bool IsPartiallyBound
        {
            get
            {
                Collection<DiscoveredNode> trustedNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Trusted );

                Record.Detail( $"Trusted node count: {trustedNodes.Count}", "Binding" );

                return ( trustedNodes.Count  > 0 );
            }
        }

        public static Int32 VisibleNodeCount => LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Visible ).Count;

        public static Int32 VisibleBindableNodeCount => LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.VisibleBindableNodes ).Count;

        public static Int32 TrustedNodeCount => LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Trusted ).Count;

        public static Int32 RetrievedNodeRecordCount => LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Trusted ).Count( n => n.NodeRecord.NodeRecordData.Value != null );

        public static Collection<DiscoveredNode> UntrustedNodes => LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Untrusted );

        public static bool IsDiscovering => ( ServiceIsActive && ( _systemDiscoveryManager != null ) ) && _systemDiscoveryManager.DiscoveryCycleInProgress;

        public static uint DiscoveryCount => ( ServiceIsActive && ( _systemDiscoveryManager != null ) ) ? _systemDiscoveryManager.DiscoveryCount : 0;

        public static bool STUSupportNodeIsActive => _stuSupportNode.IsActive;

        public static HJTypes.Key32 SystemKey
        {
            get => _stuSupportNode.SystemKey;

            set
            {
                _stuSupportNode.SystemKey = value;
            }
        }

        public static DiscoveredSystem DiscoveredSystem => _systemDiscoveryManager?.DiscoveredSystem;

        public static AccessMonitor AccessMonitor => AccessMonitor.Instance;

        public static bool SDUSupportNodeDetectionBeingHandled { get; set; } = false;

        public static bool ThreeAxisControlSetIsInControl
        {
            get => _threeAxisControlSetIsInControl;

            private set
            {
                if ( _threeAxisControlSetIsInControl != value )
                {
                    _threeAxisControlSetIsInControl = value;
                }
            }
        }

        public static bool InitialNodeRecordRetrievalIsComplete
        {
            get
            {
                Collection<DiscoveredNode> trustedNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Trusted );

                if ( !trustedNodes.Any() )
                {
                    Record.Info( "No Trusted Nodes", _NodeRecordRetrievalCategory );

                    return true;
                }
                else
                {
                    int retrievedNodeRecordCount = DiscoveredSystem.DiscoveredNodes.Where( n => n.NodeRecord.NodeRecordData.Value != null ).Count();

                    Record.Info( $"TrustedNodeCount={trustedNodes.Count()} RetrievedNodeRecordCount={retrievedNodeRecordCount}", _NodeRecordRetrievalCategory );

                    return trustedNodes.All( n => n.NodeRecord.NodeRecordData.Value != null );
                }
            }
        }

        public static DiscoveredNode DiscoveredNodeFrom( DesignReference designReference, uint nodeNumber )
        {
            DiscoveredUnit unit = _systemDiscoveryManager.UnitTable.Values.FirstOrDefault( u => DesignReferenceNumber( u.DesignReference ) == designReference.BaseValue );

            return unit?.DiscoveredNodes.ElementAtOrDefault((int)nodeNumber);
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void Start()
        {
            int taskId = Record.TaskStart( $"Starting Live Control System Service", _StartCategory );

            StopSTUSupportNode();

            AccessMonitor?.Stop();

            VesselIdentifierState = VesselIdentifierState.Null;

            Record.Detail( "Live Control System Service: Initialising Network Access Service", _StartCategory, outputToDebug: _Trace );
            NetworkAccessService.Initialise();

            Record.Detail( "Live Control System Service: Starting Network Access Service", _StartCategory, outputToDebug: _Trace );
            NetworkAccessService.Start( OperationPeriodNotStopped );

            // Need to create SystemDiscoveryManager *after* NetworkAccessService is Initialised

            // Stop any existing discovery before continuing
            if ( _systemDiscoveryManager != null )
            {
                _systemDiscoveryManager.ResetHeartbeatMonitoring();
            }
            else
            {
                Record.Detail( "Live Control System Service: Initialising System Discovery Manager", _StartCategory, outputToDebug: _Trace );
                _systemDiscoveryManager = new SystemDiscoveryManager();
                _systemDiscoveryManager.DiscoveryCycleCompleteHandler += LiveControlSystemService.OnDiscoveryCycleComplete;
                _systemDiscoveryManager.NodePropertyChangedHandler += LiveControlSystemService.OnNodePropertyChanged;
                _systemDiscoveryManager.VesselIdentityRetrievedHandler += LiveControlSystemService.OnVesselIdentityRetrieved;
                _systemDiscoveryManager.SDUSupportNodeDetectedHandler += LiveControlSystemService.OnSDUSupportNodeDetected;
            }

            if ( !LogCaptureService.IsActive )
            {
                Record.Detail( "Live Control System Service: Starting Log Capture Service", _StartCategory, outputToDebug: _Trace );
                LogCaptureService.Start();
            }

            Record.Detail( "Live Control System Service: Initialising Access Monitor", _StartCategory, outputToDebug: _Trace );
            AccessMonitor.AccessStateChangedEventHandler -= OnAccessStateChangedEvent;
            AccessMonitor.AccessStateChangedEventHandler += OnAccessStateChangedEvent;

            Record.Detail( "Live Control System Service: Starting Access Monitor", _StartCategory, outputToDebug: _Trace );
            AccessMonitor.Start();

            ServiceIsActive = true;

            Record.TaskEnd( taskId );
        }

        public static void Stop()
        {
            if ( ServiceIsActive )
            {
                ServiceIsActive = false;

                Record.Detail( "Live Control System Service: Closing access to connected control system", _StopCategory );

                // Stop the Support node first -
                // it might be trying to send on the NetworkAccessService which we're about to stop
                Record.Detail( "Live Control System Service: Stopping Support Node", _StopCategory, outputToDebug: _Trace );
                LiveControlSystemService.StopSTUSupportNode();

                Record.Detail( "Live Control System Service: Stopping Access Monitor", _StopCategory, outputToDebug: _Trace );
                AccessMonitor.AccessStateChangedEventHandler -= OnAccessStateChangedEvent;
                // Stop the AccessMonitor restarting Access
                AccessMonitor.Stop();

                Record.Detail( "Live Control System Service: Stopping Log Capture Service", _StopCategory, outputToDebug: _Trace );
                LogCaptureService.Stop();

                Record.Detail( "Live Control System Service: Stopping Direct Connect Service", _StopCategory, outputToDebug: _Trace );
                DirectConnectService.Stop();

                Record.Detail( "Live Control System Service: Stopping System Discovery Manager", _StopCategory, outputToDebug: _Trace );
                _systemDiscoveryManager.Stop();

                Record.Detail( "Live Control System Service: Stopping Network Access Service", _StopCategory, outputToDebug: _Trace );
                NetworkAccessService.Stop();

                Record.Detail( "Live Control System Service: Access to connected control system stopped", _StopCategory, outputToDebug: _Trace );
            }
        }

        public static void Discover()
        {
            if ( AccessMonitor.State == SystemAccessState.SystemOnline )
            {
                Record.Detail( "Live Control System Service: System is Online - starting Discovery", _StopCategory, outputToDebug: _Trace );
                _systemDiscoveryManager?.Start();
            }
        }

        public static Guid? ConvertToGUID( string identifierString )
        {
            Guid? vesselIdentifier = null;

            if ( identifierString != null )
            {
                try
                {
                    vesselIdentifier = new Guid( identifierString );
                }
                catch ( FormatException exception )
                {
                    Record.Error( "Invalid or empty vessel identifier retrieved - setting to empty", _SystemDiscoveryCategory );
                    Record.Exception( exception );

                    vesselIdentifier = Guid.Empty;
                }
            }
            else
            {
                Record.Detail( "Vessel identifier string is NULL", _SystemDiscoveryCategory );
            }

            return vesselIdentifier;
        }

        //////////////////////////////////////////////////////////////////////////
        // System Operation Routines
        //
        public static bool StartSTUSupportNode()
        {
            bool stuSupportNodeStarted = false;

            if ( !_stuSupportNode.IsActive )
            {
                TimeSpan timeSinceLastSDUSupportNodeSeen = ( DateTime.Now - _systemDiscoveryManager.TimeLastSDUSupportNodeWasSeen );

                if ( timeSinceLastSDUSupportNodeSeen.TotalSeconds > 2 )
                {
                    // Haven't seen an SDU Support node for at least 2 seconds so ok to
                    // start the Support Tool Support node.
                    _stuSupportNode.Start();

                    stuSupportNodeStarted = true;

                    STUSupportNodeStateChangedHandler?.Invoke( _stuSupportNode, EventArgs.Empty );
                }
            }
            else
            {
                _stuSupportNode.Start();
                return true;
            }

            return stuSupportNodeStarted;
        }

        public static void StopSTUSupportNode()
        {
            if ( ServiceIsActive )
            {
                _stuSupportNode.Stop();

                STUSupportNodeStateChangedHandler?.Invoke( _stuSupportNode, EventArgs.Empty );
            }
        }

        public static void AssignSystemCredentialsPGToUse( HamJet.Protocols.AVX3Protocol.PGNumber systemCredentialsPGToUse )
        {
            if ( _stuSupportNode.IsActive )
            {
                _stuSupportNode.SystemCredentialsPGToUse = systemCredentialsPGToUse;
            }
        }

        public static bool EnterOverridden()
        {
            bool success = LiveControlSystemService.EnterState( NotOverridden, SetOverridden, "override", "overridden" );
            System.Diagnostics.Debug.WriteLine( $"EnterOverridden: {success}" );
            return success;
        }

        public static bool EnterStopped()
        {
            bool success = LiveControlSystemService.EnterState( NotStopped, SetStopped, "stop", "stopped" );
            if ( success )
            {
                NetworkOperationService.OperationPeriod = OperationPeriodStopped;

                EnteredStoppedHandler?.Invoke( null, EventArgs.Empty );
            }
            System.Diagnostics.Debug.WriteLine( $"EnterStopped: {success}" );
            return success;
        }


        private static bool EnterState( NodeCheck nodeState, SupportNodeOperation operation, string operationText, string stateText )
        {
            /// Local methods ///
            void HandleNonParticipatingNodes( Collection<DiscoveredNode> failedDiscoveredNodes )
            {
                if ( LiveControlSystemService.AllowNonParticipatingNodes &&
                     failedDiscoveredNodes.All( node => node.OperatingCondition.Value == OperatingCondition.NonParticipating ) )
                {
                    failedDiscoveredNodes.Clear();
                }
            }
            /// /Local methods ///

            bool enterStateOk = false;

            int taskId = Alert.TaskStart( $"Attempting to {operationText} system", "Binding" );

            var failedNodes = LiveControlSystemService.GetNodesThatMatch( NotOverrideable );

            HandleNonParticipatingNodes( failedNodes );

            Record.Detail( $"Not overrideable node count = {failedNodes.Count}", "Binding" );

            if ( failedNodes.Count == 0 )
            {
                operation( _stuSupportNode );

                // Wait for up to 5s for all the nodes to reach new state
                failedNodes = LiveControlSystemService.GetNodesThatMatch( nodeState );
                for ( int i = 0; ( i < 10 ) && ( failedNodes.Count != 0 ); i++ )
                {
                    Thread.Sleep( 500 );
                    failedNodes = LiveControlSystemService.GetNodesThatMatch( nodeState );
                }

                HandleNonParticipatingNodes( failedNodes );

                Record.Detail( $"Not {stateText} node count = { failedNodes.Count}", "Binding" );
            }

            if ( failedNodes.Count == 0 )
            {
                enterStateOk = true;

                Alert.TaskEnd( taskId, TaskResult.Success );
            }
            else
            {
                foreach ( DiscoveredNode node in failedNodes )
                {
                    if ( node is SingleNetworkNode )
                    {
                        LiveControlSystemService.AlertSingleNetworkNodeFailure( node as SingleNetworkNode, stateText );
                    }
                    else if ( node is DualNetworkNode )
                    {
                        LiveControlSystemService.AlertDualNetworkNodeFailure( node as DualNetworkNode, stateText );
                    }
                }

                Alert.Error( $"Some nodes can't be {stateText}" );

                Alert.TaskEnd( taskId, TaskResult.Failure );
            }

            return enterStateOk;
        }


        public static bool ExitStopped()
        {
            bool exitStoppedOk = false;

            _stuSupportNode.IsStopped = false;

            // Wait for up to 5s for all the nodes to reach new state
            for ( int i = 0; ( i < 10 ) && !exitStoppedOk; i++ )
            {
                Thread.Sleep( 500 );
                exitStoppedOk = ( LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Stopped ).Count == 0 );
            }

            if ( exitStoppedOk )
            {
                NetworkOperationService.OperationPeriod = OperationPeriodNotStopped;
            }

            return exitStoppedOk;
        }

        public static bool ExitStoppedAndOverridden()
        {
            bool exitStoppedAndOverriddenOk = false;

            _stuSupportNode.IsStopped = false;
            _stuSupportNode.IsOverridden = false;

            // Wait for up to 5s for all the nodes to reach new state
            for ( int i = 0; ( i < 10 ) && !exitStoppedAndOverriddenOk; i++ )
            {
                exitStoppedAndOverriddenOk = ( ( LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Stopped ).Count == 0 ) &&
                                                ( LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.Overridden ).Count == 0 ) );
                Thread.Sleep( 500 );
            }

            exitStoppedAndOverriddenOk = true;

            if ( exitStoppedAndOverriddenOk )
            {
                NetworkOperationService.OperationPeriod = OperationPeriodNotStopped;
            }

            return exitStoppedAndOverriddenOk;
        }


        public static bool RetrieveNodeRecord( DiscoveredNode node, bool blocking = false, int priority = NetworkOperationQueue.HighestPriority )
        {
            return RetrieveNodeRecord( node, blocking, priority, true );
        }

        private static bool RetrieveNodeRecord( DiscoveredNode node, bool blocking, int priority, bool reportFailure )
        {
            if ( node.Unit.UnitType == Types.AVX3Types.UnitType.HRJU )
            {
                Record.Info( $"Ignoring retrieve node record for HRJU {node.Unit.UnitGUID}.{node.NodeNumber}", _NodeRecordRetrievalCategory );
                return true;
            }

            bool success = false;


            if ( node.VisibleNetworkInterface != null )
            {
                NodeAddress nodeAddress = node.VisibleNetworkInterface.CurrentAddress;

                UInt32 nodeNumber = GetNodeNumber( node );
                Record.Info( $"Attempting to retrieve node record for {node.GetType().Name} {node.Unit.UnitGUID}.{nodeNumber} at {nodeAddress}", _NodeRecordRetrievalCategory );

                var selectionFields = new PGFieldList
                {
                    new PGValueField( AVX3Protocol.NodeRecord.GUIDMetadata,
                                                       (long)node.Unit.UnitGUID,
                                                       node.Unit.UnitGUID.ToString() ),
                    new PGValueField( AVX3Protocol.NodeRecord.NodeNumberMetadata,
                                                       (long)nodeNumber,
                                                       nodeNumber.ToString() )
                };

                // Remove before adding to make sure we only ever add the handler once
                node.NodeRecord.NodeRecordRetrievedHandler -= OnNodeRecordRetrieved;
                node.NodeRecord.NodeRecordRetrievedHandler += OnNodeRecordRetrieved;

                PGNBasedOperationResult result = NetworkAccessService.Retrieve( node.NodeRecord, nodeAddress, selectionFields, blocking, true, priority );

                if ( blocking )
                {
                    if ( result == PGNBasedOperationResult.Successful )
                    {
                        success = true;
                        Record.Info( $"Retrieved node record for {node.Unit.UnitGUID}.{node.NodeNumber}", _NodeRecordRetrievalCategory );
                    }
                    else if ( reportFailure )
                    {
                        Alert.TaskError( $"Unable to retrieve node record for {node.Unit.UnitGUID}.{node.NodeNumber}: {result}" );
                    }
                }
                else
                {
                    if ( ( result == PGNBasedOperationResult.Started ) || ( result == PGNBasedOperationResult.Duplicate ) )
                    {
                        success = true;
                        Record.Info( $"Started retrieval of node record for {node.Unit.UnitGUID}.{node.NodeNumber}", _NodeRecordRetrievalCategory );
                    }
                    else if ( reportFailure )
                    {
                        Alert.TaskError( $"Unable to retrieve node record for {node.Unit.UnitGUID}.{node.NodeNumber}: {result}" );
                    }

                }
            }
            else
            {
                Record.Error( $"Unable to retrieve node record for {node.GetType().Name} {node.Unit.UnitGUID}.{node.NodeNumber}: no Visible Network Interface", _NodeRecordRetrievalCategory );
            }

            return success;
        }

        public static Collection<NodeRecord> RetrieveNodeRecords()
        {
            var retrievingNodeRecordsTaskId = Alert.TaskStart("Recording Node Records", _NodeRecordRetrievalCategory);

            Collection<DiscoveredNode> visibleBindableNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.VisibleBindableNodes );

            var retrievedNodeRecords = new Collection<NodeRecord>();
            double percentComplete = 0.0;
            foreach ( DiscoveredNode visibleBindableNode in visibleBindableNodes )
            {
                bool retrieved = false;
                for ( int attempt = 1; ( attempt <= _NodeRecordRetrievalMaxAttempts ) && !retrieved; attempt++ )
                {
                    retrieved = RetrieveNodeRecord( visibleBindableNode, true, NetworkOperationQueue.HighestPriority, false );

                    if ( !retrieved && ( attempt < _NodeRecordRetrievalMaxAttempts ) )
                    {
                        Record.Info( $"Retrying node record retrieval for {visibleBindableNode.Unit.UnitGUID}.{visibleBindableNode.NodeNumber} " +
                                     $"(attempt {attempt + 1} of {_NodeRecordRetrievalMaxAttempts})",
                                     _NodeRecordRetrievalCategory );
                    }
                }

                if ( retrieved )
                {
                    retrievedNodeRecords.Add( visibleBindableNode.NodeRecord );
                    percentComplete = (retrievedNodeRecords.Count * 100.0) / visibleBindableNodes.Count;
                    Alert.TaskProgressUpdate(percentComplete);
                }
                else
                {
                    Alert.TaskError( $"Unable to retrieve node record for {visibleBindableNode.Unit.UnitGUID}.{visibleBindableNode.NodeNumber} " +
                                     $"after {_NodeRecordRetrievalMaxAttempts} attempts" );
                }
                Record.Info( $"Retrieved {retrievedNodeRecords.Count} node records", _NodeRecordRetrievalCategory );
            }

            foreach ( NodeRecord nodeRecord in retrievedNodeRecords )
            {
                string payload = String.Empty;

                for ( UInt32 i = 0; i < nodeRecord.NodeRecordData.Value.Length; i++ )
                {
                    if ( i == 0 )
                    {
                        payload = $"[{nodeRecord.NodeRecordData.Value[i]:x2}]";
                    }
                    else
                    {
                        payload = $"{payload}[{nodeRecord.NodeRecordData.Value[i]:x2}]";
                    }
                }

                Record.Info( $"{( (DiscoveredNode)nodeRecord.Parent ).Unit.UnitType} " +
                             $"{nodeRecord.UnitGUID}.{nodeRecord.NodeNumber}: DesignReference =" +
                             $"{nodeRecord.NodeRecordData.Value[11]}",
                             _NodeRecordRetrievalCategory );

                Record.Info( $"{( (DiscoveredNode)nodeRecord.Parent ).Unit.UnitType} " +
                             $"{nodeRecord.UnitGUID}.{nodeRecord.NodeNumber}: " +
                             $"Payload = {payload}",
                             _NodeRecordRetrievalCategory );
            }

            Alert.TaskEnd(retrievingNodeRecordsTaskId, percentComplete >= 100.0 ? TaskResult.Success : TaskResult.Failure);

            return retrievedNodeRecords;
        }


        private static UInt32 GetNodeNumber( DiscoveredNode discoveredNode )
        {
            UInt32 nodeNumber = (UInt32)discoveredNode.NodeNumber.BaseValue;

            if ( discoveredNode.NodeNumber.BaseValue == 1 )
            {
                // VCUs and must be able to request Node Records for Node 1
                if ( discoveredNode is VCUGateKeeperNode )
                {
                    // Leave Node Number as 1
                }
                else
                {
                    // All other Control/Console nodes request for Node 0 only as Node 0 and 1 are symmetric
                    nodeNumber = 0;
                }
            }

            return nodeNumber;
        }

        private delegate bool NodeCheck( DiscoveredNode node );

        private delegate void SupportNodeOperation( SupportNode node );

        private static bool Overridden( DiscoveredNode node )
        {
            return node.IsOverridden.Value;
        }

        private static bool Visible( DiscoveredNode node )
        {
            return node.IsVisible;
        }

        private static bool VisibleBindableNodes( DiscoveredNode node )
        {
            return ( node.IsVisible ) &&
                   ( node.Unit.UnitType != Types.AVX3Types.UnitType.HRJU );
        }

        private static bool Trusted( DiscoveredNode node )
        {
            return ( node.SystemKey.Value == _stuSupportNode.SystemKey.Value ) &&
                   ( node.Unit.UnitType != Types.AVX3Types.UnitType.HRJU );
        }

        private static bool Untrusted( DiscoveredNode node )
        {
            return ( node.SystemKey.Value != _stuSupportNode.SystemKey.Value );
        }

        private static bool Stopped( DiscoveredNode node )
        {
            return node.IsStopped.Value;
        }

        private static bool NotOverrideable( DiscoveredNode node )
        {
            return !node.IsOverrideable.Value;
        }

        private static bool NotParticipating( DiscoveredNode node )
        {
            return ( node.OperatingCondition.Value == OperatingCondition.NonParticipating );
        }

        private static bool NotOverridden( DiscoveredNode node )
        {
            return !node.IsOverridden.Value;
        }

        private static void SetOverridden( SupportNode node )
        {
            node.IsOverridden = true;
        }

        private static bool NotStopped( DiscoveredNode node )
        {
            return !node.IsStopped.Value;
        }

        private static void SetStopped( SupportNode node )
        {
            node.IsStopped = true;
        }

        private static void AlertSingleNetworkNodeFailure( SingleNetworkNode singleNetworkNode, string failureText )
        {
            if ( singleNetworkNode != null )
            {
                Alert.Info( $"{singleNetworkNode.Unit.UnitType}" +
                            $"({singleNetworkNode.Unit.UnitGUID}) " +
                            $"node {singleNetworkNode.NodeNumber} " +
                            $"at {singleNetworkNode.NetworkInterface.CurrentAddress} " +
                            $"can't be {failureText}" );
            }
        }

        private static void AlertDualNetworkNodeFailure( DualNetworkNode dualNetworkNode, string failureText )
        {
            if ( dualNetworkNode != null )
            {
                Alert.Info( $"{dualNetworkNode.Unit.UnitType} " +
                            $"({dualNetworkNode.Unit.UnitGUID}) " +
                            $"node {dualNetworkNode.NodeNumber} " +
                            $"at {dualNetworkNode.Network0Interface.CurrentAddress} " +
                            $"and {dualNetworkNode.Network1Interface.CurrentAddress} " +
                            $"can't be {failureText}" );
            }
        }

        private static Collection<DiscoveredNode> GetNodesThatMatch( NodeCheck check )
        {
            var nodes = new Collection<DiscoveredNode>();

            if ( _systemDiscoveryManager != null )
            {
                foreach ( var node in _systemDiscoveryManager.NodeTable.Values )
                {
                    if ( node.VisibleNetworkInterface != null )
                    {
                        if ( check( node ) )
                        {
                            nodes.Add( node );
                        }
                    }
                }
            }

            return nodes;
        }

        // Clear a specific non-volatile directory on all discovered nodes except for the optional excluded node types
        // If a List of Types is not provided or if the Types are not known DiscoveredNode child Types
        // ( ie VCUControlNode, PCUBackupControlNode ), they will be ignored
        public static bool ClearNonVolatileDirectory( Types.AVX3Types.DirectoryID directory, List<Type> excludedNodeTypes = null )
        {

            int taskId = Alert.TaskStart( $"Attempting to erase directory {directory} on all nodes", _ClearNonVolatileCategory );
            var failText = $"Commanded to erase directory {directory}";

            var failedNodes = LiveControlSystemService.GetNodesThatMatch( NotOverridden );

            Record.Detail( $"Not Overridden node count = {failedNodes.Count}", _ClearNonVolatileCategory );

            if ( failedNodes.Count == 0 )
            {
                foreach ( var node in _systemDiscoveryManager?.NodeTable?.Values )
                {
                    // Check if this node is excluded therefore should not be cleared
                    if ( ( excludedNodeTypes == null ) || ( !excludedNodeTypes.Contains( node.GetType() ) ) )
                    {
                        bool success = ClearNonVolatileDirectory( node, directory, "Binding" );

                        if ( !success )
                        {
                            failedNodes.Add( node );
                            if ( node is SingleNetworkNode )
                            {
                                LiveControlSystemService.AlertSingleNetworkNodeFailure( node as SingleNetworkNode, failText );
                            }
                            else if ( node is DualNetworkNode )
                            {
                                LiveControlSystemService.AlertDualNetworkNodeFailure( node as DualNetworkNode, failText );
                            }
                        }
                    }
                }
            }

            return AlertClearNonVolatileTaskCompletionState( taskId, failedNodes.Count, $"Can't erase directory {directory} on some nodes" );
        }

        public static bool ClearNonVolatileDirectory( DiscoveredNode node, HamJet.Types.AVX3Types.DirectoryID directory, string category )
        {
            Record.Detail( $"Clearing directory {directory} on node {node}", category );

            var payloadFields = new PGFieldList
            {
                // PENDING - Need to change from an AVX3Types.NVdirectoryName to a HJTypes.DirectoryID
                new PGValueField( HJProtocol.NVEraseDirectory.DirectoryMetadata, (uint)directory )
            };

            PGNBasedOperationResult result = PGNBasedOperationResult.FailedOther;
            if ( node is SingleNetworkNode )
            {
                var singleNetworkNode = node as SingleNetworkNode;
                if ( singleNetworkNode.NetworkInterface.IsVisibleOnNetwork.Value )
                {
                    result = NetworkAccessService.Deliver( (uint)HJProtocol.PGNumber.PGNNVEraseDirectory, payloadFields,
                                                           singleNetworkNode.NetworkInterface.CurrentAddress );
                }
            }
            else if ( node is DualNetworkNode )
            {
                var dualNetworkNode = node as DualNetworkNode;
                if ( dualNetworkNode.Network0Interface.IsVisibleOnNetwork.Value )
                {
                    result = NetworkAccessService.Deliver( (uint)HJProtocol.PGNumber.PGNNVEraseDirectory,
                                                           payloadFields, dualNetworkNode.Network0Interface.CurrentAddress );
                }

                if ( result != PGNBasedOperationResult.Successful )
                {
                    if ( dualNetworkNode.Network1Interface.IsVisibleOnNetwork.Value )
                    {
                        result = NetworkAccessService.Deliver( (uint)HJProtocol.PGNumber.PGNNVEraseDirectory,
                                                               payloadFields, dualNetworkNode.Network1Interface.CurrentAddress );
                    }
                }

            }
            else
            {
                // Don't know how to handle this type of node
            }

            bool success = true;
            if ( result != PGNBasedOperationResult.Successful )
            {
                success = false;
                Record.Error( $"Failed to clear directory {directory} on node {node}", category );
            }
            else
            {
                Record.Detail( $"Successfully cleared directory {directory} on node {node}", category );
            }
            return success;
        }

        public static void RefreshVesselIdentity( Collection<DiscoveredUnit> discoveredVesselControlProviders = null )
        {
            if ( discoveredVesselControlProviders == null )
            {
                discoveredVesselControlProviders = LiveControlSystemService.GetDiscoveredVesselControlProviders();
            }
            if ( discoveredVesselControlProviders == null )
            {
                Record.Error( "No Discovered Vessel Control Providers", "RefreshVesselIdentity" );
                return;
            }

            foreach ( var discoveredUnit in discoveredVesselControlProviders )
            {
                if ( discoveredUnit is DiscoveredVCU discoveredVCU )
                {
                    if ( discoveredVCU.ControlNode.VisibleNetworkInterface != null )
                    {
                        NetworkAccessService.Retrieve( discoveredVCU.ControlNode.VesselIdentity,
                                                       discoveredVCU.ControlNode.VisibleNetworkInterface.CurrentAddress,
                                                       null, blockCaller: true, maxRetryCount: 3 );
                    }
                }
                else
                {
                    if ( discoveredUnit is DiscoveredCCU discoveredCCU )
                    {
                        if ( discoveredCCU.ControlNodeA.VisibleNetworkInterface != null )
                        {
                            NetworkAccessService.Retrieve( discoveredCCU.ControlNodeA.VesselIdentity,
                                                           discoveredCCU.ControlNodeA.VisibleNetworkInterface.CurrentAddress,
                                                           null, blockCaller: true, maxRetryCount: 3 );
                        }

                        if ( discoveredCCU.ControlNodeB.VisibleNetworkInterface != null )
                        {
                            NetworkAccessService.Retrieve( discoveredCCU.ControlNodeB.VesselIdentity,
                                                           discoveredCCU.ControlNodeB.VisibleNetworkInterface.CurrentAddress,
                                                           null, blockCaller: true, maxRetryCount: 3 );
                        }
                    }
                }
            }

            LiveControlSystemService.UpdateVesselIdentifierState();
        }

        public static IdentityStatus GetIdentityStatus( Guid vesselIdentifier )
        {
            var discoveredSystemStatus = IdentityStatus.Unknown;

            if ( ( LiveControlSystemService.IsOnline ) ||
                 ( LiveControlSystemService.HasDroppedOut ) )
            {
                // System is online or has been online

                if ( ( LiveControlSystemService.VesselIdentifierState == VesselIdentifierState.Blank ) ||
                     ( LiveControlSystemService.VesselIdentifierState == VesselIdentifierState.BlankSingle ) )
                {
                    // The system does not have an identity assigned

                    discoveredSystemStatus = IdentityStatus.Unassigned;
                }
                else
                {
                    // The system has an identity

                    if ( vesselIdentifier == LiveControlSystemService.StoredVesselIdentifier )
                    {
                        // The supplied vessel identity matches the accessed vessel identity.

                        discoveredSystemStatus = IdentityStatus.Matched;
                    }
                    else
                    {
                        // The supplied vessel identity DOES NOT match the accessed vessel identity.

                        discoveredSystemStatus = IdentityStatus.Different;
                    }
                }
            }
            else
            {
                // The identity status remains Unknown
            }

            return discoveredSystemStatus;
        }

        public static void RetrieveVesselControlProviderSoftwarePackageVersion()
        {
            Record.Info( $"Retrieving Software Package Version from the VesselControlProviders", _DiscoveryCategory );

            var discoveredSystem = _systemDiscoveryManager?.DiscoveredSystem;

            // Retrieve vessel controller software package versions as this
            // is used as proxy for the software package version of the whole system.
            if ( discoveredSystem != null )
            {
                // Combined-Control-AVX
                if ( discoveredSystem.UsesCombinedControl )
                {
                    foreach ( DiscoveredCCU discoveredCCU in discoveredSystem.CCUs.Items.OfType<DiscoveredCCU>() )
                    {
                        // If there's no Active node - may as well still try something
                        CCUControlNode targetNode = discoveredCCU.ActiveControlNode ?? discoveredCCU.ControlNodeA;

                        Record.Info( $"RETRIEVING PACKAGE VERSION from CCUControl node: {targetNode.LeadershipState.Value}", _DiscoveryCategory );

                        LiveControlSystemService.RetrieveSoftwarePackageVersion( targetNode );
                    }
                }
                else
                // Distributed-Control-AVX
                {
                    foreach ( DiscoveredVCU discoveredVCU in discoveredSystem.RingBus.VCUs.Items.OfType<DiscoveredVCU>() )
                    {
                        VCUControlNode targetNode = discoveredVCU.ControlNode;

                        Record.Info( $"RETRIEVING PACKAGE VERSION from VCUControl node: {targetNode.LeadershipState.Value}", _DiscoveryCategory );

                        LiveControlSystemService.RetrieveSoftwarePackageVersion( targetNode );
                    }
                }
            }
        }

        private static void RetrieveSoftwarePackageVersion( DualNetworkNode node )
        {
            var networkInterface = node.VisibleNetworkInterface ?? node.Network0Interface;

            Record.Info( $"RETRIEVING PACKAGE VERSION from node {networkInterface.CurrentAddress.Network}.{networkInterface.CurrentAddress.Address}", _DiscoveryCategory );

            _ = NetworkAccessService.Retrieve( node.PackageVersion,
                                               networkInterface.CurrentAddress,
                                               null, priority: 0, maxRetryCount: 3 );
        }

        //////////////////////////////////////////////////////////////////////////
        // Public Control System Model Construction Routines
        //////////////////////////////////////////////////////////////////////////

        public static HJTypes.Key32 GetSystemKey( HJTypes.GUID28 unitGUID, UInt32 nodeNumber )
        {
            HJTypes.Key32 systemKey = (uint)HJTypes.Key32.Values.None;

            var key = HamJet.Types.HJTypes.Convert.ToNodeGUID( unitGUID, nodeNumber );

            if ( _systemDiscoveryManager != null && _systemDiscoveryManager.NodeTable.ContainsKey( key ) )
            {
                systemKey = (UInt32)_systemDiscoveryManager.NodeTable[key].SystemKey.Value;
            }

            return systemKey;
        }

        public static UInt32 GetEncodedPackageVersion( HJTypes.GUID28 unitGUID, UInt32 nodeNumber )
        {
            UInt32 encodedPackageVersion = 0;

            var key = HamJet.Types.HJTypes.Convert.ToNodeGUID( unitGUID, nodeNumber );

            if ( _systemDiscoveryManager != null && _systemDiscoveryManager.NodeTable.ContainsKey( key ) )
            {
                PackageVersion packageVersion = _systemDiscoveryManager.NodeTable[key].PackageVersion;

                if ( packageVersion.IsRetrieved )
                {
                    encodedPackageVersion = (UInt32)( ( (UInt32)packageVersion.Set << 20 ) |
                                                      ( ( packageVersion.Build & 0xFFFF ) << 4 ) |
                                                      ( (UInt32)packageVersion.Stage & 0x0F ) );
                }
            }

            return encodedPackageVersion;
        }

        private static VesselIdentifierState UpdateVesselIdentifierState()
        {
            var discoveredVesselControlProviders = LiveControlSystemService.GetDiscoveredVesselControlProviders();

            for ( int index = 0; index < _MaxVesselControlProviderCount; index++ )
            {
                _vesselIdentifiers[index] = new VesselIdentifier( discoveredVesselControlProviders, index );
            }

            bool usesCombinedControl = ( ( discoveredVesselControlProviders.Count > 0 ) && discoveredVesselControlProviders.ElementAt( 0 ) is DiscoveredCCU );

            LiveControlSystemService.VesselIdentifierState = UnitIndependentUpdateVesselIdentifierState( discoveredVesselControlProviders.Count, usesCombinedControl );

            return LiveControlSystemService.VesselIdentifierState;
        }

        private static VesselIdentifierState UnitIndependentUpdateVesselIdentifierState( int discoveredProviderCount, bool usesCombinedControl )
        {
            VesselIdentifierState vesselIdentifierState = VesselIdentifierState.Null;

            // Single CCU
            if ( ( discoveredProviderCount == 1 ) && usesCombinedControl )
            {
                if ( ( _vesselIdentifiers[0].IsNull ) )
                {
                    // NULL
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.Null;

                    _vesselIdentifier = null;
                    _vesselName = String.Empty;
                }
                else if ( ( _vesselIdentifiers[0].IsBlank ) )
                {
                    // BLANK
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.Blank;

                    _vesselIdentifier = Guid.Empty;
                    _vesselName = "Blank";
                    _vesselName0 = "Blank";
                }
                else if ( !_vesselIdentifiers[0].IsBlank )
                {
                    // SET
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is SET: {_vesselIdentifiers[0].Value}", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.AssignedAndMatched;

                    _vesselIdentifier = _vesselIdentifiers[0].Value;
                    _vesselName = _vesselName0;
                }
            }
            // Two CCUs / One or two VCUs
            else if ( discoveredProviderCount > 0 )
            {
                if ( ( _vesselIdentifiers[0].IsNull ) && ( _vesselIdentifiers[1].IsNull ) )
                {
                    // NULL | NULL
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.Null;

                    _vesselIdentifier = null;
                    _vesselName = String.Empty;
                }
                else if ( ( _vesselIdentifiers[0].IsNull ) && ( _vesselIdentifiers[1].IsBlank ) )
                {
                    // NULL | BLANK
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.BlankSingle;

                    _vesselIdentifier = Guid.Empty;
                    _vesselName = "Blank";
                    _vesselName1 = "Blank";
                }
                else if ( ( _vesselIdentifiers[0].IsNull ) && ( !_vesselIdentifiers[1].IsBlank ) )
                {
                    // NULL | SET
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is SET: {_vesselIdentifiers[1].Value}", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.AssignedSingle;

                    _vesselIdentifier = _vesselIdentifiers[1].Value;
                    _vesselName = _vesselName1;
                }
                else if ( ( _vesselIdentifiers[0].IsBlank ) && ( _vesselIdentifiers[1].IsNull ) )
                {
                    // BLANK   | NULL
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.BlankSingle;

                    _vesselIdentifier = Guid.Empty;
                    _vesselName = "Blank";
                    _vesselName0 = "Blank";
                }
                else if ( ( _vesselIdentifiers[0].IsBlank ) && ( _vesselIdentifiers[1].IsBlank ) )
                {
                    // BLANK   | BLANK
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.Blank;

                    _vesselIdentifier = Guid.Empty;
                    _vesselName = "Blank";
                    _vesselName0 = "Blank";
                    _vesselName1 = "Blank";
                }
                else if ( ( _vesselIdentifiers[0].IsBlank ) && ( !_vesselIdentifiers[1].IsBlank ) )
                {
                    // BLANK   | SET
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is SET: {_vesselIdentifiers[1].Value}", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.AssignedAndMismatched;

                    _vesselIdentifier = _vesselIdentifiers[1].Value;
                    _vesselName = _vesselName1;
                    _vesselName0 = "Blank";
                }
                else if ( ( !_vesselIdentifiers[0].IsBlank ) && ( _vesselIdentifiers[1].IsNull ) )
                {
                    // SET     | NULL
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is SET: {_vesselIdentifiers[0].Value}", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is NULL", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.AssignedSingle;

                    _vesselIdentifier = _vesselIdentifiers[0].Value;
                    _vesselName = _vesselName0;
                }
                else if ( ( !_vesselIdentifiers[0].IsBlank ) && ( _vesselIdentifiers[1].IsBlank ) )
                {
                    // SET     | BLANK
                    Record.Detail( $"{_vesselIdentifiers[0].ProviderType} 0 - Vessel Identifier is SET: {_vesselIdentifiers[0].Value}", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    Record.Detail( $"{_vesselIdentifiers[1].ProviderType} 1 - Vessel Identifier is BLANK", _SystemDiscoveryCategory, outputToDebug: _Trace );

                    vesselIdentifierState = VesselIdentifierState.AssignedAndMismatched;

                    _vesselIdentifier = _vesselIdentifiers[0].Value;
                    _vesselName = _vesselName0;
                    _vesselName1 = "Blank";
                }
                else if ( ( !_vesselIdentifiers[0].IsBlank ) && ( !_vesselIdentifiers[1].IsBlank ) )
                {
                    // SET     | SET
                    if ( _vesselIdentifiers[0].Value == _vesselIdentifiers[1].Value )
                    {
                        // Match

                        vesselIdentifierState = VesselIdentifierState.AssignedAndMatched;

                        _vesselIdentifier = _vesselIdentifiers[0].Value;
                        _vesselName = _vesselName0;

                        Record.Detail( $"Vessel identifier is {_vesselIdentifier}", _SystemDiscoveryCategory, outputToDebug: _Trace );
                    }
                    else
                    {
                        // Mismatch

                        vesselIdentifierState = VesselIdentifierState.AssignedAndMismatched;

                        _vesselIdentifier = null;
                        _vesselName = String.Empty;
                    }
                }
            }

            return vesselIdentifierState;
        }

        private static bool AlertClearNonVolatileTaskCompletionState( int taskId, int failedNodesCount, string errorMessage )
        {
            bool allErasedOK = false;
            if ( failedNodesCount != 0 )
            {
                Alert.Error( errorMessage );
                Alert.TaskEnd( taskId, TaskResult.Failure );
            }
            else
            {
                allErasedOK = true;
                Alert.TaskEnd( taskId, TaskResult.Success );
            }

            return allErasedOK;
        }

        private static int DesignReferenceNumber( string designReference )
        {
            int designReferenceNumber = -1;

            if ( designReference != null )
            {
                string[] designReferenceElements = designReference.Split( '_' );

                if ( designReferenceElements.Length > 1 )
                {
                    if ( int.TryParse( designReferenceElements[1], out int parsedValue ) )
                    {
                        designReferenceNumber = parsedValue;
                    }
                }
            }

            return designReferenceNumber;
        }

        //////////////////////////////////////////////////////////////////////////
        // SDU Client Service Routines
        //////////////////////////////////////////////////////////////////////////


        public static void StartSystemLogCapture( string sduIdentifier, string systemLogRecorderPath, SystemLogFileSummary systemLogFileSummary, bool isHighPriority = false )
        {
            LogCaptureService.StartCapture( sduIdentifier, systemLogRecorderPath, systemLogFileSummary, isHighPriority );
        }

        public static void CancelSystemLogFileCapture( string sduIdentifier, string systemLogRecorderPath, SystemLogFileSummary systemLogFileSummary )
        {
            LogCaptureService.CancelCapture( sduIdentifier, systemLogRecorderPath, systemLogFileSummary );
        }



        private static void ClearDisplayNodeSoftwareVersionRetrievalFlags()
        {
            if ( ServiceIsActive )
            {
                foreach ( DiscoveredSDU sdu in _systemDiscoveryManager?.DiscoveredSystem?.UnitLookupTable?.Items.OfType<DiscoveredSDU>() )
                {
                    sdu.DisplayNode.SoftwareVersion.ClearRetrievalFlag();
                    sdu.DisplayNode.PackageVersion.ClearRetrievalFlag();
                }
            }
        }

        private static bool IsInModeWithNonParticipatingNodes( NodeCheck mode, NodeCheck notMode )
        {
            if ( LiveControlSystemService.VisibleNodeCount > 0 )
            {
                Collection<DiscoveredNode> notInModeNodes = LiveControlSystemService.GetNodesThatMatch( notMode );
                Collection<DiscoveredNode> inModeNodes = LiveControlSystemService.GetNodesThatMatch( mode );
                Collection<DiscoveredNode> notParticipatingNodes = LiveControlSystemService.GetNodesThatMatch( LiveControlSystemService.NotParticipating );

                // All of the Not-In-Mode nodes should also be Not-Participating
                var unexpectedNotInModeNodesPresent = notInModeNodes.Except( notParticipatingNodes ).Any();

                return ( inModeNodes.Any() && !unexpectedNotInModeNodesPresent );
            }
            else
            {
                return false;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Discovered System Helpers
        ////////////////////////////////////////////////////////////////////////

        private static Collection<DiscoveredUnit> GetDiscoveredVesselControlProviders()
        {
            var discoveredVesselControProviders = new Collection<DiscoveredUnit>();

            if ( DiscoveredSystem != null )
            {
                if ( DiscoveredSystem.UsesCombinedControl )
                {
                    foreach ( var discoveredCCU in DiscoveredSystem.CCUs.Items )
                    {
                        discoveredVesselControProviders.Add( discoveredCCU as DiscoveredCCU );
                    }
                }
                else
                {
                    if ( _systemDiscoveryManager.DiscoveredSystem.RingBus.VCUs.Count > 0 )
                    {
                        discoveredVesselControProviders.Add( DiscoveredSystem.RingBus.VCUs.Items.ElementAt( 0 ) as DiscoveredVCU );
                    }

                    if ( _systemDiscoveryManager.DiscoveredSystem.RingBus.VCUs.Count > 1 )
                    {
                        discoveredVesselControProviders.Add( DiscoveredSystem.RingBus.VCUs.Items.ElementAt( 1 ) as DiscoveredVCU );
                    }
                }
            }

            return discoveredVesselControProviders;
        }


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private static void OnAccessStateChangedEvent( object sender, EventArgs eventArgs )
        {
            if ( AccessMonitor.State == SystemAccessState.SystemOnline )
            {
                ClearDisplayNodeSoftwareVersionRetrievalFlags();

                Record.Detail( "Live Control System Service: Starting System Discovery Manager", _StartCategory, outputToDebug: _Trace );
                _systemDiscoveryManager?.Start();
            }
            else
            {
                _systemDiscoveryManager?.Stop();
            }
        }

        private static void OnDiscoveryCycleComplete( object sender, DiscoveredSystemChangedEventArgs args )
        {
            // Start the Support when we've actually detected a connection to stop the Support node spamming Sends to the aether
            Record.Detail( "Live Control System Service: Starting Support Node", _StartCategory, outputToDebug: _Trace );
            LiveControlSystemService.StartSTUSupportNode();

            if ( sender is SystemDiscoveryManager discoveryManager )
            {
                Record.Detail( "***SYSTEM DISCOVERY CYCLE COMPLETE****", _SystemDiscoveryCategory );
                Record.Detail( $"Layout id = {_systemDiscoveryManager?.DiscoveredSystem?.StoredLayoutIdentifier}", _SystemDiscoveryCategory );

                if ( DiscoveredSystem.ActiveVesselControlProviderItems.SystemKey != null )
                {
                    LiveControlSystemService.SystemKey = (uint)DiscoveredSystem.ActiveVesselControlProviderItems.SystemKey.Value;

                    Record.Info( $"Setting Support Node SystemKey to {LiveControlSystemService.SystemKey}", "LiveControlSystemService" );

                    // Subscribe to future SystemKey changes
                    // PENDING - need to switch this when the ActiveVCU changes, which we don't monitor at the moment
                    //DiscoveredSystem.ActiveVCU.ControlNode.SystemKey.PropertyChanged += OnActiveVCUSystemKeyChanged;
                }

                foreach ( DiscoveredVCU discoveredVCU in DiscoveredSystem.RingBus.VCUs.Items.OfType<DiscoveredVCU>() )
                {
                    discoveredVCU.ControlNode.PackageVersion.RetrievalSucceededHandler -= OnVesselControlProviderPackageVersionRetrieved;
                    discoveredVCU.ControlNode.PackageVersion.RetrievalSucceededHandler += OnVesselControlProviderPackageVersionRetrieved;

                    discoveredVCU.ControlNode.PropertyChanged -= OnVesselControlProviderPropertyChanged;
                    discoveredVCU.ControlNode.PropertyChanged += OnVesselControlProviderPropertyChanged;
                }

                foreach ( DiscoveredCCU discoveredCCU in DiscoveredSystem.CCUs.Items.OfType<DiscoveredCCU>() )
                {
                    discoveredCCU.ControlNodeA.PackageVersion.RetrievalSucceededHandler -= OnVesselControlProviderPackageVersionRetrieved;
                    discoveredCCU.ControlNodeA.PackageVersion.RetrievalSucceededHandler += OnVesselControlProviderPackageVersionRetrieved;

                    discoveredCCU.ControlNodeB.PackageVersion.RetrievalSucceededHandler -= OnVesselControlProviderPackageVersionRetrieved;
                    discoveredCCU.ControlNodeB.PackageVersion.RetrievalSucceededHandler += OnVesselControlProviderPackageVersionRetrieved;

                    discoveredCCU.ControlNodeA.PropertyChanged -= OnVesselControlProviderPropertyChanged;
                    discoveredCCU.ControlNodeA.PropertyChanged += OnVesselControlProviderPropertyChanged;

                    discoveredCCU.ControlNodeB.PropertyChanged -= OnVesselControlProviderPropertyChanged;
                    discoveredCCU.ControlNodeB.PropertyChanged += OnVesselControlProviderPropertyChanged;
                }

                DiscoveryCycleHasCompleted = true;
                LiveControlSystemService.DiscoveryCycleCompleteHandler?.Invoke( null, args );

                // Retrieve the Software Package Version from the VesselControl Provider nodes
                LiveControlSystemService.RetrieveVesselControlProviderSoftwarePackageVersion();

                // Update the Vessel Identity
                Task.Run( () => LiveControlSystemService.UpdateVesselIdentifierState() );

                // Start background retrieval for nodes that became visible this discovery cycle
                // Note that if a node goes invisible then comes back again this will trigger node data retrieval again.
                // This is OK because stuff might have changed while it was unplugged.
                BackgroundRetrievalManager.BeginLayoutDependentNodeDataRetrieval( args.NewlyVisibleNodes );
                BackgroundRetrievalManager.BeginLayoutIndependentNodeDataRetrieval( args.NewlyVisibleNodes );
            }
        }

        public static void OnNodePropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            if ( args.PropertyName == nameof( DiscoveredNode.IsVisible ) )
            {
                LiveControlSystemService.VisibleNodeCountChangedHandler?.Invoke( null, EventArgs.Empty );
            }
            else if ( args.PropertyName == nameof( DiscoveredNode.IsOverridden ) )
            {
                LiveControlSystemService.NodeIsOverriddenChangedHandler?.Invoke( null, EventArgs.Empty );
            }
            else if ( args.PropertyName == nameof( DiscoveredNode.IsStopped ) )
            {
                LiveControlSystemService.NodeIsStoppedChangedHandler?.Invoke( null, EventArgs.Empty );
            }
            else if ( args.PropertyName == nameof( VCUControlNode.ControlMode ) )
            {
                LiveControlSystemService.ControlModeChangedHandler?.Invoke( null, EventArgs.Empty );
            }
            else if ( args.PropertyName == nameof( CCUControlNode.ControlMode ) )
            {
                LiveControlSystemService.ControlModeChangedHandler?.Invoke( null, EventArgs.Empty );
            }
            else
            {
                // Do nothing
            }
        }

        public static void OnVesselIdentityRetrieved( object sender, EventArgs args )
        {
            LiveControlSystemService.UpdateVesselIdentifierState();

            LiveControlSystemService.VesselIdentityRetrievedHandler?.Invoke( null, EventArgs.Empty );
        }

        private static void OnNodeRecordRetrieved( object sender, EventArgs e )
        {
            NodeRecordRetrievedHandler?.Invoke( sender, e );
        }

        private static void OnSDUSupportNodeDetected( object sender, EventArgs e )
        {
            if ( !SDUSupportNodeDetectionBeingHandled )
            {
                SDUSupportNodeDetectedHandler?.Invoke( sender, e );
            }
        }

        private static void OnVesselControlProviderPackageVersionRetrieved( object sender, EventArgs e )
        {
            if ( sender is PackageVersion packageVersion )
            {
                var packageArgs = new PackageVersionRetrievedEventArgs( packageVersion );

                if ( packageVersion.Parent is VCUControlNode discoveredVCUControlNode )
                {
                    if ( discoveredVCUControlNode.LeadershipState.Value == Types.AVX3Types.LeadershipState.Active )
                    {
                        Record.Info( $"Received a PackageVersion from an Active VCUControl node", _DiscoveryCategory );

                        // We have retrieved the package version for the Active VCU Control node which defines the
                        // system package version.
                        // Signal anything that is interested in the fact that we now know the system package version.
                        SystemPackageVersionRetrievedHandler?.Invoke( discoveredVCUControlNode, packageArgs );
                    }
                    else
                    {
                        Record.Info( $"Received a PackageVersion from a non-Active VCUControl node: {discoveredVCUControlNode.LeadershipState.Value}", _DiscoveryCategory );
                    }
                }
                else if ( packageVersion.Parent is CCUControlNode discoveredCCUControlNode )
                {
                    if ( discoveredCCUControlNode.LeadershipState.Value == Types.AVX3Types.LeadershipState.Active )
                    {
                        Record.Info( $"Received a PackageVersion from an Active CCUControl node", _DiscoveryCategory );

                        // We have retrieved the package version for the Active CCU Control node which defines the
                        // system package version.
                        // Signal anything that is interested in the fact that we now know the system package version.
                        SystemPackageVersionRetrievedHandler?.Invoke( discoveredCCUControlNode, packageArgs );
                    }
                    else
                    {
                        Record.Info( $"Received a PackageVersion from a non-Active CCUControl node: {discoveredCCUControlNode.LeadershipState.Value}", _DiscoveryCategory );
                    }
                }
                else
                {
                    // Should only be receiving this from Vessel Control providers
                    Record.Info( $"Received a PackageVersion from an unhandled node type {packageVersion.Parent.GetType().FullName}", _DiscoveryCategory );
                }
            }
        }

        private static void OnVesselControlProviderPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == "InControlSetType" )
            {
                if ( sender is VCUControlNode vcuControlNode )
                {
                    LiveControlSystemService.ThreeAxisControlSetIsInControl = ( vcuControlNode.InControlSetType.Value == ControlSetType.ThreeAxis );
                }
                else if ( sender is CCUControlNode ccuControlNode )
                {
                    LiveControlSystemService.ThreeAxisControlSetIsInControl = ( ccuControlNode.InControlSetType.Value == ControlSetType.ThreeAxis );
                }
                else
                {
                    // Should only be receiving this from Vessel Controlling nodes
                    Record.Info( "Received an InControlSetType from an unhandled Node type", "LiveControlSystemService" );
                }
            }
        }
    }
}