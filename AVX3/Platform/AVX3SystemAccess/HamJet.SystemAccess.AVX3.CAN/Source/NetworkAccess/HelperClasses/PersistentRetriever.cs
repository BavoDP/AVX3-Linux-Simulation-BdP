using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    internal class PersistentRetriever
    {
        private readonly bool _Trace = false;

        private uint _maxRetryCount;
        private PGFieldList _fields;
        private int _priority;
        private uint _retryCount;
        bool _blocking;
        bool _blockingRetrieval;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler RetrievalCompleteHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PersistentRetriever( PGNBasedDataItem dataItem, PGFieldList fields, int priority, bool blocking, bool blockingRetrieval, uint maxRetryCount )
        {
            this.DataItem = dataItem;
            if ( this.DataItem != null )
            {
                this.DataItem.RetrievalSucceededHandler += this.OnRetrievalSucceeded;
                this.DataItem.RetrievalFailedHandler += this.OnRetrievalFailed;
            }
            _fields = fields;
            _priority = priority;
            _blocking = blocking;
            _blockingRetrieval = blockingRetrieval;
            _retryCount = 0;
            _maxRetryCount = maxRetryCount;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        PGNBasedDataItem DataItem { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Retry()
        {
            if ( this.DataItem?.Parent == null )
            {
                Record.Error( $"Unable to Retry retrieval - DataItem or Parent is null!", "PersistRetriever" );
            }
            else
            {
                INetworkInterface networkInterface = this.DataItem.Parent.VisibleNetworkInterface;
                if ( networkInterface == null )
                {
                    // We can't currently see this node: We need to try again when we can!
                    Record.Detail( $"Data Item Parent {this.DataItem.Parent.Label} is not visible", "PersistRetriever" );
                    this.DataItem.Parent.PropertyChanged += this.DataItemParentPropertyChanged;
                }
                else
                {
                    // Try again. Take the address fresh as the parent may have changed its address.
                    if ( _Trace )
                    {
                        Record.Detail( $"{networkInterface.CurrentAddress} - Retrying Retrieval of {this.DataItem.PGN}, attempt {_retryCount}/{_maxRetryCount}",
                            "PersistRetriever",
                            networkInterface.CurrentAddress.Network.ToString() );
                    }
                    NetworkOperationService.Retrieve( this.DataItem, networkInterface.CurrentAddress, _fields, _priority, _blocking, _blockingRetrieval );
                }
            }
        }

        private void Finish()
        {
            if ( this.DataItem != null )
            {
                this.DataItem.RetrievalSucceededHandler -= this.OnRetrievalSucceeded;
                this.DataItem.RetrievalFailedHandler -= this.OnRetrievalFailed;
            }
            RetrievalCompleteHandler?.Invoke( this, EventArgs.Empty );
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private void OnRetrievalFailed( object sender, EventArgs e )
        {
            if ( ++_retryCount > _maxRetryCount )
            {
                // Can't retry any more
                if ( this.DataItem != null )
                {
                    Record.Error( $"Retrieval of PGN={this.DataItem.PGN} failed after {_maxRetryCount} retries", "PersistRetriever" );
                }
                this.Finish();
            }
            else
            {
                this.Retry();
            }
        }

        private void DataItemParentPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( INode.IsVisible ) )
            {
                if ( ( sender is INode parent ) && ( parent == this.DataItem?.Parent ) && parent.IsVisible )
                {
                    INetworkInterface networkInterface = this.DataItem.Parent.VisibleNetworkInterface;
                    if ( networkInterface != null )
                    {
                        if ( _Trace )
                        {
                            Record.Detail( $"Data Item Parent {this.DataItem.Parent.Label} became visible at address {3}",
                                "PersistRetriever",
                                networkInterface.CurrentAddress.Network.ToString() );
                        }

                        parent.PropertyChanged -= this.DataItemParentPropertyChanged;
                        // This event handler is only subscribed to in Retry after it's already failed, and counts
                        // as a continuation of that try. So don't increment retryCount here.
                        this.Retry();
                    }
                }
            }
        }

        private void OnRetrievalSucceeded( object sender, EventArgs e )
        {
            // Our job is done
            if ( ( _retryCount > 0 ) && ( this.DataItem != null ) )
            {
                if (_Trace)
                {
                    Record.Detail( $"Retrieval of {this.DataItem.PGN} succeeded after {_retryCount} retries", "PersistRetriever" );
                }
            }
            this.Finish();
        }

    }
}
