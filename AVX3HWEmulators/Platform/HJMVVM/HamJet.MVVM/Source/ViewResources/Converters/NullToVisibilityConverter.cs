using System;
using System.Windows;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class NullToVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return ( value is null) ? Visibility.Collapsed
                                    : Visibility.Visible;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}