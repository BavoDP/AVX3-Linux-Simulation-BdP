using System;
using System.Collections.Generic;
using System.Collections.Concurrent;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public abstract class RetrievalOperationStore<T> where T : RetrievalOperation
    {
        protected ConcurrentDictionary<uint, T> _operations;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public RetrievalOperationStore()
        {
            _operations = new ConcurrentDictionary<uint, T>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Cancel all requestors and clear the dictionary of requestors.
        /// </summary>
        public void Clear()
        {
            foreach ( KeyValuePair<uint, T> keyValuePair in _operations )
            {
                if ( keyValuePair.Value != null )
                {
                    keyValuePair.Value.Cancel();
                }
            }
            _operations.Clear();
        }
    }
}
