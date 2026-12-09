using System;
using System.Windows;
using System.Windows.Data;
using System.Globalization;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class RatioToPercentageStringConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            double ratio = double.NaN;

            if ( value is string )
            {
                if ( double.TryParse( (string)value, out double parsedValue ) )
                {
                    ratio = parsedValue;
                }
            }
            else if ( value is double )
            {
                ratio = (double)value;
            }

            if ( double.IsNaN( ratio ) )
            {
                return "- %";
            }
            else
            {
                double percentage = ratio * 100;

                string formatString = String.Format( "F{0}", 1 );

                return String.Format( "{0} %", percentage.ToString( formatString, CultureInfo.InvariantCulture ) );
            }

        }

        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            return null;
        }
    }
}
