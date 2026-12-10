using System;
using System.Windows;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class InvertedBoolToBoolConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            if ( value is bool booleanValue )
            {
                return !booleanValue;
            }

            return false;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}