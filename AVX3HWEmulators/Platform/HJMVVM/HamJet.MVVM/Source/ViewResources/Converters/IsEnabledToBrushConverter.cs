using System;
using System.Windows.Media;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class IsEnabledToBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            SolidColorBrush brush = new SolidColorBrush( Colors.Transparent );

            if ( value != null )
            {
                bool isEnabled = (bool)value;

                if ( !isEnabled )
                {
                    brush.Color = Colors.LightGray;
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

