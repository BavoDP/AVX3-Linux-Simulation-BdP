using System;
using System.Windows;
using System.Windows.Data;


namespace HamJet.MVVM.ViewResources.Converters
{
    public class StringToVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            var visibility = Visibility.Collapsed;

            if ( ( value is string legitimateString ) && ( !string.IsNullOrEmpty( legitimateString ) ) )
            {
                visibility = Visibility.Visible;
            }

            return visibility;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}

