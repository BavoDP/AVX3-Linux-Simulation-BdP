using System;
using System.Windows;
using System.Windows.Data;
using System.Globalization;

using HamJet.Diagnostics.App;
using HamJet.Types.HJTypes;

namespace HamJet.MVVM.ViewResources.Converters
{
    // PENDING - This could probably be simplified or replaced
    // now that BaseNumericType has a ToString method that includes units.
    public class AngularVelocityValueToStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string result;

            if ( value is double )
            {
                if (double.IsNaN((double)value))
                {
                    result = this.Format( "-" );
                }
                else
                {
                    result = this.Format( ( double )value );
                }
            }
            else if ( value is AngularVelocity angularVelocity )
            {
                if ( angularVelocity.IsInRange() )
                {
                    result = this.Format( angularVelocity.Value );
                }
                else
                {
                    result = this.Format( angularVelocity.ToString() );
                }
            }
            else if ( value is AngularVelocityBipolar angularVelocityBipolar )
            {
                if ( angularVelocityBipolar.IsInRange() )
                {
                    result = this.Format( angularVelocityBipolar.Value );
                }
                else
                {
                    result = this.Format( angularVelocityBipolar.ToString() );
                }
            }
            else
            {
                result = this.Format( value.ToString() );
            }

            return result;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }

        private string Format( double radiansPerSecond )
        {
            double degreesPerSecond = radiansPerSecond * 180.0 / Math.PI;
            return this.Format( $"{degreesPerSecond:0.00}" );
        }

        private string Format( string degreesPerSecond )
        {
            return $"{degreesPerSecond} \u00B0/s";
        }
    }
}
