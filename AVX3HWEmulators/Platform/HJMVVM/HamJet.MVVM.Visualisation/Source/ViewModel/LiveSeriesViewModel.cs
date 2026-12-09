using System.Drawing;

namespace HamJet.MVVM.ViewModel
{
    public class LiveSeriesViewModel : BaseSeriesViewModel
    {
        private ImmutablePoint _latestPoint;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LiveSeriesViewModel( string label, Color colour, YAxisViewModel yAxis, Color? fillColour = null, System.Drawing.Drawing2D.DashStyle? lineStyle = null)
            : base( label, colour, yAxis, fillColour, lineStyle )
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public ImmutablePoint LatestPoint
        {
            get => _latestPoint;

            private set
            {
                _latestPoint = value;
                this.SignalPropertyChanged( nameof( this.LatestPoint ) );
            }
        }

        public TimeAxisViewModel XAxis { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddPoint( int timeMilliseconds, double value )
        {
            if ( this.XAxis != null )
            {
                if ( !this.XAxis.IsStarted )
                {
                   this.XAxis.Start( timeMilliseconds );
                }
                double milliseconds = timeMilliseconds - XAxis.StartTimeMilliseconds;
                double x = milliseconds * this.XAxis.Scale;
                this.LatestPoint = new ImmutablePoint( x, value );
            }
        }
    }
}

