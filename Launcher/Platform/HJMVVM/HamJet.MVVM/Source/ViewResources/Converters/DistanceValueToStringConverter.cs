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
    public class DistanceValueToStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string result;
            if ( value is double )
            {
                result = this.Format( (double)value );
            }
            else if ( value is DistanceLowBipolar distanceLow )
            {
                if ( distanceLow.IsInRange() )
                {
                    result = this.Format( distanceLow.Value );
                }
                else
                {
                    result = this.Format( distanceLow.ToString() );
                }
            }
            else if ( value is DistanceSuperHighBipolarLong distanceSuperHighBipolarLong )
            {
                if ( distanceSuperHighBipolarLong.IsInRange() )
                {
                    result = this.Format( distanceSuperHighBipolarLong.Value );
                }
                else
                {
                    result = this.Format( distanceSuperHighBipolarLong.ToString() );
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

        private string Format( double value )
        {
            return this.Format( $"{value:0.00}" );
        }

        private string Format( string meters )
        {
            return $"{meters} m";
        }
    }
}
