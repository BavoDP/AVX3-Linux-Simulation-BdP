using System;
using System.Windows;
using System.Windows.Data;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class StringMatchToVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            if ( parameter is string matchValue )
            {
                if ( value is string stringValue )
                {
                    return ( stringValue == matchValue ) ? Visibility.Visible : Visibility.Hidden;
                }
                else
                {
                    return Visibility.Hidden;
                }

            }
            else
            {
                throw new ArgumentException( "Must specify a string parameter to StringMatchToVisibilityConverter" );
            }
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}

