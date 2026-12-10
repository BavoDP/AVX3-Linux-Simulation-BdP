using System;
using System.Threading;

using HamJet.Diagnostics.App;
using HamJet.Data.Utilities;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{

    public class NetworkOperationQueue
    {
        readonly bool _Trace = false;

        public const int HighestPriority = 0;

        private readonly ConcurrentPriorityQueue<QueuedNetworkOperation> _queue;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public NetworkOperationQueue()
        {
            _queue = new ConcurrentPriorityQueue<QueuedNetworkOperation>();

            this.OperationIsPending = new AutoResetEvent( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public AutoResetEvent OperationIsPending { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Enqueue( PGNBasedRetrieval retrieval, int priority = HighestPriority )
        {
            var retrievalRequest = new QueuedPGNRetrieval( retrieval );

            if (_Trace)
            {
                Record.Detail( String.Format("Queuing {0} retrieval", retrieval.DataItem.ToString()), "Retrieval", retrieval.FromNetwork.ToString() );
            }

            _queue.Enqueue( retrievalRequest, priority );

            this.OperationIsPending.Set();
        }

        public void Enqueue( PGNBasedDelivery delivery, int priority = HighestPriority )
        {
            var deliveryRequest = new QueuedPGNDelivery( delivery );

            if(_Trace)
            {
                Record.Detail( "Queuing PGN delivery", "PGNDelivery", delivery.ToNetwork.ToString() );
            }

            _queue.Enqueue( deliveryRequest, priority );

            this.OperationIsPending.Set();
        }

        public bool TryDequeue( out QueuedNetworkOperation operationRequest )
        {
            return _queue.TryDequeue( out operationRequest );
        }

        public bool Reprioritise( PGNBasedRetrieval retrieval, int newPriority )
        {
            return _queue.Reprioritize( new QueuedPGNRetrieval( retrieval ), newPriority );
        }

        public void Clear()
        {
            _queue.Clear();
        }
    }
}
