using System;
using System.Linq;
using System.Collections.Generic;
using System.Collections.Concurrent;

using HamJet.Protocols.BaseProtocol;
using HamJet.Data.Utilities;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    /// <summary>
    /// Helper class that manages a map of PGN/Instance to requestors.
    /// </summary>
    public class PGNBasedRetrievalsStore
    {
        private readonly ConcurrentDictionary<string, List<PGNBasedRetrieval>> _retrievalStore;
        // While ConcurrentDictionary is thread-safe, List is not, so this lock
        // is used to ensure only one thread at a time can operate on any of the Lists
        // in _retrievalStore.
        // PENDING - Could potentially have one lock object per _retrievalStore entry,
        // but this is probably overkill.
        private readonly Object _lock = new Object();

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGNBasedRetrievalsStore()
            : base()
        {
            _retrievalStore = new ConcurrentDictionary<string, List<PGNBasedRetrieval>>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public PGNBasedRetrieval Get( uint PGN, IParameterGroup parameterGroup, NodeAddress retrievalAddress )
        {
            PGNBasedRetrieval retrieval = null;
            string retrievalKey = this.GenerateRetrievalKey( PGN, retrievalAddress );

            lock ( _lock )
            {
                if ( _retrievalStore.ContainsKey( retrievalKey ) )
                {
                    if ( _retrievalStore[retrievalKey] != null )
                    {
                        // The retrieval store contains a retrieval list for the PGN
                        // Search for the entry where the SelectionFields match the parameterGroup fields
                        retrieval = _retrievalStore[retrievalKey].Find( retrievalListEntry => SelectionFieldsMatch( retrievalListEntry.SelectionFields, parameterGroup ) );
                    }
                }
            }
            return retrieval;
        }

        public PGNBasedRetrieval Get( uint PGN, PGFieldList selectionFields, NodeAddress retrievalAddress )
        {
            PGNBasedRetrieval retrieval = null;
            string retrievalKey = this.GenerateRetrievalKey( PGN, retrievalAddress );

            lock ( _lock )
            {
                if ( _retrievalStore.ContainsKey( retrievalKey ) )
                {
                    if ( _retrievalStore[retrievalKey] != null )
                    {
                        // The retrieval store contains a retrieval list for the PGN
                        // Search for the entry where the SelectionFields match the parameterGroup fields
                        retrieval = _retrievalStore[retrievalKey].Find( retrievalListEntry => SelectionFieldsMatch( retrievalListEntry.SelectionFields, selectionFields ) );
                    }
                }
            }
            return retrieval;
        }

        public PGNBasedRetrieval GetAndRemove( uint PGN, IParameterGroup parameterGroup, NodeAddress retrievalAddress )
        {
            PGNBasedRetrieval retrieval = this.Get(PGN, parameterGroup, retrievalAddress);
            if (retrieval != null)
            {
                this.Remove(retrieval);
            }
            return retrieval;
        }

        public bool Add( PGNBasedRetrieval retrieval )
        {
            bool added = true;

            string retrievalKey = this.GenerateRetrievalKey( retrieval.RetrievalPGN, retrieval.FromNodeAddress );

            lock ( _lock )
            {
                if ( _retrievalStore.ContainsKey( retrievalKey ) )
                {
                    if ( _retrievalStore[retrievalKey] != null )
                    {
                        // The retrieval store already contains a retrieval list for the PGN
                        // Check if it contains an entry for this retrieval's SelectionFields
                        if ( !_retrievalStore[retrievalKey].Exists( retrievalListEntry => RetrievalSelectionFieldsMatch( retrievalListEntry, retrieval.SelectionFields ) ) )
                        {
                            // An entry with the retrieval's SelectionFields does not exist so add the retrieval to the list
                            _retrievalStore[retrievalKey].Add( retrieval );
                        }
                        else
                        {
                            // A retrieval with the same PGN and fieldList already exists in the store so do nothing
                            added = false;
                        }

                    }
                    else
                    {
                        // The retrieval store does not already contain a retrieval list for the PGN so add one
                        var retrievalList = new List<PGNBasedRetrieval>
                        {
                            retrieval
                        };
                        _retrievalStore[retrievalKey] = retrievalList;
                    }
                }
                else
                {
                    // The retrieval store does not already contain a retrieval list for the PGN so add one
                    var retrievalList = new List<PGNBasedRetrieval>
                    {
                        retrieval
                    };
                    _retrievalStore[retrievalKey] = retrievalList;
                }
            }

            return added;
        }

        public bool Remove( PGNBasedRetrieval retrieval )
        {
            bool removed = false;

            string retrievalKey = this.GenerateRetrievalKey( retrieval.RetrievalPGN, retrieval.FromNodeAddress );

            if ( _retrievalStore.ContainsKey( retrievalKey ) )
            {
                lock (_lock)
                {
                    if ( _retrievalStore[retrievalKey] != null )
                    {
                        if (_retrievalStore[retrievalKey].Exists( retrievalListEntry => SelectionFieldsMatch( retrievalListEntry.SelectionFields, retrieval.SelectionFields ) ))
                        {
                            // Remove the entry from the list and if the list is empty remove the entry from the store
                            _retrievalStore[retrievalKey].Remove( retrieval );
                            removed = true;
                        }

                        if (_retrievalStore[retrievalKey].Count == 0)
                        {
                            _retrievalStore[retrievalKey] = null;
                        }
                    }
                }
            }

            return removed;
        }

        public bool InProgress( uint PGN, PGFieldList selectionFields, NodeAddress retrievalAddress )
        {
            bool inProgress = false;

            string retrievalKey = this.GenerateRetrievalKey( PGN, retrievalAddress );

            lock ( _lock )
            {
                if ( _retrievalStore.ContainsKey( retrievalKey ) )
                {
                    if ( _retrievalStore[retrievalKey] != null )
                    {
                        // The retrieval store contains a retrieval list for the PGN
                        if ( _retrievalStore[retrievalKey].Exists( retrievalListEntry => SelectionFieldsMatch( retrievalListEntry.SelectionFields, selectionFields ) ) )
                        {
                            // An entry that matches the selectionFields parameter exists so set inProgress to true
                            inProgress = true;
                        }
                    }
                }
            }

            return inProgress;
        }

        public void Clear()
        {
            lock ( _lock )
            {
                _retrievalStore.Clear();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool RetrievalSelectionFieldsMatch( PGNBasedRetrieval retrieval, PGFieldList selectionFields )
        {
            if ( retrieval == null )
            {
                return false;
            }
            else
            {
                return SelectionFieldsMatch(retrieval.SelectionFields, selectionFields);
            }

        }

        private static bool SelectionFieldsMatch( PGFieldList storedSelectionFields, PGFieldList newSelectionFields )
        {
            if ( ( storedSelectionFields == null ) && ( newSelectionFields == null ) )
            {
                // No selection fields have been set so it is a match
                return true;
            }
            else if ( storedSelectionFields == null  || ( newSelectionFields == null ))
            {
                // One (but not both) set so not a match
                return false;
            }
            else
            {
                if ( ( storedSelectionFields.Count == 0 ) && ( newSelectionFields.Count == 0 ) )
                {
                    // Both selection field lists are empty so it is a match
                    return true;
                }
                else if ( storedSelectionFields.Count != newSelectionFields.Count )
                {
                    // The number of entries in each selection field list is different tso it is NOT a match
                    return false;
                }
                else
                {
                    // The selection lists are not empty so compare their entries - assume they match and look for a mis-match
                    bool matchFound = true;

                    foreach ( PGField field in storedSelectionFields )
                    {
                        if ( field is PGValueField valueField )
                        {
                            if ( !newSelectionFields.Exists( newField => ( ( newField.Position == field.Position ) && ( ((PGValueField)newField).Value == valueField.Value ) ) ) )
                            {
                                // A mis-match has been found so the selection lists don't match
                                matchFound = false;
                                break;
                            }
                        }
                        else if ( field is PGTextField textField )
                        {
                            if ( !newSelectionFields.Exists( newField => ( ( newField.Position == field.Position ) && ( ((PGTextField)newField).EncodedText == textField.EncodedText ) ) ) )
                            {
                                // A mis-match has been found so the selection lists don't match
                                matchFound = false;
                                break;
                            }
                        }
                        else
                        {
                            throw new Exception( "Unsupported PGField in HamJet.SystemAccess.AVX3.NetworkAccess.PGNBasedRetrievalsStore" );
                        }
                    }

                    return matchFound;
                }
            }
        }

        private static bool SelectionFieldsMatch( PGFieldList storedSelectionFields, IParameterGroup parameterGroup )
        {
            if ( ( storedSelectionFields == null ) ||
                 ( storedSelectionFields.Count == 0 ) )
            {
                // No selection fields have been stored so every parameterGroup will match
                return true;
            }
            else if ( parameterGroup.ParameterGroupFieldMetadata.Length == 0 )
            {
                // Nothing to compare selection fields.
                return false;
            }
            else
            {
                bool matchFound = true;
                var maxValueFieldPosition = parameterGroup.ParameterGroupFieldMetadata.Max( s => s.FieldNo );

                foreach ( var field in storedSelectionFields )
                {
                    // PENDING - What about other types of PGField?
                    //           Currently this only works if requesting by simple "Value" fields
                    //           not blobs / strings etc
                    if ( field is PGValueField valueField )
                    {
                        if ( valueField.Position > maxValueFieldPosition )
                        {
                            matchFound = false;
                        }
                        else if ( valueField.Position == 0 )
                        {
                            matchFound = false;
                        }
                        else
                        {
                            FieldMetadata? fieldDataItem = parameterGroup.ParameterGroupFieldMetadata.FirstOrDefault( dataObject => valueField.Position == dataObject.FieldNo );

                            if ( fieldDataItem == null )
                            {
                                matchFound = false;
                            }
                            else
                            {
                                // Since this field is a value field we expect the fieldData item to be a numeric type
                                // or a bool or a plain integer or enum
                                var fieldValue = parameterGroup.FieldValue( fieldDataItem.Value.Name );
                                if ( fieldValue is BaseNumericType numericValue )
                                {
                                    matchFound = numericValue.BaseValue.Equals( valueField.Value );
                                }
                                else
                                {
                                    // Probably a bool or enum
                                    // Easiest way is to convert to string
                                    matchFound = fieldValue.ToString().Equals( valueField.ValueText );
                                }
                            }
                        }
                    }
                    if ( !matchFound )
                    {
                        break;
                    }
                }

                return matchFound;
            }
        }

        private string GenerateRetrievalKey( uint PGN, NodeAddress retrievalAddress )
        {
            return String.Format( "{0}.{1}.{2}", retrievalAddress.Network, retrievalAddress.Address, PGN );
        }
    }
}
