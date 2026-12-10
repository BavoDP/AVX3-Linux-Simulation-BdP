using System;
using System.Windows.Data;

using HamJet.Diagnostics.App;
using HamJet.Types.HJTypes;

namespace HamJet.MVVM.ViewResources.Converters
{
    // PENDING - This could probably be simplified or replaced
    // now that BaseNumericType has a ToString method that includes units.
    public class AccelerationValueToStringConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            string result;
            if ( value is double )
            {
                result = this.Format( (double)value );
            }
            else if ( value is AccelerationBipolar acceleration )
            {
                if ( acceleration.IsInRange() )
                {
                    result = this.Format( acceleration.Value );
                }
                else
                {
                    result = this.Format( acceleration.ToString() );
                }
            }
            else
            {
                result = this.Format( value.ToString() );
            }
            return result;
        }

        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            return null;
        }

        private string Format( double value )
        {
            return this.Format( $"{value:0.000}" );
        }

        private string Format( string metersPerSecondSquared )
        {
            return $"{metersPerSecondSquared} m/s\u00B2";
        }
    }
}
