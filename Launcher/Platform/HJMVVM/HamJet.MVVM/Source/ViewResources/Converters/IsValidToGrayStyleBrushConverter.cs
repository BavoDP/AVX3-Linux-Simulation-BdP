using System;
using System.Windows.Media;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class IsValidToGrayStyleBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            var brush = new SolidColorBrush( Colors.Gray );

            if ( value != null )
            {
                bool isValid = (bool)value;

                if ( !isValid )
                {
                    brush.Color = Colors.Red;
                }
            }

            return brush;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}

