using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using HamJet.SystemAccess.AVX3.NetworkAccess;
using System;
using HamJet.Types.HJTypes;
using HamJet.Diagnostics.App;
using HamJet.Data.Utilities;

namespace HamJet.SystemAccess.AVX3
{
    using static HamJet.Protocols.AVX3Protocol.PGNumber;

    using ParameterPGID = Tuple<long, long, long, long>;

    class ParameterFile : PGNBasedDataItem
    {
        private const bool _Trace = false;

        private readonly LayoutMap _layoutMap;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ParameterFile( LayoutMap layoutMap, DiscoveredNode parent ) :
            base( parent, (uint) PGNParameterFile )
        {
            _layoutMap = layoutMap;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public byte PendingParameterKey { get; set; }

        public byte[] ParameterData { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is Protocols.AVX3Protocol.ParameterFile parameterFilePG )
            {
                PGNumber parametersPgn = (PGNumber)PGNCollection.SystemParametersStart + parameterFilePG.ParameterPGNOffset;

                var (PGType, fields) = AVX3ProtocolMap.GetPGAndFieldMetadata( parametersPgn );

                // Unpack our payload PG (which is packed into the ParameterData blob)
                IParameterGroup parameterPG = Activator.CreateInstance( PGType ) as IParameterGroup;
                parameterPG.Unpack( new Unpacker( parameterFilePG.ParameterData.Data() ) );

                // For each field in our blob
                foreach ( var field in fields )
                {
                    var fieldValue = parameterPG.FieldString( field );
                    Debug.Assert( !fieldValue.Contains( '\0' ) );
                    var candidateParameters = _layoutMap.SystemLayout.SystemOptions.FindParameters( parametersPgn, field.FieldNo, parameterFilePG.Instance );
                    var node = this.Parent as DiscoveredNode;
                    candidateParameters.Any( p => p.AssignRetrievedValue( node.DesignReferenceNumber.NumericValue, (uint)node.NodeNumber.BaseValue, fieldValue ) );
                }
                return true;
            }
            else
            {
                return false;
            }
        }

        public static bool RetrieveParameters( LayoutMap layoutMap, IPlaceable parameter, DesignReference designReference, uint nodeNumber )
        {
            var retrievalNode = LiveControlSystemService.DiscoveredNodeFrom( designReference, nodeNumber );
            var retrievalAddress = retrievalNode?.VisibleNetworkInterface?.CurrentAddress;
            if ( retrievalAddress is null )
            {
                Record.Error( $"Can't find discovered node for DR.N={designReference}.{nodeNumber}", "Parameter Retrieval", outputToDebug: _Trace );
            }
            else
            {
                var selectionFields = new PGFieldList()
                {
                    new PGValueField( AVX3Protocol.ParameterFile.ParameterPGNOffsetMetadata, parameter.PGN - (PGNumber)PGNCollection.SystemParametersStart ),
                    new PGValueField( AVX3Protocol.ParameterFile.DesignReferenceMetadata, ParameterFileDesignReference(parameter.Scope, designReference) ),
                    new PGValueField( AVX3Protocol.ParameterFile.NodeNumberMetadata, ParameterFileNodeNumber(parameter.Scope, nodeNumber) ),
                    new PGValueField( AVX3Protocol.ParameterFile.InstanceMetadata, (long) parameter.Instance, parameter.Instance.ToString() ),
                };

                var request = new ParameterFile( layoutMap, retrievalNode );

                var retrievalResult = NetworkOperationService.Retrieve( request, retrievalAddress, selectionFields, blockCaller: true );
                if ( retrievalResult == PGNBasedOperationResult.Successful )
                {
                    Record.Info( $"{parameter.PGN}.{parameter.Instance} retrieved from address={retrievalAddress} DR{designReference.BaseValue}.{nodeNumber}", "Parameter Retrieval", outputToDebug: _Trace );
                    return true;
                }
                else
                {
                    Record.Error( $"Retrieval {retrievalResult} {parameter.PGN}.{parameter.Instance}, address={retrievalAddress} DR{designReference.BaseValue}.{nodeNumber}", "Parameter Retrieval", outputToDebug: _Trace );
                }
            }

            return false;
        }

        public static bool DeliverParameters( LayoutMap layoutMap,
                                              byte pendingParameteKey,
                                              IEnumerable<(IPlaceable Parameter,
                                              DesignReference DesignReference,
                                              uint NodeNumber)> parameterDeliveriesRequired )
        {
            // Figure out which PGs we need to deliver and their associated instances, designReference and nodeNumber
            var deliveriesRequired = parameterDeliveriesRequired.Select( retrieval => (retrieval.Parameter.PGN, retrieval.Parameter.Instance, retrieval.DesignReference, retrieval.NodeNumber) )
                                                                .Distinct();

            var uniqueParameterPGs = new List<ParameterPGID>();

            foreach ( var (pgn, instance, designReference, nodeNumber) in deliveriesRequired )
            {
                // systemParametersPGN should be from the SystemParameters Collection
                Debug.Assert( (uint)PGNCollection.SystemParametersStart <= (uint)pgn );
                Debug.Assert( (uint)pgn <= (uint)PGNCollection.SystemParametersEnd );

                var deliveryNode = LiveControlSystemService.DiscoveredNodeFrom( designReference, nodeNumber );
                var deliveryAddresses = new List<NodeAddress> { deliveryNode?.VisibleNetworkInterface?.CurrentAddress };

                if ( deliveryAddresses.Count == 0 )
                {
                    var nodeStatus = (deliveryNode is null) ? "Never Seen"
                                                            : "Unknown Address";
                    Record.Error( $"Can't find discovered node for DR.N={designReference}.{nodeNumber} ({nodeStatus})", "Parameter Delivery", outputToDebug: _Trace );
                    return false;
                }
                else
                {
                    // Create the parameters PG to be delivered, and add parameter values for every field
                    // NOTE: This code builds and delivers the entire PG based on the current
                    //       IntendedValues - i.e. fields not included in the deliveriesRequired will also be written
                    var (parametersPGType, parametersPGFieldMetadata) = AVX3ProtocolMap.GetPGAndFieldMetadata( pgn );
                    var parametersPG = Activator.CreateInstance( parametersPGType ) as IParameterGroup;
                    ParameterScope? scope = null;
                    foreach ( var field in parametersPGFieldMetadata )
                    {
                        BaseParameter baseParameter = layoutMap.SystemLayout.SystemOptions.FindParameter( pgn, field.FieldNo, instance, designReference, nodeNumber );
                        if ( scope is null )
                        {
                            scope = baseParameter.Scope;
                        }
                        else
                        {
                            // Check that the scope is the same for all fields in the PG
                            // PENDING: This is not true for JetAxisSetup as two fields are PerPropulsionLine and three are PerNode.
                            //Debug.Assert( scope == parameter.Scope, "All the parameters in a single delivery are required to have the same scope" );
                        }

                        if ( baseParameter is ArrayParameter arrayParameter )
                        {
                            for( int i = 0; i < field.Count; i++ )
                            {
                                parametersPG.SetFieldValue( field.FieldNo, arrayParameter.IntendedPGFieldValue( i ), i );
                            }
                        }
                        else if ( baseParameter is TextParameter textParameter )
                        {
                            for( int i = 0; i < field.Count; i++ )
                            {
                                parametersPG.SetFieldValue( field.FieldNo, textParameter.Value.ElementAt( i ), i );
                            }
                        }
                        else if ( ( baseParameter is IEditableParameter editableParameter ) &&
                                   ( editableParameter.IntendedValue is ISingleFieldParameterValue parameterValue ) )
                        {
                            parametersPG.SetFieldValue( field.FieldNo, parameterValue.IntendedPGFieldValue() );
                        }
                        else
                        {
                            throw new NotSupportedException( "Unexpected parameter type!" );
                        }
                    }

                    var packedParametersPG = new byte[parametersPG.EncodedSize()];
                    parametersPG.Pack( new Packer( packedParametersPG ) );

                    var pgnOffset = (long)pgn - (long)PGNCollection.SystemParametersStart;
                    var parameterFileDesignReference = ParameterFileDesignReference( scope.Value, designReference );
                    var parameterFileNodeNumber = ParameterFileNodeNumber( scope.Value, nodeNumber );
                    var parameterFileInstance = (long)instance;
                    var payloadFields = new PGFieldList()
                    {
                        new PGValueField( AVX3Protocol.ParameterFile.PendingParameterKeyMetadata, pendingParameteKey ),
                        new PGValueField( AVX3Protocol.ParameterFile.ParameterPGNOffsetMetadata, pgnOffset ),
                        new PGValueField( AVX3Protocol.ParameterFile.DesignReferenceMetadata, parameterFileDesignReference ),
                        new PGValueField( AVX3Protocol.ParameterFile.NodeNumberMetadata, parameterFileNodeNumber ),
                        new PGValueField( AVX3Protocol.ParameterFile.InstanceMetadata, parameterFileInstance, instance.ToString() ),
                        new PGBlobField( AVX3Protocol.ParameterFile.ParameterDataMetadata, packedParametersPG ),
                    };
                    Record.Info( $"{pgnOffset} {parameterFileDesignReference} {parameterFileNodeNumber} {parameterFileInstance}", "Parameter Delivery", outputToDebug: _Trace );

                    // Deliver to the backup stores as well
                    var newParameterPG = new ParameterPGID( pgnOffset,
                                                            parameterFileDesignReference,
                                                            parameterFileNodeNumber,
                                                            parameterFileInstance );
                    if ( !uniqueParameterPGs.Exists( entry => ( entry.Equals( newParameterPG ) ) ) )
                    {
                        // For each unique parameter PG, we need to deliver to the backup store providers if not already allocated.
                        foreach ( var backupStore in layoutMap.SystemLayout.ParameterBackupStores.SkipWhile( store => ( store.ProviderReference.Item.ReferenceNumber == designReference.BaseValue ) &&
                                                                                                                      ( store.NodeNumber == nodeNumber ) ) )
                        {
                            var backupStoreNode = LiveControlSystemService.DiscoveredNodeFrom( new DesignReference( backupStore.ProviderReference.Item.ReferenceNumber ), backupStore.NodeNumber );
                            deliveryAddresses.Add( backupStoreNode?.VisibleNetworkInterface?.CurrentAddress );
                        }

                        uniqueParameterPGs.Add( newParameterPG );
                    }
                    else if ( layoutMap.SystemLayout.ParameterBackupStores.Any( store => ( store.ProviderReference.Item.ReferenceNumber == designReference.BaseValue ) &&
                                                                                         ( store.NodeNumber == nodeNumber ) ) )
                    {
                        Record.Info( $"ParameterFile {pgn} has already been delivered to DR{designReference}.{nodeNumber} as backup. Skipping", "Parameter Delivery", outputToDebug: _Trace );
                        // No need to do any deliveries for this placement!
                        deliveryAddresses.Clear();
                    }
                    else
                    {
                        Record.Info( $"ParameterFile {pgn} has already been delivered to backup stores", "Parameter Delivery", outputToDebug: _Trace );
                    }

                    foreach ( var deliveryAddress in deliveryAddresses )
                    {
                        var deliveryResult = NetworkOperationService.Deliver( (uint)PGNumber.PGNParameterFile, payloadFields, deliveryAddress, 3000 );
                        if ( deliveryResult == PGNBasedOperationResult.Successful )
                        {
                            Record.Info( $"ParameterFile for {pgn} placement DR{designReference}.{nodeNumber} delivered to address={deliveryAddress}", "Parameter Delivery", outputToDebug: _Trace );
                        }
                        else
                        {
                            Record.Error( $"{deliveryResult} ParameterFile delivery for {pgn} placement DR{designReference}.{nodeNumber} to address={deliveryAddress}", "Parameter Delivery", outputToDebug: _Trace );
                            return false;
                        }
                    }

                }
            }

            return true;
        }

        private static long ParameterFileDesignReference( ParameterScope scope, DesignReference designReference )
        {

            if ( scope == ParameterScope.Global )
            {
                // Global parameters will have 'None' DesignReference.
                // This is what makes are the placements for this PG across multiple nodes 'the same' - i.e. the
                // resulting NV fileId is the same across many node, which means the backup nodes only need to
                // store a single instance.
                return (long) DesignReference.Values.None;
            }
            else
            {
                // Not Global. We need the real Design Reference.
                return designReference.BaseValue;
            }

        }
        private static long ParameterFileNodeNumber( ParameterScope scope, uint nodeNumber )
        {
            if ( scope == ParameterScope.PerNode )
            {
                // Per Node -> We need the correct node number.
                return nodeNumber;
            }
            else
            {
                // This is what makes are the placements for this PG across multiple nodes 'the same' - i.e. the
                // resulting NV fileId is the same across many node, which means the backup nodes only need to
                // store a single instance.
                return (long) NodeNumber.Values.Invalid;
            }
        }
    }

}
