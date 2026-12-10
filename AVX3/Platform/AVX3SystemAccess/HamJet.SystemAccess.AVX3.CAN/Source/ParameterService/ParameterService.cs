using System;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Models.SystemModels.AVX3;
using HamJet.Models.Support;
using HamJet.SystemAccess.AVX3.NetworkAccess;

using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.SystemAccess.AVX3.NetworkDiscovery;

namespace HamJet.SystemAccess.AVX3
{
    public class ParameterService : ObservableModelItem
    {
        private const bool _Trace = true;
        private const string _ApplyParamsLogCategory = "ApplyParams";
        private const string _RetrieveParamsLogCategory = "RetrieveParams";

        private const int _RetrievalCompletionCheckInterval = 200;

        // Wait for 1s before first retrieval
        private const int _InitialRetrievalDelay = 1000;

        // Retrieve every 30s
        private const int _RetrievalPeriod = 30000;

        private readonly LayoutMap _layoutMap;

        // Lock for performing read-modify-write on the following bools
        private readonly Lock _inProgressLock = new();
        private bool _transactionInProgress = false;
        private bool _retrievalInProgress = false;
        private bool _retrievalsPending = false;
        private bool _backgroundRetrievalIsEnabled = false;

        private readonly Timer _backgroundRetrievalTimer;
        private static SystemPackageInfo _targetPackageInfo;

        public static void Initialise( LayoutMap layoutMap, SystemPackageInfo targetPackageInfo )
        {
            _targetPackageInfo = targetPackageInfo;

            new ParameterService( layoutMap );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler ParameterRetrievalCompletedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ParameterService( LayoutMap layoutMap )
        {
            _layoutMap = layoutMap;

            // Initialise our singleton
            Instance = this;

            _backgroundRetrievalTimer = new Timer( ( sender ) => { this.PerformRetrievals(); }, null, Timeout.Infinite, Timeout.Infinite );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public bool TransactionInProgress => _transactionInProgress;

        public static ParameterService Instance { get; private set; }

        public bool UsesPGBasedParameters => _targetPackageInfo?.UsesPGBasedParameters ?? false;

        ////////////////////////////////////////////////////////////////////////
        // Private Data
        ////////////////////////////////////////////////////////////////////////
        private bool UsesLegacyMeasurementsAndNodeRecordParameters => !this.UsesPGBasedParameters;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public bool PerformTransaction( IEnumerable<IPlaceable> candidateParameters = null, bool doRetrieval = true, bool awaitRetrieval = false )
        {
            lock ( _inProgressLock )
            {
                if ( _transactionInProgress )
                {
                    Record.Error( "Transaction failed - another is already in progress", _ApplyParamsLogCategory );
                    // Transaction already in progress ... fail this one
                    return false;
                }
                _transactionInProgress = true;

                 Record.Info( "START TRANSACTION", _ApplyParamsLogCategory );
            }
            this.SignalPropertyChanged( nameof( this.TransactionInProgress ) );

            // By default the transaction has not succeeded
            bool success = false;

            try
            {
                candidateParameters = candidateParameters ?? _layoutMap.SystemLayout.SystemOptions.ParametersList;
                var deliveriesRequired = candidateParameters.SelectMany( p => p.DeliveriesRequired(), ( Parameter, r ) => (Parameter, r.DesignReference, r.NodeNumber) );
                if ( deliveriesRequired.Any() )
                {
                    if ( this.UsesLegacyMeasurementsAndNodeRecordParameters )
                    {
                        // This vessel is running an old package that uses NodeRecords and Measurements - NodeRecords are delivered via Binding

                        // Deliver Measurements
                        success = LegacyMeasurements.DeliverLegacyMeasurements( _layoutMap, deliveriesRequired );

                        if ( success )
                        {
                            Record.Info( "Parameter delivery successful", _ApplyParamsLogCategory );
                        }
                        else
                        {
                            Record.Error( "Parameter delivery failed", _ApplyParamsLogCategory );
                        }
                    }
                    else
                    {
                        var vesselControllerInfo = LiveControlSystemService.DiscoveredSystem.ActiveVesselControlProviderItems;
                        NodeAddress leadingVesselControllerAddress = vesselControllerInfo.VisibleNetworkInterface?.CurrentAddress;

                        if ( ( vesselControllerInfo.ActiveParameterKey?.IsRetrieved != true ) ||
                             ( leadingVesselControllerAddress is null ) )
                        {
                            Alert.Error( "The transaction could not be conducted - Unable to communicate with the VesselController" );
                            success = false;
                        }
                        else
                        {
                            // Select a new ParameterKey (Never 0!)
                            byte pendingParameteKey = (byte)( vesselControllerInfo.ActiveParameterKey.Value + 1 );
                            if ( pendingParameteKey == 0 )
                            {
                                pendingParameteKey = 1;
                            }
                            Debug.WriteLineIf( _Trace, $"Performing transaction pendingParameteKey={pendingParameteKey}" );

                            // Perform the node Deliveries
                            success = ParameterFile.DeliverParameters( _layoutMap, pendingParameteKey, deliveriesRequired );
                            Debug.WriteLineIf( _Trace, $"Transaction deliveries success=={success}" );

                            // Commit the new ParameterKey
                            if ( success )
                            {
                                Record.Info( "Parameter delivery successful", _ApplyParamsLogCategory );

                                success = CommitParameterKey( leadingVesselControllerAddress, pendingParameteKey );

                                if ( success )
                                {
                                    Record.Info( "Parameter changes successfully committed", _ApplyParamsLogCategory );

                                    foreach ( var delivery in deliveriesRequired )
                                    {
                                        delivery.Parameter.ClearRetrieval( delivery.DesignReference, delivery.NodeNumber );
                                    }
                                }
                            }
                            else
                            {
                                Record.Error( "Parameter delivery failed", _ApplyParamsLogCategory );
                            }
                        }
                    }
                }
                else
                {
                    // Nothing to do - consider it a successful transaction
                    Record.Info( "No deliveries required for the transaction", _ApplyParamsLogCategory );

                    doRetrieval = false;
                    success = true;
                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
            }
            finally
            {
                Record.Info( "FINISH TRANSACTION", _ApplyParamsLogCategory );
                lock ( _inProgressLock )
                {
                    _transactionInProgress = false;
                }

                this.SignalPropertyChanged( nameof( this.TransactionInProgress ) );

                if ( success && doRetrieval )
                {
                    Record.Info( "Delivery successful - retrieving", _ApplyParamsLogCategory );

                    // Refresh
                    this.PerformRetrievals();

                    while ( awaitRetrieval && ( _retrievalInProgress || _retrievalsPending ) )
                    {
                        Thread.Sleep( _RetrievalCompletionCheckInterval );
                    }
                }

            }

            return success;
        }

        public void EnableBackgroundRetrievals()
        {
            Record.Info( "Enabling Background Retrieval of Parameters", "ParameterService" );

            if ( !_backgroundRetrievalIsEnabled )
            {
                // Trigger the background retrievals every 30s (with a 1s startup dwell)
                _backgroundRetrievalTimer.Change( _InitialRetrievalDelay, _RetrievalPeriod );
                _backgroundRetrievalIsEnabled = true;
            }
        }

        public void PerformRetrievals()
        {
            if ( !BackgroundRetrievalManager.AllRetrievalIsEnabled || !BackgroundRetrievalManager.LayoutDependentRetrievalIsEnabled )
            {
                Record.Detail( "Background Retrieval is Disabled - skipping Parameter retrieval | " +
                               $"AllRetrievalIsEnabled={BackgroundRetrievalManager.AllRetrievalIsEnabled} | " +
                               $"LayoutDependentRetrievalIsEnabled={BackgroundRetrievalManager.LayoutDependentRetrievalIsEnabled}", _RetrieveParamsLogCategory, outputToDebug: _Trace );
                return;
            }

            lock ( _inProgressLock )
            {
                if ( _retrievalInProgress || _transactionInProgress )
                {
                    Record.Info( $"Performing Retrievals... PENDING : retrievalInProgress={_retrievalInProgress} | " +
                                 $"transactionInProgress={_transactionInProgress}", _RetrieveParamsLogCategory, outputToDebug: _Trace );

                    // Retrievals or a transaction is already running - let them finish, but flag the need to go-again
                    _retrievalsPending = true;
                    return;
                }

                _retrievalInProgress = true;
                _retrievalsPending = false;
            }

            Action retrievalsAction = new Action( () =>
            {
                Record.Info( "Performing Retrievals...", _RetrieveParamsLogCategory, outputToDebug: _Trace );

                var retrievalsRequired = _layoutMap.SystemLayout.SystemOptions.ParametersList.OfType<IPlaceable>()
                                                                .Where( p => !this.ArrayParameterSplitIsRequired( p ) )
                                                                .SelectMany( p => p.RetrievalsRequired(), ( Parameter, r ) => (Parameter, r.DesignReference, r.NodeNumber) );

                // Find any array parameters that need each array element to be split out into to an individual retrieval for
                // legacy systems.
                var arrayParametersToSplit = _layoutMap.SystemLayout.SystemOptions.ParametersList.OfType<ArrayParameter>()
                                                                           .Where( p => this.ArrayParameterSplitIsRequired( p ) );

                // Split any required numeric parameters into individual retrievals for each array element
                foreach ( var arrayParameterToSplit in arrayParametersToSplit  )
                {
                    var proxyRetrievalsRequired = arrayParameterToSplit.Proxies.OfType<IPlaceable>()
                                                                  .SelectMany( p => p.RetrievalsRequired(), ( Parameter, r ) => (Parameter, r.DesignReference, r.NodeNumber) );

                    retrievalsRequired = retrievalsRequired.Concat( proxyRetrievalsRequired );
                }

                int retrievalsStarted = 0;

                foreach ( var retrieval in retrievalsRequired.Where( r => LiveControlSystemService.DiscoveredNodeFrom( r.DesignReference, r.NodeNumber )?.IsVisible == true ) )
                {
                    lock ( _inProgressLock )
                    {
                        if ( _transactionInProgress )
                        {
                            Record.Info( "Suspending Retrievals until the END of the transaction.", _RetrieveParamsLogCategory );

                            // Suspend any retrievals for now, but we'll pick this back up when the transaction finishes ...
                            _retrievalsPending = true;
                            break;
                        }
                    }

                    if ( this.UsesLegacyMeasurementsAndNodeRecordParameters )
                    {
                        // This vessel is running an old package that uses NodeRecords and Measurements
                        // Retrieve Measurements (NodeRecords retrievals are handled by the BackgroundRetrievalManager)
                        if ( LegacyMeasurements.RetrieveLegacyMeasurements( _layoutMap, retrieval.Parameter,
                                                                                        retrieval.DesignReference,
                                                                                        retrieval.NodeNumber ) )
                        {
                            retrievalsStarted++;
                        }
                    }
                    else
                    {
                        if ( ParameterFile.RetrieveParameters( _layoutMap, retrieval.Parameter,
                                                                           retrieval.DesignReference,
                                                                           retrieval.NodeNumber ) )
                        {
                            retrievalsStarted++;
                        }
                    }
                }

                if ( retrievalsStarted == 0 )
                {
                    Record.Info( "No retrievals required.", _RetrieveParamsLogCategory );
                }
                else
                {
                    // A Parameter Retrieval Operation has been completed - there may still be retrievals pending in which case
                    // another Parameter Retrieval Operation will be kicked off.

                    Record.Info( $"A Parameter Retrieval operation has been completed ({retrievalsStarted} retrievals).", _RetrieveParamsLogCategory );

                    this.ParameterRetrievalCompletedHandler?.Invoke( null, EventArgs.Empty );
                }

                lock ( _inProgressLock )
                {
                    _retrievalInProgress = false;
                    if ( _retrievalsPending )
                    {
                        Record.Info( "RE-ENTRANT RETRIEVAL", _RetrieveParamsLogCategory );

                        // We've had a request to perform more retrievals, while we were running the last set ... so we'll go again.
                        // This may look like a nasty re-entrance, but this thread will exit this method before the new
                        // task in this PerformRetrievals() call can take an _inProgressLock lock.
                        this.PerformRetrievals();
                    }
                }
            } );

            // Guidence from Microsoft is to use TaskCreationOptions.LongRunning when the task is
            // likely to take >0.5s
            // PENDING: we should move the retrieval operations to use the async/await
            //          pattern to better utilise the Threadpool
            Task.Factory.StartNew( retrievalsAction, TaskCreationOptions.LongRunning );

        }

        ////////////////////////////////////////////////////////////////////////
        // Private Methods
        ////////////////////////////////////////////////////////////////////////
        private static bool CommitParameterKey( NodeAddress leadingVesselControllerAddress,
                                                byte pendingParameteKey )
        {
            var payloadFields = new PGFieldList()
            {
                new PGValueField( AVX3Protocol.VesselParameterStatus.ActiveParameterKeyMetadata, pendingParameteKey ),
            };

            var result = NetworkAccessService.Deliver( (uint)AVX3Protocol.PGNumber.PGNVesselParameterStatus,
                                                       payloadFields,
                                                       leadingVesselControllerAddress );

            if ( result == PGNBasedOperationResult.Successful )
            {
                Record.Info( $"Parameters Commit, NewParameterKey={pendingParameteKey} VesselControl address={leadingVesselControllerAddress}", _ApplyParamsLogCategory, outputToDebug: _Trace );
            }
            else
            {
                Record.Error( $"{result} Parameters Commit failed. VesselControl address={leadingVesselControllerAddress}", _ApplyParamsLogCategory, outputToDebug: _Trace );
            }
            return ( result == PGNBasedOperationResult.Successful );
        }

        private bool ArrayParameterSplitIsRequired( IPlaceable parameter )
        {
            return ( ( parameter.PGN == AVX3Protocol.PGNumber.PGNAdvancedControlJetThrustEnvelope ) &&
                     ( this.UsesLegacyMeasurementsAndNodeRecordParameters ) );
        }
    }
}

