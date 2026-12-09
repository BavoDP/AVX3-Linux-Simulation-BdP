using System;
using System.Linq;
using System.Threading;
using System.Collections.Concurrent;

using HamJet.Protocols.ISO11783Protocol;
using HamJet.Protocols.BaseProtocol;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;


namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class NetworkOperationService
    {
        private static bool _active = false;
        private static readonly bool _Trace = false;

        // Operation stores
        private static PGNBasedRetrievalsStore _activeRetrievals;
        private static NetworkOperationQueue _networkOperationQueue = new NetworkOperationQueue();
        private static ConcurrentQueue<RetrievalOperation> _obsoleteRetrievals;
        private static AutoResetEvent _nextOperationEvent = new AutoResetEvent(false);
        private static Timer _operationTimer = new Timer(SetNextOperation, _nextOperationEvent, Timeout.Infinite, Timeout.Infinite);

        private static Thread _networkOperationThread;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Delay between subsequent NetworkOperations
        public static int OperationPeriod { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void Start( int initialOperationPeriod )
        {
            OperationPeriod = initialOperationPeriod;

            int taskId = Record.TaskStart( $"{( _active ? "Restarting" : "Starting" )}Network Operation Service", "Startup" );

            _active = false;
            _activeRetrievals = new PGNBasedRetrievalsStore();
            _obsoleteRetrievals = new ConcurrentQueue<RetrievalOperation>();

            _networkOperationQueue.Clear();

            // No Clear() method :-(
            while ( _obsoleteRetrievals.Any() )
            {
                _obsoleteRetrievals.TryDequeue( out var _ );
            }

            try
            {
                if ( _networkOperationThread != null )
                {
                    _active = false;
                    _networkOperationQueue?.OperationIsPending.Set();
                    _nextOperationEvent.Set();

                    if ( !_networkOperationThread.Join( 2000 ) )
                    {
                        Record.Detail( "_networkOperationThread did not stop within timeout", "ThreadControl" );
                    }
                }
            }
            catch ( Exception )
            {
                // It happens - that's OK
            }

            _networkOperationThread = new System.Threading.Thread( ServiceNetworkOperationQueue )
            {
                Name = "NETWORK_OPERATION_THREAD",
                IsBackground = true
            };

            _active = true;

            _networkOperationThread.Start();

            Record.TaskEnd( taskId );
        }

        public static void Stop()
        {
            Record.Detail( "Stopping Network Operation Service...", "Shutdown" );

            try
            {
                // Stop processing thread
                _active = false;

                if ( _networkOperationThread != null )
                {
                    _networkOperationQueue?.OperationIsPending.Set();
                    _nextOperationEvent.Set();

                    if ( !_networkOperationThread.Join( 2000 ) )
                    {
                        Record.Detail( "_networkOperationThread did not stop within timeout", "ThreadControl" );
                    }

                    _networkOperationThread = null;
                }
            }
            catch ( Exception )
            {
                // It happens - that's OK
            }

            Record.Detail( "_networkOperationThread STOPPED", "ThreadControl" );

        }

        public static PGNBasedOperationResult Retrieve( PGNBasedDataItem dataItem,
                                                        NodeAddress retrievalAddress,
                                                        PGFieldList fields,
                                                        int priority = NetworkOperationQueue.HighestPriority,
                                                        bool blockCaller = false,
                                                        bool blockQueue = false )
        {
            PGNBasedOperationResult result = PGNBasedOperationResult.NotStarted;

            if ( _active )
            {
                PGNBasedRetrieval retrieval = null;

                if ( (Address)retrievalAddress.Address != Address.AddressNull )
                {
                    if (_Trace)
                    {
                        Record.Detail( String.Format( "{0}.{1} - Retrieving {2}({3}) with priority {4}",
                                                      retrievalAddress.Network, (byte)retrievalAddress.Address,
                                                      dataItem.GetType().Name, dataItem.ToString(), priority ),
                                     "Retrieval", retrievalAddress.Network.ToString() );
                    }

                    if ( _activeRetrievals.InProgress( dataItem.PGN, fields, retrievalAddress ) )
                    {
                        retrieval = _activeRetrievals.Get( dataItem.PGN, fields, retrievalAddress );
                        if (retrieval != null)
                        {
                            if ( ( retrieval.Status == PGNBasedOperationResult.NotStarted ) && ( retrieval.Priority > priority ) )
                            {
                                // Retrieval is queued, but with a lower priority, so bump up the priority
                                if ( _Trace )
                                {
                                    Record.Detail( String.Format( "{0}.{1} - Reprioritising {2}({3}) to {4} (was {5})",
                                                                  retrievalAddress.Network, (byte) retrievalAddress.Address,
                                                                  dataItem.GetType().Name, dataItem.ToString(), priority, retrieval.Priority ),
                                                 "Retrieval", retrievalAddress.Network.ToString() );
                                }

                                if (_networkOperationQueue.Reprioritise( retrieval, priority ))
                                {
                                    retrieval.Priority = priority;
                                }
                                else
                                {
                                    // Re-prioritization failed!
                                    // This could be because the retrieval Started between the calls to PGNBasedRetrievalStore.InProgress and
                                    // NetworkOperationQueue.Reprioritise.
                                    Record.Error( String.Format( "{0}.{1} - FAILED to reprioritise {2}({3}) from {5} to {4})",
                                                                  retrievalAddress.Network, (byte)retrievalAddress.Address,
                                                                  dataItem.GetType().Name, dataItem.ToString(), priority, retrieval.Priority ),
                                                 "Retrieval", retrievalAddress.Network.ToString() );
                                }

                                result = PGNBasedOperationResult.Started;
                            }
                            else
                            {
                                // Retrieval already exists with an equal or higher priority.
                                // Don't add anything
                                if ( _Trace )
                                {
                                    Record.Detail( String.Format( "Retrieval of {0} not enqued - DUPLICATE retrieval",
                                                                 dataItem.ToString() ),
                                                  "Retrieval", retrievalAddress.Network.ToString() );
                                }

                                result = PGNBasedOperationResult.Duplicate;
                            }
                        }
                        else
                        {
                            // Should never happen!
                            Record.Error( String.Format( "Retrieval of {0} failed - retrieval is in progress but unable to obtain PGNBasedRetrieval item from retrieval store",
                                                         dataItem.ToString() ),
                                          "Retrieval", retrievalAddress.Network.ToString() );
                            result = PGNBasedOperationResult.Duplicate;
                        }
                    }
                    else
                    {
                        if ( _networkOperationQueue != null )
                        {
                            retrieval = new PGNBasedRetrieval( dataItem, retrievalAddress, fields, priority, blockQueue );

                            bool added = _activeRetrievals.Add( retrieval );
                            if (!added)
                            {
                                // This should never happen, BUT the code path for checking for duplicate
                                // retrievals is slightly different in Add to InProgress, and really bad things happen if we add
                                // a retrieval to the networkOperationQueue but not the activeRetrievals list
                                Record.Error( "Could not add retrieval to activeRetrievals!", "Retrieval", outputToDebug: true );
                            }
                            else
                            {
                                _networkOperationQueue.Enqueue( retrieval, priority );
                                result = PGNBasedOperationResult.Started;
                            }
                        }
                        else
                        {
                            Record.Error( String.Format( "Retrieval of {0} failed - Network operation queue is NULL",
                                                         ( (HamJet.Protocols.AVX3Protocol.PGNumber)dataItem.PGN ).ToString() ),
                                          "PGNRetrieval", retrievalAddress.Network.ToString() );
                        }
                    }
                }
                else
                {
                    Record.Error( String.Format( "Retrieval of {0} failed - retrieval address is NULL",
                                                 ( (HamJet.Protocols.AVX3Protocol.PGNumber)dataItem.PGN ).ToString() ),
                                  "PGNRetrieval", retrievalAddress.Network.ToString() );
                }

                if ( blockCaller && ( retrieval != null ) )
                {
                    result = retrieval.AwaitCompletion();

                    if (result == PGNBasedOperationResult.FailedLocalTimeout)
                    {
                        // We timed out on the AwaitCompletion. If the retrieval is still InProgress
                        // (it should be, otherwise the result would be some other Failure), then cancel
                        // the request as it is no longer needed, and remove it from the active retrieval list
                        if (_activeRetrievals.InProgress( retrieval.DataItem.PGN, fields, retrievalAddress ))
                        {

                            Record.Error( String.Format( "{0}.{1} - Retrieval of {2} failed with LocalTimeout - CANCELLING and REMOVING from RetrievalCache",
                                                         retrievalAddress.Network, (byte)retrievalAddress.Address,
                                                         ((HamJet.Protocols.AVX3Protocol.PGNumber)dataItem.PGN).ToString() ),
                                                         "Retrieval", retrievalAddress.Network.ToString() );

                            // Cancel the GroupFunction so that it can be removed from the running and pending stores in
                            // GroupFunctionManager
                            try
                            {
                                retrieval.Cancel();
                            }
                            catch ( Exception exception )
                            {
                                // Sometimes the call to `retrival.Cancel` throws a AccessViolationException which crashes
                                // the app if unhandled
                                Record.Exception( exception );
                            }

                            _activeRetrievals.Remove( retrieval );

                            // Make sure the OnRetrievalComplete handler of the DataItem gets called so that if there's a PersistentRetriever waiting for it
                            // it knows to retry
                            retrieval.OnRetrievalError();
                        }
                    }
                }
            }
            else
            {
                Record.Error( String.Format( "Retrieval of {0} from {1}.{2} failed - Network Operation Service is NOT active",
                                             ((HamJet.Protocols.AVX3Protocol.PGNumber)dataItem.PGN).ToString(), retrievalAddress.Network, (byte)retrievalAddress.Address ),
                              "PGNRetrieval", retrievalAddress.Network.ToString() );
            }


            if (_Trace)
            {
                Record.Detail( String.Format( "Retrieval status={0}", result ), "PGNRetrieval", retrievalAddress.Network.ToString() );
            }

            return result;
        }

        public static PGNBasedOperationResult Deliver( uint pgn,
                                                       PGFieldList payloadFields,
                                                       NodeAddress deliveryAddress,
                                                       ushort retryTimeout,
                                                       bool blockQueue = false )
        {
            PGNBasedOperationResult result = PGNBasedOperationResult.NotStarted;

            if ( _active )
            {
                if ( (deliveryAddress != null ) && (Address)deliveryAddress.Address != Address.AddressNull )
                {
                    if ( _Trace )
                    {
                        Record.Detail( String.Format( "{0}.{1} - Delivering PGN={2}",
                                                      deliveryAddress.Network, (byte) deliveryAddress.Address,
                                                      ( (HamJet.Protocols.AVX3Protocol.PGNumber) pgn ).ToString() ),
                                     "PGNDelivery", deliveryAddress.Network.ToString() );
                    }

                    if ( _networkOperationQueue != null )
                    {
                        var delivery = new PGNBasedDelivery( pgn, payloadFields, deliveryAddress, retryTimeout, blockQueue );

                        _networkOperationQueue.Enqueue( delivery, NetworkOperationQueue.HighestPriority );

                        result = delivery.AwaitCompletion();

                        if ( _Trace )
                        {
                            Record.Detail( String.Format( "{0} Delivery complete - status: {1}",
                                                          ( (HamJet.Protocols.AVX3Protocol.PGNumber) pgn ).ToString(), result ),
                                         "PGNDelivery", deliveryAddress.Network.ToString() );
                        }
                    }
                    else
                    {
                        Record.Error( String.Format( "Delivery of {0} failed - Network operation queue is NULL",
                                                     ( (HamJet.Protocols.AVX3Protocol.PGNumber)pgn ).ToString() ),
                                      "PGNDelivery", deliveryAddress.Network.ToString() );
                    }
                }
                else
                {
                    Record.Error( String.Format( "Delivery of {0} failed - delivery address is NULL",
                                                 ( (HamJet.Protocols.AVX3Protocol.PGNumber)pgn ).ToString() ),
                                  "PGNDelivery" );
                }
            }
            else
            {
                Record.Error( String.Format( "Delivery of {0} to {1}.{2} failed - Network Operation Service is NOT active",
                                             ( (HamJet.Protocols.AVX3Protocol.PGNumber)pgn ).ToString(),
                                             deliveryAddress.Network, (byte)deliveryAddress.Address ),
                              "PGNDelivery", deliveryAddress.Network.ToString() );
            }

            return result;
        }

        public static void SetNextOperation(Object _nextOperationEvent)
        {
            var nextOperationEvent = (AutoResetEvent) _nextOperationEvent;
            nextOperationEvent.Set();
        }


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private static void ServiceNetworkOperationQueue()
        {
            while ( _active )
            {
                if ( _obsoleteRetrievals != null )
                {
                    // First dispose of any obsolete retrievals
                    RetrievalOperation retrieval = null;
                    while ( _obsoleteRetrievals.TryDequeue( out retrieval ) )
                    {
                        DisposeRetrieval( retrieval );
                    }
                }
                if ( _networkOperationQueue != null )
                {
                    _networkOperationQueue.OperationIsPending.WaitOne();

                    QueuedNetworkOperation queuedNetworkOperation = null;

                    while ( _active && _networkOperationQueue.TryDequeue( out queuedNetworkOperation ) )
                    {
                        // PENDING - this seems like an odd way of doing things
                        // The operation timer uses a ThreadPool thread to set an event which releases this thread
                        // Why not just have the timer execute this code directly?
                        _operationTimer.Change( OperationPeriod, Timeout.Infinite );
                        try
                        {
                            if ( queuedNetworkOperation is QueuedPGNRetrieval queuedPGNRetrieval )
                            {
                                StartPGNRetrieval( queuedPGNRetrieval.Retrieval );
                            }
                            else if ( queuedNetworkOperation is QueuedPGNDelivery queuedPGNDelivery )
                            {
                                StartPGNDelivery( queuedPGNDelivery.Delivery );
                            }
                            else
                            {
                                Record.Error( "Unknown network operation type", "Other" );
                            }
                        }
                        catch ( Exception exception )
                        {
                            Record.Exception( exception );
                        }
                        // PENDING: Putting this wait here means the code pretty much never enters the outer while loop so
                        // the "obsolteRetrievals" never get disposed.
                        _nextOperationEvent.WaitOne();
                    }
                }
            }
        }

        private static void StartPGNRetrieval( PGNBasedRetrieval retrieval )
        {
            if ( retrieval != null )
            {
                //Record.Detail( String.Format( "Processing Retrieval({0})",
                //                              retrieval.ToString() ),
                //                              "Retrieval", retrieval.FromNetwork.ToString() );

                retrieval.Error += new EventHandler( OnRetrievalError );

                if ( retrieval.Start() )
                {
                    if (_Trace)
                    {
                        Record.Detail( String.Format( "Started Retrieval({0})",
                                                      retrieval.ToString() ),
                                                       "Retrieval", retrieval.FromNetwork.ToString() );
                    }

                    // This is a Blocking retrieval, so block until the retrieval is complete, and don't
                    // service any other items form the NetworkOperationQueue until then.
                    //
                    // The intended use-case for Blocking retrievals is retrievals where the response
                    // consists of a large number of frames, e.g. NodeRecords, as submitting other retrievals
                    // while these are ongoing leads to the bus getting congested and retrievals failing.
                    if (retrieval.Blocking)
                    {
                        retrieval.AwaitCompletion();
                    }
                }
                else
                {
                    Record.Error( String.Format( "Failed to start Retrieval({0})",
                                                 retrieval.ToString() ),
                                                 "Retrieval", retrieval.FromNetwork.ToString() );
                }
            }
        }

        private static void StartPGNDelivery( PGNBasedDelivery delivery )
        {
            if ( delivery != null )
            {
                if(_Trace)
                {
                    Record.Detail( String.Format( "Processing delivery request: {0}.{1} - {2}",
                                                  delivery.ToNetwork, (byte)delivery.ToAddress,
                                                  ((HamJet.Protocols.AVX3Protocol.PGNumber)delivery.DeliveryPGN).ToString() ),
                                 "PGNDelivery", delivery.ToNetwork.ToString() );
                }

                delivery.Success += OnPGNDeliverySuccess;
                delivery.Error += OnPGNDeliveryError;

                if ( delivery.Start() )
                {
                    if ( _Trace )
                    {
                        Record.Detail( String.Format( "{0}.{1} - Started {2} delivery",
                                                      delivery.ToNetwork, (byte) delivery.ToAddress,
                                                      ( (HamJet.Protocols.AVX3Protocol.PGNumber) delivery.DeliveryPGN ).ToString() ),
                                     "PGNDelivery", delivery.ToNetwork.ToString() );
                    }

                    // This is a Blocking delivery, so block until the delivery is complete, and don't
                    // service any other items form the NetworkOperationQueue until then.
                    //
                    // The intended use-case for Blocking deliveries is deliveries where the delivery
                    // consists of a large number of frames, e.g. VesselIdentity, or where it is more important
                    // that the delivery succeeds than the other pending Network Operations. Note due to the backlog
                    // that may be created by blocking the queue, it may also make following deliveries take longer.
                    if ( delivery.Blocking )
                    {
                        delivery.AwaitCompletion();
                    }
                }
                else
                {
                    Record.Error( String.Format( "{0}.{1} - Failed to start {2} delivery",
                                                 delivery.ToNetwork, (byte)delivery.ToAddress,
                                                 ( (HamJet.Protocols.AVX3Protocol.PGNumber)delivery.DeliveryPGN ).ToString() ),
                                  "PGNDelivery", delivery.ToNetwork.ToString() );
                }
            }
        }

        public static bool ProcessRetrievalResponse( IParameterGroup pg, NodeAddress retrievalAddress )
        {
            bool processed = false;

            uint pgn = pg.PGN();

            // Get matching retrieval
            //
            var retrieval = _activeRetrievals.GetAndRemove(pgn, pg, retrievalAddress);

            // Only process if we actually started the retrieval - this is needed because
            // sometimes the node will send the requested PGN of its own accord before the request.
            // Safest to only accept responses after our request in case order of operations is important.
            //
            if ( retrieval == null )
            {
                return processed;
            }

            if ( retrieval.Status == PGNBasedOperationResult.Started )
            {
                // Retrieval response is for a PGN

                if(_Trace)
                {
                    Record.Detail( String.Format( "Received requested parameterGroup: {0}",
                                                  retrieval.ToString() ),
                                                  "Retrieval", retrievalAddress.Network.ToString() );
                }

                var dataItem = retrieval.DataItem as PGNBasedDataItem;

                if ( dataItem.AssignFromPG( pg ) )
                {
                    // The data item is able to be assigned from this PDU so finish retrieval. The data item
                    // will not be able to be assigned from the PDU if the instance in the PDU does not match
                    // the data item instance.
                    //
                    retrieval.OnRetrievalSuccess();

                    // Retrieval no longer needed. It will be garbage collected eventually,
                    // but call Dispose now so that the timer is removed from the TimerManager - otherwise
                    // we sometime run out of slots if the gc is too slow.
                    DisposeRetrieval( retrieval );

                    processed = true;
                }
                else
                {
                    // The data item was not able to be assigned from this PDU so re-add it to the pending
                    // retrievals to allow the next instanced PDU to be found.
                    //
                    Record.Error( String.Format( "Unable to assign data item values from parameterGroup: {0}",
                                                 retrievalAddress.ToString() ),
                                                   "Retrieval", retrievalAddress.Network.ToString() );

                    _activeRetrievals.Add( retrieval );
                }
            }

            return processed;
        }

        /// <summary>
        /// Disposes a retrieval without allowing an exception created by the native
        /// C++ interop code to bubble up.
        /// </summary>
        private static void DisposeRetrieval( RetrievalOperation retrieval )
        {
            try
            {
                retrieval?.Dispose();
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private static void OnRetrievalError( object sender, EventArgs e )
        {
            if ( sender is RetrievalOperation )
            {
                var retrieval = sender as PGNBasedRetrieval;

                _activeRetrievals.Remove( retrieval );
                // Ideally we would call Dispose now, but the callback could
                // have come from a Timer Tick, and we can't remove timers during their tick callback,
                // so instead queue it up to be removed.
                _obsoleteRetrievals.Enqueue(retrieval);
                // Let the retrieval handle the error after removing it from the active retrievals list
                // so that if it is retried it doesn't get flagged as a duplicate
                retrieval.OnRetrievalError();
            }
            else
            {
                Record.Error( "Retrieval error", "UnknownRetrieval" );
            }
        }

        private static void OnPGNDeliverySuccess(object sender, EventArgs e)
        {
            if( _Trace )
            {
                Record.Detail("PGN delivery success", "PGNDelivery");
            }

            if (sender is PGNBasedDelivery)
            {
                var delivery = sender as PGNBasedDelivery;

                delivery.OnDeliverySuccess();
            }
        }

        private static void OnPGNDeliveryError(object sender, EventArgs e)
        {
            Record.Error("PGN delivery error", "PGNDelivery");

            if (sender is PGNBasedDelivery)
            {
                var delivery = sender as PGNBasedDelivery;

                delivery.OnDeliveryError();
            }
        }
    }
}

