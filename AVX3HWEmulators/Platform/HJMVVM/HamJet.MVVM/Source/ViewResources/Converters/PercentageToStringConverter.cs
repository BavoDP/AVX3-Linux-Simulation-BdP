using System;
using System.Windows.Media;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class PercentageToStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string percentageString = String.Empty;

            if ( value != null )
            {
                double percentage = (double)value;

                percentageString = String.Format( "{0}%", Math.Round( percentage ) );
            }

            return percentageString;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
