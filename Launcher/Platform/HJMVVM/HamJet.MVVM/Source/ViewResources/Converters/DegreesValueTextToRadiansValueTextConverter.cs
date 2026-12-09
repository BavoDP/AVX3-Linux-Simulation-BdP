using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class DegreesValueTextToRadiansValueTextConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, CultureInfo culture )
        {
            string result = "-";

            if ( value is string valueText )
            {
                if ( valueText == "NotFitted" )
                {
                    result = valueText;
                }
                else if ( double.TryParse( valueText, out double radians ) )
                {
                    double degrees = radians * ( 180.0 / Math.PI );
                    // PENDING: Note the hard-coded resolution, for future: try and figure out a way around this
                    result = $"{degrees:0.00}";
                }
                else
                {
                    // Unsupported text
                }
            }

            return result;
        }

        public object ConvertBack( object value, Type targetType, object parameter, CultureInfo culture )
        {
            string result = string.Empty;

            if ( value is string valueText )
            {
                if ( double.TryParse( valueText, out double degrees ) )
                {
                    double radians = degrees * ( Math.PI / 180.0 );
                    // PENDING: Note the hard-coded resolution, for future: try and figure out a way around this
                    result = $"{radians:0.0000}";
                }
                else
                {
                    // Try and set whatever we've been given - whatever uses this needs to correctly handle unexpected nonsense!
                    result = valueText;
                }
            }

            return result;
        }
    }
}
