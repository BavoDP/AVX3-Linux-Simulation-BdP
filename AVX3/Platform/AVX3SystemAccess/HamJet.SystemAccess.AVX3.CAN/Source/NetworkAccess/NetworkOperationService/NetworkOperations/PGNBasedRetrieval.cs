using System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class PGNBasedRetrieval : RetrievalOperation
    {
        private readonly bool _Trace = false;

        private PGNBasedOperationResult _status;
        private EncodedFields _encodedFields;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PGNBasedRetrieval( PGNBasedDataItem dataItem, NodeAddress retrievalAddress, PGFieldList selectionFields, int priority = NetworkOperationQueue.HighestPriority, bool blocking = false )
            : base( retrievalAddress )
        {
            this.DataItem = dataItem;
            this.SelectionFields = selectionFields;
            this.RetrievalPGN = dataItem.PGN;

            _status = PGNBasedOperationResult.NotStarted;
            _encodedFields = null;
            this.Blocking = blocking;
            this.Priority = priority;
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public bool Blocking { get; set; }

        public uint RetrievalPGN { get; set; }

        public PGNBasedDataItem DataItem { get; set; }

        public PGFieldList SelectionFields { get; protected set; }

        public PGNBasedOperationResult Status => _status;

        public int Priority { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool Start()
        {
            _isComplete.Reset();

            bool startOk = false;

            if ( ( this.FromNodeAddress != null ) &&
                 ( _status == PGNBasedOperationResult.NotStarted ) )
            {
                if ( this.SelectionFields != null )
                {
                     base.Start( this.RetrievalPGN, NetworkAccessService.NetworkPort(FromNodeAddress.Network),
                                 (uint)this.FromNodeAddress.Network, (Address)this.FromNodeAddress.Address, this.EncodeSelectionFields() );
                }
                else
                {
                     base.Start( this.RetrievalPGN, NetworkAccessService.NetworkPort(FromNodeAddress.Network),
                                 (uint)this.FromNodeAddress.Network, (Address)this.FromNodeAddress.Address );
                }

                startOk = true;

                _status = PGNBasedOperationResult.Started;
            }

            return startOk;
        }

        public PGNBasedOperationResult AwaitCompletion()
        {
            // 15 second timeout
            if ( !base._isComplete.WaitOne( 15000 ) )
            {
                _status = PGNBasedOperationResult.FailedLocalTimeout;
            }

            return _status;
        }

        public void OnRetrievalSuccess()
        {
            _status = PGNBasedOperationResult.Successful;

            base.Done();

            this.OnRetrievalComplete( _status );

            if ( _Trace )
            {
                Record.Detail( $"{this.FromNetwork}.{(byte)this.FromAddress} - {(HamJet.Protocols.AVX3Protocol.PGNumber)(this.RetrievalPGN)} retrieval successful",
                               "Retrieval", this.FromNetwork.ToString() );
            }

            _isComplete.Set();
        }

        public void OnRetrievalError()
        {
            var errorNumber = ErrorNo.ErrorUnknown;

            try
            {
                // The call to LastError has been known to throw exceptions
                errorNumber = base.LastError();
            }
            catch ( Exception e )
            {
                Record.Exception( e );
            }

            _status = NetworkOperationHelpers.MapErrorCodeToResult( errorNumber );

            Record.Error( $"{this.FromNetwork}.{(byte)this.FromAddress} - {errorNumber} occurred while retrieving {(HamJet.Protocols.AVX3Protocol.PGNumber)(this.RetrievalPGN)}",
                          "Retrieval", this.FromNetwork.ToString(), outputToDebug: _Trace );

            this.OnRetrievalComplete( _status );

            _isComplete.Set();
        }

        public override string ToString() => $"PGN={RetrievalPGN},DataItem={DataItem.GetType().Name}({DataItem}),Address={this.FromNodeAddress}";

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private EncodedFields EncodeSelectionFields()
        {
            _encodedFields = new EncodedFields();

            int i = 0;
            foreach ( PGField selectionField in this.SelectionFields )
            {
                i++;
                if ( selectionField is PGValueField valueField )
                {
                    _encodedFields.Add(selectionField.Position, valueField.Value, valueField.Width);
                }
                else
                {
                    throw new Exception( "Unsupported PGField in HamJet.SystemAccess.AVX3.NetworkAccess.PGNBasedRetrieval" );
                }
            }
            return _encodedFields;
        }
        private void OnRetrievalComplete( PGNBasedOperationResult status )
        {
            this.DataItem.OnRetrievalComplete( status );
        }
    }
}
