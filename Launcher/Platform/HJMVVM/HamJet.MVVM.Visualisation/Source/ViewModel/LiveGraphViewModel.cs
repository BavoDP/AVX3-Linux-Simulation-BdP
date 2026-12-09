using System.Collections.ObjectModel;
using System.Drawing;
using System.Linq;

namespace HamJet.MVVM.ViewModel
{
    public class LiveGraphViewModel : BaseGraphViewModel
    {
        private ObservableCollection<LiveSeriesViewModel> _seriesCollection;

        private bool _isRunning;
        private bool _isPaused;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        // If the y axis range is not specified the graph will use auto scaling
        public LiveGraphViewModel( string displayName,
                                   string xAxisTitle, double timeIntervalMaxMilliseconds, double expectedUpdatePeriodMilliseconds,
                                   string yAxisTitle, double xAxisScale=1.0, double yAxisMin=double.NaN, double yAxisMax=double.NaN,
                                   Color? backgroundColour = null)
            : base( displayName, backgroundColour )
        {
            _isRunning = false;
            double xAxisMax = timeIntervalMaxMilliseconds * xAxisScale;
            this.ExpectedUpdatePeriod = expectedUpdatePeriodMilliseconds * xAxisScale;

            this.XAxis = new TimeAxisViewModel( xAxisTitle, 0, xAxisMax, xAxisScale );
            if ( double.IsNaN( yAxisMax ) || double.IsNaN( yAxisMin ) )
            {
                this.YAxis = new YAxisViewModel( yAxisTitle, 1.0, YAxisLocation.Left );
            }
            else
            {
                this.YAxis = new YAxisViewModel( yAxisTitle, yAxisMin, yAxisMax, 1.0, YAxisLocation.Left );
            }

            _seriesCollection = new ObservableCollection<LiveSeriesViewModel>();
            this.SeriesCollection = new ReadOnlyObservableCollection<LiveSeriesViewModel>( _seriesCollection );

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public TimeAxisViewModel TimeAxis => (TimeAxisViewModel) this.XAxis;

        public ReadOnlyObservableCollection<LiveSeriesViewModel> SeriesCollection { get; set; }

        public bool IsRunning
        {
            get => _isRunning;

            set
            {
                if ( _isRunning != value )
                {
                    _isRunning = value;
                    if ( _isRunning )
                    {
                        // Stop the TimeAxis when the graph is *started*
                        // This seems counter-intuitive, but after the graph has been stopped we
                        // don't want to change it's state until it is started again.
                        // The first call to TimeSeriesViewModel.AddPoint will cause the axis to be started and
                        // re-set the start time
                        this.TimeAxis.Stop();
                    }
                    this.SignalPropertyChanged( nameof( this.IsRunning ) );
                }
            }
        }

        public bool IsPaused
        {
            get => _isPaused;

            set
            {
                if ( _isPaused != value )
                {
                    _isPaused = value;
                    this.SignalPropertyChanged( nameof( this.IsPaused ) );
                }
            }
        }

        public double ExpectedUpdatePeriod { get; private set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddSeries( LiveSeriesViewModel series )
        {
            series.XAxis = this.TimeAxis;
            _seriesCollection.Add( series );
        }

        public void RemoveSeries( LiveSeriesViewModel series )
        {
            if ( _seriesCollection.Contains( series ) )
            {
                _seriesCollection.Remove( series );
            }
        }

        public LiveSeriesViewModel Series( string label )
        {
            return this.SeriesCollection.FirstOrDefault( ( series ) => { return series.Label == label; } );
        }
    }
}
