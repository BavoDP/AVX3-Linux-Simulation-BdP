using System.Drawing;

namespace HamJet.MVVM.ViewModel
{
    public enum MarkerStyle
    {
        Square = 0,
        Diamond = 1,
        Triangle = 2,
        Circle = 3,
        XCross = 4,
        Plus = 5,
        Star = 6,
        TriangleDown = 7,
        HDash = 8,
        VDash = 9,
        UserDefined = 10,
        Default = 11,
        None = 12
    }

    public interface ISeriesViewModel
    {
        string Label { get; }

        Color Colour { get; }

        Color? FillColour { get; }

        System.Drawing.Drawing2D.DashStyle? LineStyle { get; }

        float LineWidth { get; }

        YAxisViewModel YAxis { get; }

        MarkerStyle MarkerStyle { get; }

        float MarkerSize { get; }
    }

    public abstract class BaseSeriesViewModel : BaseViewModel, ISeriesViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BaseSeriesViewModel( string label, Color colour, YAxisViewModel yAxis,
                                    Color? fillColour, System.Drawing.Drawing2D.DashStyle? lineStyle,
                                    float lineWidth = 2, MarkerStyle markerStyle = MarkerStyle.None, float markerSize = 2 )
        {
            this.Label = label;
            this.Colour = colour;
            this.YAxis = yAxis;
            this.FillColour = fillColour;
            this.LineStyle = lineStyle;
            this.LineWidth = lineWidth;
            this.MarkerStyle = markerStyle;
            this.MarkerSize = markerSize;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public string Label { get; private set; }

        public Color Colour { get; private set; }

        public Color? FillColour { get; private set; }

        public System.Drawing.Drawing2D.DashStyle? LineStyle { get; private set; }

        public float LineWidth { get; private set; }

        public YAxisViewModel YAxis { get; }

        public MarkerStyle MarkerStyle { get; }

        public float MarkerSize { get; private set; }
    }
}
