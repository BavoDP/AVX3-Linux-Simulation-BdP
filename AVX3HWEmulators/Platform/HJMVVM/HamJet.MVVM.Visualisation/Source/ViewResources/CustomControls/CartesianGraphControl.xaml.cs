using HamJet.MVVM.ViewModel;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Collections.Specialized;
using System.ComponentModel;
using System.Drawing;
using System.Linq;
using System.Runtime.Versioning;
using System.Timers;
using System.Windows;
using System.Windows.Controls;
using ZedGraph;

namespace HamJet.MVVM.ViewResources.CustomControls
{
    /// <summary>
    /// Interaction logic for CartesianGraphControl.xaml
    /// </summary>
    public partial class CartesianGraphControl : BaseGraphControl
    {
        private class LineSeriesZedGraphAdapter : IPointList
        {
            private ILineSeriesViewModel _orderedSeries;

            public LineSeriesZedGraphAdapter( ILineSeriesViewModel orderedSeries )
            {
                _orderedSeries = orderedSeries;

            }
            [SupportedOSPlatform("windows")]
            public PointPair this[int index] => new PointPair( _orderedSeries.Points[index].X.Value, _orderedSeries.Points[index].Y.Value );

            public int Count => _orderedSeries.Points.Count;

            public object Clone()
            {
                throw new NotImplementedException();
            }
        }
        private CartesianGraphViewModel _graph;

        private Dictionary<Collection<HamJet.MVVM.ViewModel.Point>, PointPairList> _pointPairListLookup;


        private Timer _graphUpdateTimer;
        private const int _UpdateDelayMilliseconds = 500;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        public CartesianGraphControl()
        {
            InitializeComponent();
            this.InitialiseBaseGraph();

            _pointPairListLookup = new Dictionary<Collection<HamJet.MVVM.ViewModel.Point>, PointPairList>();

            this.LayoutRoot.DataContext = this;

            // Set up graph axis update timer
            _graphUpdateTimer = new Timer( _UpdateDelayMilliseconds );
            _graphUpdateTimer.AutoReset = false;
            _graphUpdateTimer.Elapsed += this.OnGraphUpdateTimerElapsed;
            _graphUpdateTimer.Enabled = false;
        }

        [SupportedOSPlatform("windows")]
        private void OnGraphUpdateTimerElapsed( object sender, ElapsedEventArgs e )
        {
            this.ZGraphControl.AxisChange();
            this.ZGraphControl.Invalidate();
            _graphUpdateTimer.Enabled = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override ZedGraphControl Control => this.ZGraphControl;

        [SupportedOSPlatform("windows")]
        public CartesianGraphViewModel Graph
        {
            get => (CartesianGraphViewModel) GetValue( GraphProperty );
            // Note that this setter does NOT get called when the property
            // is bound to a ViewModel object - XAML does some lower level magic
            // So instead of responding to the Set here, we attach the OnGraphChanged callback to the DependencyProperty
            set => SetValue( GraphProperty, value );
        }

        [SupportedOSPlatform("windows")]
        private static void OnGraphChanged( DependencyObject dependencyObject, DependencyPropertyChangedEventArgs args )
        {
            // https://docs.microsoft.com/en-us/dotnet/api/system.windows.propertychangedcallback?redirectedfrom=MSDN&view=netframework-4.7.2
            if ( dependencyObject is CartesianGraphControl cartesianGraphControl )
            {
                cartesianGraphControl.RemoveHandlers( args.OldValue as CartesianGraphViewModel );
                cartesianGraphControl._graph = args.NewValue as CartesianGraphViewModel;
                cartesianGraphControl.AddHandlers( cartesianGraphControl._graph );
                cartesianGraphControl.InitialiseGraph( cartesianGraphControl._graph );

                if ( cartesianGraphControl._graph != null )
                {
                    foreach ( var series in cartesianGraphControl._graph.SeriesCollection )
                    {
                        cartesianGraphControl.AddSeries( series );
                    }
                }
                cartesianGraphControl.ZGraphControl.Refresh();
            }
        }

        [SupportedOSPlatform("windows")]
        public static readonly DependencyProperty GraphProperty =
            DependencyProperty.Register( "Graph",
                                         typeof( CartesianGraphViewModel ),
                                         typeof( CartesianGraphControl ),
                                         new PropertyMetadata( new PropertyChangedCallback( CartesianGraphControl.OnGraphChanged ) )
                                         );


        ///////////////////////////////////////////////////////////////////////
        // Private Routinges
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        private void AddSeries( ILineSeriesViewModel series )
        {
            if ( series != null )
            {
                this.AddSeries( series, new LineSeriesZedGraphAdapter( series ) );

                series.CollectionChangedHandler += this.OnSeriesPointCollectionChanged;
                foreach( var point in series.Points )
                {
                    point.X.PropertyChanged += PointValueChanged;
                    point.Y.PropertyChanged += PointValueChanged;
                }
            }
        }

        [SupportedOSPlatform("windows")]
        private void RemoveSeries( ILineSeriesViewModel series )
        {
            if ( series != null )
            {
                this.ZGraphControl.GraphPane.CurveList.Remove( _lineItems[series.Label] );

                series.CollectionChangedHandler -= this.OnSeriesPointCollectionChanged;
                foreach( var point in series.Points )
                {
                    point.X.PropertyChanged -= PointValueChanged;
                    point.Y.PropertyChanged -= PointValueChanged;
                }
            }
        }

        [SupportedOSPlatform("windows")]
        private void AddHandlers( CartesianGraphViewModel graph )
        {
            if ( graph != null )
            {
                ((INotifyCollectionChanged) graph.SeriesCollection).CollectionChanged += this.OnGraphSeriesCollectionChanged;
                // Adding Series handlers is handled in AddSeries
            }
        }

        [SupportedOSPlatform("windows")]
        private void RemoveHandlers( CartesianGraphViewModel graph )
        {
            if ( graph != null )
            {
                (( INotifyCollectionChanged) graph.SeriesCollection).CollectionChanged -= this.OnGraphSeriesCollectionChanged;
                foreach ( ILineSeriesViewModel series in graph.SeriesCollection )
                {
                    series.CollectionChangedHandler -= this.OnSeriesPointCollectionChanged;
                    foreach( var point in series.Points )
                    {
                        point.X.PropertyChanged -= PointValueChanged;
                        point.Y.PropertyChanged -= PointValueChanged;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

        [SupportedOSPlatform("windows")]
        private void OnGraphSeriesCollectionChanged( object sender, NotifyCollectionChangedEventArgs args )
        {
            // Handle series that have been removed
            foreach ( ILineSeriesViewModel series in args.OldItems )
            {
                this.RemoveSeries( series );
            }
            // Handle series that have been added
            foreach ( ILineSeriesViewModel series in args.NewItems )
            {
                this.AddSeries( series );
            }
            this.ScheduleUpdate();
        }

        private void OnSeriesPointCollectionChanged( object sender, NotifyCollectionChangedEventArgs args )
        {
            // Handle points that have been removed
            if ( args.OldItems != null )
            {
                foreach ( HamJet.MVVM.ViewModel.Point point in args.OldItems )
                {
                    point.X.PropertyChanged -= PointValueChanged;
                    point.Y.PropertyChanged -= PointValueChanged;

                }
            }
            // Handle points that have been added
            if ( args.NewItems != null )
            {
                foreach ( HamJet.MVVM.ViewModel.Point point in args.NewItems )
                {
                    point.X.PropertyChanged += PointValueChanged;
                    point.Y.PropertyChanged += PointValueChanged;

                }
            }
            this.ScheduleUpdate();
        }

        private void ScheduleUpdate()
        {
            if (!_graphUpdateTimer.Enabled)
            {
                _graphUpdateTimer.Enabled = true;
            }
        }

        private void PointValueChanged( object sender, PropertyChangedEventArgs e )
        {
            this.ScheduleUpdate();
        }
    }
}

