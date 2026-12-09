using System;
using System.Windows.Data;

using HamJet.Types.HJTypes;

namespace HamJet.MVVM.ViewResources.Converters
{
    // PENDING - This could probably be simplified or replaced
    // now that BaseNumericType has a ToString method that includes units.
    public class VelocityValueToStringConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            string result;
            if ( value is double )
            {
                result = this.Format( (double)value );
            }
            else if ( value is Velocity velocity )
            {
                if ( velocity.IsInRange() )
                {
                    result = this.Format( velocity.Value );
                }
                else
                {
                    result = this.Format( velocity.ToString() );
                }
            }
            else if ( value is VelocityBipolar velocityBipolar )
            {
                if ( velocityBipolar.IsInRange() )
                {
                    result = this.Format( velocityBipolar.Value );
                }
                else
                {
                    result = this.Format( velocityBipolar.ToString() );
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

        private string Format( string metersPerSecond )
        {
            return $"{metersPerSecond} m/s";
        }
    }
}
