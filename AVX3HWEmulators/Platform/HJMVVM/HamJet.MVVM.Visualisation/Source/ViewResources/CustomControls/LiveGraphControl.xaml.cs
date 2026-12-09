using HamJet.Diagnostics.App;
using HamJet.MVVM.ViewModel;
using System;
using System.Collections.Generic;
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
    /// Interaction logic for LiveGraphControl.xaml
    /// </summary>
    public partial class LiveGraphControl : BaseGraphControl
    {

        private const int _UpdatePeriodInMilliseconds = 500;

        private LiveGraphViewModel _graph;

        private bool _isRunning;
        private double _latestTimeDelta;

        private Timer _graphUpdateTimer;
        private bool _changeSinceLastUpdate;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        public LiveGraphControl()
        {
            InitializeComponent();
            this.InitialiseBaseGraph();

            this.LayoutRoot.DataContext = this;

            // Set up graph axis update timer
            _graphUpdateTimer = new Timer( LiveGraphControl._UpdatePeriodInMilliseconds );
            _graphUpdateTimer.Elapsed += this.OnGraphUpdateTimerElapsed;

            _isRunning = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public override ZedGraphControl Control => this.ZGraphControl;

        [SupportedOSPlatform("windows")]
        public LiveGraphViewModel Graph
        {
            get => (LiveGraphViewModel) GetValue( GraphProperty );
            // Note that this setter does NOT get called when the property
            // is bound to a ViewModel object - XAML does some lower level magic
            // So instead of responding to the Set here, we attach the OnGraphChanged callback to the DependencyProperty
            set => SetValue( GraphProperty, value );
        }

        [SupportedOSPlatform("windows")]
        private static void OnGraphChanged( DependencyObject dependencyObject, DependencyPropertyChangedEventArgs args )
        {
            // https://docs.microsoft.com/en-us/dotnet/api/system.windows.propertychangedcallback?redirectedfrom=MSDN&view=netframework-4.7.2
            if ( dependencyObject is LiveGraphControl liveGraphControl )
            {
                liveGraphControl.RemoveHandlers( args.OldValue as LiveGraphViewModel );
                liveGraphControl._graph = args.NewValue as LiveGraphViewModel;
                liveGraphControl.AddHandlers( liveGraphControl._graph );
                liveGraphControl.InitialiseGraph( liveGraphControl._graph );

                if ( liveGraphControl._graph != null)
                {
                    foreach ( var series in liveGraphControl._graph.SeriesCollection )
                    {
                        liveGraphControl.AddSeries( series );
                    }

                    if ( liveGraphControl._graph.IsRunning )
                    {
                        liveGraphControl.GraphStarted();
                    }
                }
                else
                {
                    liveGraphControl.GraphStopped();
                }
                liveGraphControl.ZGraphControl.Refresh();
            }
        }

        [SupportedOSPlatform("windows")]
        public static readonly DependencyProperty GraphProperty =
            DependencyProperty.Register( "Graph",
                                         typeof( LiveGraphViewModel ),
                                         typeof( LiveGraphControl ),
                                         new PropertyMetadata( new PropertyChangedCallback( LiveGraphControl.OnGraphChanged ) )
                                         );


        ///////////////////////////////////////////////////////////////////////
        // Private Routinges
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        private void AddSeries( LiveSeriesViewModel series )
        {
            if ( series != null )
            {
                // Make the a RollingPointList of size 1.5 x the number of points we expect to be in range at any time.
                var emptyPointPairList = new RollingPointPairList( (int) ( ( _graph.XAxis.Max - _graph.XAxis.Min ) / _graph.ExpectedUpdatePeriod * 1.5 ) );

                this.AddSeries( series, emptyPointPairList );
            }
        }

        [SupportedOSPlatform("windows")]
        private void AddHandlers( LiveGraphViewModel graph )
        {
            if ( graph != null )
            {
                graph.PropertyChanged += this.OnGraphPropertyChanged;
                ((INotifyCollectionChanged) graph.SeriesCollection).CollectionChanged += this.OnGraphSeriesCollectionChanged;
                foreach ( LiveSeriesViewModel series in graph.SeriesCollection )
                {
                    series.PropertyChanged += this.OnSeriesPropertyChanged;
                }
            }
        }

        [SupportedOSPlatform("windows")]
        private void RemoveHandlers( LiveGraphViewModel graph )
        {
            if ( graph != null )
            {
                graph.PropertyChanged -= this.OnGraphPropertyChanged;
                (( INotifyCollectionChanged) graph.SeriesCollection).CollectionChanged -= this.OnGraphSeriesCollectionChanged;
                foreach ( LiveSeriesViewModel series in graph.SeriesCollection )
                {
                    series.PropertyChanged -= this.OnSeriesPropertyChanged;
                }
            }
        }

        [SupportedOSPlatform("windows")]
        private void GraphStarted()
        {
            // Clear out any old points
            foreach( var line in _lineItems.Values )
            {
                if ( line.Points is RollingPointPairList points )
                {
                    points.Clear();
                }
            }
            _isRunning = true;
            _graphUpdateTimer.Start();
        }

        private void GraphStopped()
        {
            _isRunning = false;
            _graphUpdateTimer.Stop();
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        private void OnGraphPropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            // Ensure that we handle the PropertyChanged on the correct dispatcher thread
            // for this control - this will generally be the UI (Main) thread.
            this.Dispatcher.Invoke( new Action( () =>
            {
                if ( sender == this.Graph )
                {
                    // Handle Stopped, start
                    if ( args.PropertyName == nameof( this.Graph.IsRunning ) )
                    {
                        if ( this.Graph.IsRunning )
                        {
                            GraphStarted();
                        }
                        else
                        {
                            GraphStopped();
                        }
                    }
                }
            } ) );
        }

        [SupportedOSPlatform("windows")]
        private void OnGraphSeriesCollectionChanged( object sender, NotifyCollectionChangedEventArgs args )
        {
            // Handle series that have been removed
            foreach ( LiveSeriesViewModel series in args.OldItems )
            {
                series.PropertyChanged -= this.OnSeriesPropertyChanged;
                if ( _lineItems.ContainsKey( series.Label ) )
                {
                    this.ZGraphControl.GraphPane.CurveList.Remove( _lineItems[series.Label] );
                }
            }
            // Handle series that have been added
            foreach ( LiveSeriesViewModel series in args.NewItems )
            {
                series.PropertyChanged += this.OnSeriesPropertyChanged;
                this.AddSeries( series );
            }
        }

        [SupportedOSPlatform("windows")]
        private void OnSeriesPropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            if ( sender is LiveSeriesViewModel series )
            {
                // Handle a new point added - only if graph is actually running
                if ( ( args.PropertyName == nameof( series.LatestPoint ) ) && ( _isRunning ) )
                {
                    if ( _lineItems.ContainsKey( series.Label ) )
                    {
                        LineItem line = _lineItems[series.Label];

                        if ( line != null )
                        {
                            // Add a new point
                            PointPair newValuePair = new PointPair( series.LatestPoint.X, series.LatestPoint.Y );

                            line.AddPoint( newValuePair );

                            _latestTimeDelta = series.LatestPoint.X;
                            _changeSinceLastUpdate = true;
                        }
                    }
                }
            }
        }

        [SupportedOSPlatform("windows")]
        private void OnGraphUpdateTimerElapsed( object sender, ElapsedEventArgs e )
        {
            if ( _changeSinceLastUpdate && ( this.ZGraphControl?.GraphPane != null ) )
            {
                // Give ZedGraph new scale to match the new data
                double minTime;
                if ( _latestTimeDelta > _graph.XAxis.Max )
                {
                    minTime = _latestTimeDelta - _graph.XAxis.Max;
                }
                else
                {
                    minTime = 0.0;
                }

                try
                {
                    this.ZGraphControl.GraphPane.XAxis.Scale.Min = minTime;

                    this.ZGraphControl.GraphPane.XAxis.Scale.Max = _latestTimeDelta;

                    // Tell ZedGraph to change its axis to match the new data
                    // and to redraw.
                    this.ZGraphControl.AxisChange();
                    this.ZGraphControl.Invalidate();
                }
                catch ( Exception exception )
                {
                    Record.Exception( exception );
                }

                _changeSinceLastUpdate = false;
            }
        }

    }
}

