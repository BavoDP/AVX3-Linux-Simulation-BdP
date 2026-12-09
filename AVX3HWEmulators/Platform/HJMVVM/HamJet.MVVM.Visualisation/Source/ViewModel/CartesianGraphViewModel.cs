/// A class representing a 2D cartesian graph
/// Unlike the LiveSeriesGraph the x-axis may represent any quantity (not
/// necessarily time), and generally would not be expected to change often,
/// although it is responsive to changes in the underlying data.
/// Currently the only series type supported is ILineSeries, where the series
/// consists of an ordered set of points. This could however be extend to
/// include other types such as X,Y scatter.
///

using System.Collections.ObjectModel;
using System.Drawing;

namespace HamJet.MVVM.ViewModel
{
    public class CartesianGraphViewModel : BaseGraphViewModel
    {

        private ObservableCollection<ILineSeriesViewModel> _seriesCollection;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        // If the y axis range is not specified the graph will use auto scaling
        public CartesianGraphViewModel( string displayName,
                                   string xAxisTitle, string yAxisTitle,
                                   double xAxisMin=double.NaN, double xAxisMax=double.NaN,
                                   double yAxisMin=double.NaN, double yAxisMax=double.NaN,
                                   Color? backgroundColour = null)
            : base( displayName, backgroundColour )
        {

            if ( double.IsNaN( xAxisMax ) || double.IsNaN( xAxisMin ) )
            {
                this.XAxis = new XAxisViewModel(xAxisTitle, 1.0 );
            }
            else
            {
                this.XAxis = new XAxisViewModel(xAxisTitle, xAxisMin, xAxisMax, 1.0 );
            }
            if ( double.IsNaN( yAxisMax ) || double.IsNaN( yAxisMin ) )
            {
                this.YAxis = new YAxisViewModel( yAxisTitle, 1.0, YAxisLocation.Left );
            }
            else
            {
                this.YAxis = new YAxisViewModel( yAxisTitle, yAxisMin, yAxisMax, 1.0, YAxisLocation.Left );
            }

            _seriesCollection = new ObservableCollection<ILineSeriesViewModel>();
            this.SeriesCollection = new ReadOnlyObservableCollection<ILineSeriesViewModel>( _seriesCollection );

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public ReadOnlyObservableCollection<ILineSeriesViewModel> SeriesCollection { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddSeries( ILineSeriesViewModel series )
        {
            _seriesCollection.Add( series );
        }
    }
}
