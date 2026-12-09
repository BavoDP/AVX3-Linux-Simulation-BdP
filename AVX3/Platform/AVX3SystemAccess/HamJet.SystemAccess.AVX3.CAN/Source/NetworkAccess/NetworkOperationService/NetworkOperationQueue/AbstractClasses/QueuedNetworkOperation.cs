using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class QueuedPGNRetrieval : QueuedNetworkOperation
    {
        public QueuedPGNRetrieval( PGNBasedRetrieval retrieval )
            : base()
        {
            this.Retrieval = retrieval;
        }

        public override bool Equals( object obj )
        {
            if ( obj is QueuedPGNRetrieval )
            {
                return (obj as QueuedPGNRetrieval).Retrieval == this.Retrieval;
            }
            else
            {
                return false;
            }
        }

        public override int GetHashCode()
        {
            return this.Retrieval.GetHashCode();
        }

        public PGNBasedRetrieval Retrieval { get; private set; }
    }

    public class QueuedPGNDelivery : QueuedNetworkOperation
    {
        public QueuedPGNDelivery( PGNBasedDelivery delivery )
            : base()
        {
            this.Delivery = delivery;
        }

        public override bool Equals( object obj )
        {
            if ( obj is QueuedPGNDelivery )
            {
                return (obj as QueuedPGNDelivery).Delivery == this.Delivery;
            }
            else
            {
                return false;
            }
        }

        public override int GetHashCode()
        {
            return this.Delivery.GetHashCode();
        }

        public PGNBasedDelivery Delivery { get; private set; }
    }

    public abstract class QueuedNetworkOperation
    {
        public QueuedNetworkOperation()
        {
        }
    }
}
