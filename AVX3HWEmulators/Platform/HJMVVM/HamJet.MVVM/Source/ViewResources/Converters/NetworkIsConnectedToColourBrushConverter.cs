using System;
using System.Windows.Data;
using System.Windows.Media;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class NetworkIsConnectedToColourBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            var brush = new SolidColorBrush( Colors.LightGoldenrodYellow );

            if ( value is bool networkIsConnected )
            {
                //     <Color x:Key="HJBlueColour"
                //            R = "#66" G = "#BB" B = "#D1" A = "#FF" />
                brush.Color = networkIsConnected ? Color.FromArgb( 0xFF, 0x66, 0xBB, 0xD1 ) : Colors.DarkGray;
            }

            return brush;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}