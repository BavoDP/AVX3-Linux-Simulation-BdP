using System;
using System.Collections.Generic;
using System.Collections.Concurrent;

using HamJet.Types.AVX3Types;

using HamJet.Services.Models.SystemModels.AVX3;

namespace HamJet.Services.SystemAccess.AVX3.NetworkAccess
{
    /// <summary>
    /// Helper class that manages a map of PGN/Instance to requestors.
    /// </summary>
    public class DiagnosticRetrievalsStore // : RetrievalOperationStore<SPNBasedRetrieval>
    {
        private ConcurrentDictionary<string, DiagnosticRetrieval> _retrievalStore;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiagnosticRetrievalsStore()
            : base()
        {
            _retrievalStore = new ConcurrentDictionary<string, DiagnosticRetrieval>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public DiagnosticRetrieval GetAndRemove( UInt32 code, NodeAddress retrievalAddress )
        {
            DiagnosticRetrieval retrieval = null;

            string retrievalKey = this.GenerateRetrievalKey( code, retrievalAddress );

            if ( _retrievalStore.ContainsKey( retrievalKey ) )
            {
                // Remove the entry from the list and if the list is empty remove the entry from the store
                _retrievalStore.TryRemove( retrievalKey, out retrieval );
            }

            return retrieval;
        }

        public void Add( DiagnosticRetrieval retrieval )
        {
            string retrievalKey = this.GenerateRetrievalKey( retrieval.Code, retrieval.FromNodeAddress );

            if ( !_retrievalStore.ContainsKey( retrievalKey ) )
            {
                _retrievalStore[retrievalKey] = retrieval;
            }
        }

        public void Remove( UInt32 code, NodeAddress retrievalAddress )
        {
            string retrievalKey = this.GenerateRetrievalKey( code, retrievalAddress );

            DiagnosticRetrieval retrieval = null;

            if ( _retrievalStore.ContainsKey( retrievalKey ) )
            {
                // Remove the entry from the list and if the list is empty remove the entry from the store
                _retrievalStore.TryRemove( retrievalKey, out retrieval );
            }
        }

        public bool InProgress( UInt32 code, NodeAddress retrievalAddress )
        {
            bool inProgress = false;

            string retrievalKey = this.GenerateRetrievalKey( code, retrievalAddress );

            if ( _retrievalStore.ContainsKey( retrievalKey ) )
            {
                inProgress = ( _retrievalStore[retrievalKey] != null );
            }

            return inProgress;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private string GenerateRetrievalKey( UInt32 code, NodeAddress retrievalAddress )
        {
            return String.Format( "{0}.{1}.{2}", retrievalAddress.Network, retrievalAddress.Address, code );
        }
    }
}

