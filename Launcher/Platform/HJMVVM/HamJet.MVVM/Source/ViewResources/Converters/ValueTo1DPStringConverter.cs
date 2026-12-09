using System;
using System.Windows;
using System.Windows.Data;
using System.Globalization;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class ValueTo1DPStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            if ( value is double )
            {
                try
                {
                    double newValue = (double)value;

                    return $"{newValue:F1}";
                }
                catch ( InvalidCastException exception )
                {
                    Record.Exception( exception );

                    return value;
                }
            }
            else
            {
                return value;
            }
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
