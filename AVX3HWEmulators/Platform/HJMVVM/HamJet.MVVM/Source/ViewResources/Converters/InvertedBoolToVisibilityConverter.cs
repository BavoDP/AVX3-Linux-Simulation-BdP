using System;
using System.Windows;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class InvertedBoolToVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            Visibility visibility = Visibility.Collapsed;

            if ( value != null )
            {
                if ( (bool)value == true )
                {
                    visibility = Visibility.Collapsed;
                }
                else
                {
                    visibility = Visibility.Visible;
                }
            }

            return visibility;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}