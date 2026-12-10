using System.Drawing;

namespace HamJet.MVVM.ViewModel
{
    public enum YAxisLocation
    {
        Left,
        Right,
    }

    public abstract class AxisViewModel : BaseViewModel
    {
        private bool _autoScale;
        private double _min;
        private double _max;
        private string _title;
        private double _scale;
        private Color _color;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AxisViewModel( string title, double min, double max, double scale, Color color, bool autoScale )
        {
            this.Min = min;
            this.Max = max;
            this.Title = title;
            this.Scale = scale;
            this.Color = color;
            this.AutoScale = autoScale;
            this.IsText = false;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public double Min
        {
            get => _min;

            set
            {
                _min = value;
                this.SignalPropertyChanged();
            }
        }

        public double Max
        {
            get => _max;

            set
            {
                _max = value;
                this.SignalPropertyChanged();
            }
        }

        public double Scale
        {
            get => _scale;

            set
            {
                _scale = value;
                this.SignalPropertyChanged();
            }
        }

        public string Title
        {
            get => _title;

            set
            {
                _title = value;
                this.SignalPropertyChanged();
            }
        }

        public Color Color
        {
            get => _color;

            set
            {
                _color = value;
                this.SignalPropertyChanged();
            }
        }
        public bool AutoScale
        {
            get => _autoScale;

            set
            {
                _autoScale = value;
                this.SignalPropertyChanged();
            }
        }

        public bool IsText { get; set; }

        public string[] AxisLabel { get; set; }

    }


    public class YAxisViewModel : AxisViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        // Constructor specifying a minimum and maximum axis range
        public YAxisViewModel( string title, double min, double max, double scale = 1.0, YAxisLocation location = YAxisLocation.Left, Color? color = null )
            : base( title, min, max, scale, color ?? Color.Black, false)
        {
            this.Location = location;
        }

        // Constructor not specifying axis ranges - will use autoscaling
        public YAxisViewModel( string title, double scale = 1.0, YAxisLocation location = YAxisLocation.Left, Color? color = null )
            : base( title, double.NaN, double.NaN, scale, color ?? Color.Black, true)
        {
            this.Location = location;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public YAxisLocation Location { get; }
    }


    public class XAxisViewModel : AxisViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XAxisViewModel( string title, double min, double max, double scale = 1.0, Color? color = null )
            : base( title, min, max, scale, color ?? Color.Black, false )
        {
        }

        // Constructor not specifying axis ranges - will use autoscaling
        public XAxisViewModel( string title, double scale = 1.0, Color? color = null )
            : base( title, double.NaN, double.NaN, scale, color ?? Color.Black, true)
        {
        }

    }


    public class TimeAxisViewModel : XAxisViewModel
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public TimeAxisViewModel( string title, double min, double max, double scale = 1.0 )
            : base( title, min, max, scale )
        {
            this.Stop();
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public int StartTimeMilliseconds { get; private set; }

        public bool IsStarted => this.StartTimeMilliseconds != -1;


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Stop()
        {
            this.StartTimeMilliseconds = -1;
        }

        public void Start( int milliseconds )
        {
            this.StartTimeMilliseconds = milliseconds;
        }
    }
}
