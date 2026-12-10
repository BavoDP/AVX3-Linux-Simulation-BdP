using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Linq;
using System.Runtime.Versioning;
using System.Windows.Controls;

using HamJet.MVVM.ViewModel;

using ZedGraph;

namespace HamJet.MVVM.ViewResources.CustomControls
{
    public abstract class BaseGraphControl : UserControl
    {
        protected struct YAxisMapping
        {
            public int Index;
            public HamJet.MVVM.ViewModel.YAxisLocation Location;
            public ZedGraph.Axis YAxis;
        }


        protected Dictionary< HamJet.MVVM.ViewModel.YAxisViewModel, YAxisMapping > _yAxisMap;
        protected Dictionary<string, LineItem> _lineItems;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BaseGraphControl()
        {
            _yAxisMap = new Dictionary<ViewModel.YAxisViewModel, YAxisMapping>();
        }

        // This needs to be called by the derived class constructot AFTER it has called
        // InitializeComponent so that the Control is available
        [SupportedOSPlatform("windows")]
        protected void InitialiseBaseGraph()
        {
            this.SetInteractionAllowed( true );

            this.Control.BorderStyle = System.Windows.Forms.BorderStyle.None;
            this.Control.GraphPane = new GraphPane();
            this.Control.GraphPane.IsBoundedRanges = true;
            this.Control.GraphPane.Border.Width = 0;
            this.Control.GraphPane.Border.IsVisible = false;

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public abstract ZedGraphControl Control { get; }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        protected void InitialiseGraph( BaseGraphViewModel graph )
        {
            // Initialise graph

            var graphPane = this.Control.GraphPane;

            // Remove any existing curves
            graphPane.CurveList.Clear();

            if ( graph != null )
            {
                if ( graph.DisplayName != "" )
                {
                    graphPane.Title.Text = graph.DisplayName;
                }

                graph.YAxis.PropertyChanged += this.OnAxisPropertyChanged;
                graph.XAxis.PropertyChanged += this.OnAxisPropertyChanged;

                this.SyncAxisProperties( graph.XAxis, graphPane.XAxis );
                this.SyncAxisProperties( graph.YAxis, graphPane.YAxis );

                _yAxisMap[graph.YAxis] = new YAxisMapping { Index = 0, Location = YAxisLocation.Left, YAxis = graphPane.YAxis };

                graphPane.Legend.Border = new ZedGraph.Border( false, Color.Black, 0 );
                graphPane.Chart.Fill = ( graph.BackgroundColour == null ) ? new Fill() : new Fill( graph.BackgroundColour.GetValueOrDefault() );
                _lineItems = new Dictionary<string, LineItem>();

                if ( graph.YAxis.IsText )
                {
                    // Setup Y2 Axis to show text labels and hide Y1 axies
                    graphPane.Y2Axis.Type = AxisType.Text;
                    graphPane.Y2Axis.Scale.TextLabels = graph.YAxis.AxisLabel;
                    graphPane.Y2Axis.Scale.Min = graph.YAxis.Min;
                    graphPane.Y2Axis.Scale.Max = graph.YAxis.Max;
                    graphPane.Y2Axis.Scale.MajorStep = 1.0;
                    graphPane.Y2Axis.Scale.MinorStep = 1.0;
                    graphPane.Y2Axis.Scale.Format = "0";
                    graphPane.Y2Axis.IsVisible = true;
                    graphPane.YAxis.IsVisible = false;
                    graphPane.AxisChange();
                }
            }
        }

        [SupportedOSPlatform("windows")]
        protected void AddSeries( ISeriesViewModel series, IPointList points )
        {

            LineItem lineItem = this.Control.GraphPane.AddCurve( series.Label, points, series.Colour, (SymbolType)series.MarkerStyle );
            lineItem.Line.Style = series.LineStyle ?? System.Drawing.Drawing2D.DashStyle.Solid;
            lineItem.Line.Width = series.LineWidth;
            if ( series.LineWidth == 0 )
            {
                lineItem.Line.IsVisible = false;
            }
            lineItem.Line.SmoothTension = 0.0F;
            lineItem.Line.IsSmooth = true;
            lineItem.Line.IsAntiAlias = true;
            if ( series.FillColour != null )
            {
                if ( series.LineWidth != 0 )
                {
                    lineItem.Line.Fill = new Fill( series.FillColour.GetValueOrDefault() );
                }
                lineItem.Symbol.Fill = new Fill( series.FillColour.GetValueOrDefault() );
                lineItem.Symbol.Fill.Type = FillType.Solid;
            }
            // The default Zedgraph marker size is 7, which is fairly small.
            // Our default MarkerSize is 2 to be the same as the default LineWidth - we scale this to 8 in ZedGraph terms
            lineItem.Symbol.Size = series.MarkerSize * 4;
            if ( series.MarkerSize == 0 )
            {
                lineItem.Symbol.IsVisible = false;
            }
            _lineItems[series.Label] = lineItem;


            // Figure out which Y Axis this series should be drawn on.
            // ZedGraph Graph Panes automatically have a YAxis (on the left) and a Y2Axis (on the right)
            // Additional left and right axes can be added by adding them to the GraphPane.YAxisList or GraphPane.Y2AxisList
            // Which axis to use is specifed by setting the YAxisIndex and IsY2Axis properties on the LineItem.
            // The  _yAxisMap is used to map between YAxisViewModel references and ZedGraph axes.
            YAxisMapping axisMapping;
            if ( !_yAxisMap.ContainsKey( series.YAxis ) )
            {
                // New axis - create a mapping for it
                axisMapping = new YAxisMapping();
                axisMapping.Location = series.YAxis.Location;
                // Find the next free index for this Location (left / right)
                var indicesForLocation = ( from map in _yAxisMap.Values where map.Location == series.YAxis.Location select map.Index );
                axisMapping.Index = ( indicesForLocation.Count() > 0 ) ? indicesForLocation.Max() + 1 : 0;

                // Find or create the associated ZedGraph axis
                ZedGraph.Axis axis;
                if ( axisMapping.Index == 0 )
                {
                    // Index 0 - use the axis created by GraphPane
                    if ( axisMapping.Location == YAxisLocation.Right )
                    {
                        axis = this.Control.GraphPane.Y2Axis;
                    }
                    else
                    {
                        // Shouldn't get here as this is the main Axis!
                        axis = this.Control.GraphPane.YAxis;
                    }
                }
                else
                {
                    // Non-zero index so this is an additional axis. Need to create it by adding it to the
                    // YAxisList / Y2AxisList
                    if ( axisMapping.Location == YAxisLocation.Right )
                    {
                        axisMapping.Index = this.Control.GraphPane.Y2AxisList.Add( series.YAxis.Title );
                        axis = this.Control.GraphPane.Y2AxisList[axisMapping.Index];
                    }
                    else
                    {
                        axisMapping.Index = this.Control.GraphPane.YAxisList.Add( series.YAxis.Title );
                        axis = this.Control.GraphPane.YAxisList[axisMapping.Index];
                    }
                }

                axis.IsVisible = true;
                // Initialise the properties of the ZedGraphAxis based on the YAxisViewModel
                this.SyncAxisProperties( series.YAxis, axis );

                axisMapping.YAxis = axis;
                _yAxisMap[series.YAxis] = axisMapping;

                series.YAxis.PropertyChanged += this.OnAxisPropertyChanged;
            }
            else
            {
                axisMapping = _yAxisMap[series.YAxis];
            }

            // Tell the LineItem to use the appropriate YAxis
            lineItem.IsY2Axis = ( axisMapping.Location == YAxisLocation.Right );
            lineItem.YAxisIndex = axisMapping.Index;

            this.Control.AxisChange();
        }

        [SupportedOSPlatform("windows")]
        private void SyncAxisProperties( AxisViewModel axisViewModel, Axis axis )
        {
            axis.Title.Text = axisViewModel.Title;
            if ( axisViewModel is XAxisViewModel )
            {
                axis.Scale.MinGrace = 0.0;
                axis.Scale.MaxGrace = 0.0;
            }
            else
            {
                axis.Scale.MinGrace = 0.01;
                axis.Scale.MaxGrace = 0.01;
            }
            axis.MajorGrid.IsVisible = false;
            axis.AxisGap = 1;
            axis.Color = axisViewModel.Color;
            axis.Scale.FontSpec.FontColor = axisViewModel.Color;
            axis.Title.FontSpec.FontColor = axisViewModel.Color;

            if ( axisViewModel.AutoScale )
            {
                axis.Scale.MinAuto = true;
                axis.Scale.MaxAuto = true;
            }
            else
            {
                axis.Scale.Min = axisViewModel.Min;
                axis.Scale.Max = axisViewModel.Max;
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        private void OnAxisPropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            if ( sender is YAxisViewModel yAxisViewModel )
            {
                if ( _yAxisMap.ContainsKey( yAxisViewModel ) )
                {
                    Axis axis = _yAxisMap[yAxisViewModel].YAxis;
                    this.SyncAxisProperties( yAxisViewModel, axis );
                }
            }
            else if ( sender is XAxisViewModel xAxisViewModel )
            {
                this.SyncAxisProperties( xAxisViewModel, this.Control.GraphPane.XAxis );
            }
            else
            {
                // Don't care
            }
        }

        [SupportedOSPlatform("windows")]
        protected void SetInteractionAllowed( bool isAllowed )
        {
            this.Control.IsEnableVEdit = false;
            if ( isAllowed )
            {
                this.Control.IsEnableVPan = true;
                this.Control.IsEnableZoom = true;
                this.Control.IsEnableHPan = true;
            }
            else
            {
                this.Control.IsEnableVPan = false;
                this.Control.IsEnableZoom = false;
                this.Control.IsEnableHPan = false;
            }
        }
    }
}

