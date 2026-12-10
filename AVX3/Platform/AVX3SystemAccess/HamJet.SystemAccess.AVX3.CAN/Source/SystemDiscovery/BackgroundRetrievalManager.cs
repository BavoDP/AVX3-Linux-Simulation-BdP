using System.Collections.Generic;

using HamJet.Models.Support;
using HamJet.Diagnostics.System;
using HamJet.Diagnostics.App;
using HJProtocol = HamJet.Protocols.HJProtocol;
using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using HamJet.Models.SystemModels.AVX3;
using HamJet.SystemAccess.AVX3.NetworkAccess;
using System.Runtime.CompilerServices;

namespace HamJet.SystemAccess.AVX3.NetworkDiscovery
{

    public static class BackgroundRetrievalManager
    {
        private static readonly string _LogCategory = "Data Retrieval";


        // Priority order for retrieving node items.
        // Note that Diagnostics have their own retrieval priority indexed from
        // zero which comes from the xml definition - this is added to RetrievalPriority.Diagnostics
        // so that a Diagnostic with a priority defined to be 1 in the xml will have retrieval priority 6
        // and so on.
        enum RetrievalPriority
        {
            NodeRecords = 1,
            Properties = 2,
            FaultReasons = 3,
            Adjustments = 4,
            Measurements = 5,
            Diagnostics = 6,
        }

        private const uint _BackgroundRetrievalRetryCount = 10;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Should be set when a Vessel Interactor is opened, and forced false when a Vessel Interactor is closed
        public static bool LayoutDependentRetrievalIsEnabled { get; set; } = false;

        // Used to stop all retrieval occuring - use at will but always leave enables once relevant tasks are complete
        public static bool AllRetrievalIsEnabled { get; set; } = true;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void BeginLayoutIndependentNodeDataRetrieval( IEnumerable<DiscoveredNode> nodeList )
        {
            if ( AllRetrievalIsEnabled )
            {

                Record.Info( "LayoutIndependent NodeData Retrieval - Starting...", _LogCategory );

                RetrieveNodeProperties( nodeList );
                RetrieveFaultReasons( nodeList );
                RetrieveNodeDiagnostics( nodeList );
            }
        }

        public static void BeginLayoutDependentNodeDataRetrieval()
        {
            BeginLayoutDependentNodeDataRetrieval( LiveControlSystemService.DiscoveredSystem.DiscoveredNodes );
        }

        public static void BeginLayoutDependentNodeDataRetrieval( IEnumerable<DiscoveredNode> nodeList )
        {
            if ( AllRetrievalIsEnabled && LayoutDependentRetrievalIsEnabled )
            {
                // Retrieve node records first as for pre-CAP S2 systems they are used to populate the
                // retrieved values for parameters. But only retrieve node records if the system has
                // at least been partially bound.
                if ( LiveControlSystemService.IsPartiallyBound )
                {
                    Record.Info( "LayoutDependent NodeData Retrieval - Starting...", _LogCategory );
                    RetrieveNodeRecords( nodeList );
                    ParameterService.Instance.PerformRetrievals();
                    ParameterService.Instance.EnableBackgroundRetrievals();
                }
                else
                {
                    Record.Info( "LayoutDependent NodeData Retrieval - Can't start: Not Bound!", _LogCategory );
                }
            }
            else
            {
                Record.Info( "LayoutDependent NodeData Retrieval - Can't start: Not Enabled!", _LogCategory );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private static void RetrieveNodeProperties( IEnumerable<DiscoveredNode> nodeList )
        {
            Dictionary<DiscoveredNode, IEnumerator<PGNBasedDataItem>> nodePropertyEnumerators = new Dictionary<DiscoveredNode, IEnumerator<PGNBasedDataItem>>();

            foreach ( var node in nodeList )
            {
                if ( node.Unit.UnitType != Types.AVX3Types.UnitType.Unknown )
                {
                    nodePropertyEnumerators[node] = node.Properties.GetEnumerator();
                }
            }
            RetrieveNodeItems( nodePropertyEnumerators, RetrievalPriority.Properties );
        }

        private static void RetrieveFaultReasons( IEnumerable<DiscoveredNode> nodeList )
        {
            foreach ( var node in nodeList )
            {
                // PENDING - TODO
            }
        }

        private static void RetrieveNodeRecords( IEnumerable<DiscoveredNode> nodeList )
        {
            foreach ( var node in nodeList )
            {
                if ( node.Unit.UnitType != Types.AVX3Types.UnitType.Unknown )
                {
                    LiveControlSystemService.RetrieveNodeRecord( node, false, (int)RetrievalPriority.NodeRecords );
                }
            }
        }

        private static void RetrieveNodeAdjustments( IEnumerable<DiscoveredNode> nodeList )
        {
            Dictionary<DiscoveredNode, IEnumerator<PGNBasedDataItem>> nodeAdjustmentEnumerators = new Dictionary<DiscoveredNode, IEnumerator<PGNBasedDataItem>>();

            foreach ( var node in nodeList )
            {
                if ( node.Unit.UnitType != Types.AVX3Types.UnitType.Unknown )
                {
                    nodeAdjustmentEnumerators[node] = node.Adjustments.GetEnumerator();
                }
            }
            RetrieveNodeItems( nodeAdjustmentEnumerators, RetrievalPriority.Adjustments );
        }

        private static void RetrieveNodeDiagnostics( IEnumerable<DiscoveredNode> nodeList )
        {
            Dictionary<DiscoveredNode, IEnumerator<Diagnostic>> nodeDiagnosticEnumerators = new Dictionary<DiscoveredNode, IEnumerator<Diagnostic>>();

            bool moreToDo = true;

            foreach ( var node in nodeList )
            {
                if ( node.Unit.UnitType != Types.AVX3Types.UnitType.Unknown )
                {
                    if ( ( node.Diagnostics != null ) &&
                         ( node.Diagnostics.AllDiagnositcs != null ) )
                    {
                        List<Diagnostic> nodeDiagnostics = new List<Diagnostic>( node.Diagnostics.AllDiagnositcs );
                        // PENDING - This won't currently include any source diagnostics because
                        // those only get instantiated once we've figured out the instance codes
                        // which at the moment happens in the DiscoveredXXXNodeItemGroup classes
                        nodeDiagnosticEnumerators[node] = nodeDiagnostics.GetEnumerator();
                        moreToDo |= nodeDiagnosticEnumerators[node].MoveNext();
                    }
                }
            }

            while ( moreToDo )
            {
                moreToDo = false;
                foreach ( var node in nodeList )
                {
                    NetworkInterface networkInterface = node.VisibleNetworkInterface;
                    if ( networkInterface != null )
                    {
                        if ( nodeDiagnosticEnumerators.ContainsKey( node ) )
                        {
                            Diagnostic diagnostic = nodeDiagnosticEnumerators[node].Current;
                            if ( ( diagnostic != null ) && ( diagnostic.DoBackgroundRetrieval ) && ( diagnostic.BackgroundRetrievalPriority >= 0 ) )
                            {
                                int priority = diagnostic.BackgroundRetrievalPriority + (int)RetrievalPriority.Diagnostics;
                                DiagnosticsService.Retrieve( diagnostic, networkInterface.CurrentAddress, priority, false, maxRetryCount: _BackgroundRetrievalRetryCount );
                            }
                            moreToDo |= nodeDiagnosticEnumerators[node].MoveNext();
                        }
                    }
                }
            }
        }

        private static void RetrieveNodeItems( Dictionary<DiscoveredNode, IEnumerator<PGNBasedDataItem>> nodeItemEnumerators, RetrievalPriority priority )
        {
            bool moreToDo = true;
            foreach ( var node in nodeItemEnumerators.Keys )
            {
                if ( node.Unit.UnitType != Types.AVX3Types.UnitType.Unknown )
                {
                    moreToDo |= nodeItemEnumerators[node].MoveNext();
                }
            }
            while ( moreToDo )
            {
                moreToDo = false;
                foreach ( var node in nodeItemEnumerators.Keys )
                {
                    if ( nodeItemEnumerators[node].Current != null )
                    {
                        RetrieveNodeItem( node, nodeItemEnumerators[node].Current, priority );
                        moreToDo |= nodeItemEnumerators[node].MoveNext();
                    }
                }
            }
        }

        private static void RetrieveNodeItem( DiscoveredNode node, PGNBasedDataItem item, RetrievalPriority priority )
        {
            NetworkInterface networkInterface = node.VisibleNetworkInterface;
            PGFieldList selectionFields = null;

            if ( networkInterface != null )
            {
                // Build fields if needed depended on the PGNBasedDataItem
                // PENDING - It would be better if PGNBasedDataItems knew how to encode their own fields.
                // This is a little tricky as sometimes it depends on context, but most of the time there
                // is only one behaviour, and the in other cases the context could be set when the PGNBasedDataItem is constructed.
                if ( item is Label )
                {
                    selectionFields = new PGFieldList();
                    var labelProperty = item as Label;
                    selectionFields.Add( new PGValueField( HJProtocol.Label.LabelTypeMetadata, (long)labelProperty.Type, labelProperty.Type.ToString() ) );
                }
                else if ( item is AxisMeasurements )
                {
                    selectionFields = new PGFieldList();
                    var axisMeasurements = item as AxisMeasurements;
                    selectionFields.Add( new PGValueField( AVX3Protocol.JetSetupAxisMeasurements.AxisMetadata, (long)axisMeasurements.Axis.Value, axisMeasurements.Axis.Value.ToString() ) );

                }
                NetworkAccessService.Retrieve( item, networkInterface.CurrentAddress, selectionFields, priority: (int)priority, maxRetryCount: _BackgroundRetrievalRetryCount );
            }
        }
    }
}
