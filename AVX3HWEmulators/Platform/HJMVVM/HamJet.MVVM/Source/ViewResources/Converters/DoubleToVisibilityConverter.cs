using System;
using System.Windows;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class DoubleToVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return ( value is double dbl ) ? ( double.IsNaN(dbl) ? Visibility.Collapsed : Visibility.Visible )
                                           : Visibility.Collapsed;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}