using System;
using System.Windows;
using System.Windows.Data;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class ValueToStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            if ( value is double )
            {
                try
                {
                    double newValue = (double)value;

                    if ( parameter is string formatSpecifier )
                    {
                        string formatString = $"{{0:{formatSpecifier}}}";
                        return String.Format( formatString, newValue );
                    }
                    else
                    {
                        return $"{newValue}";
                    }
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

