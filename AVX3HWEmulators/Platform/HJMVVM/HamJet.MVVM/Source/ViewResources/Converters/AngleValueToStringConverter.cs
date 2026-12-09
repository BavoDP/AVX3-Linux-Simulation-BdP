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
    public class AngleValueToStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string result;
            if ( value is double )
            {
                result = this.FormatDegrees( (double)value );
            }
            else if ( value is AngleDegrees angleDegrees )
            {
                if ( angleDegrees.IsInRange() )
                {
                    result = this.FormatDegrees( angleDegrees.Value );
                }
                else
                {
                    result = this.Format( angleDegrees.ToString() );
                }
            }
            else if ( value is AngleDegreesBipolar angleDegreesBipolar )
            {
                if ( angleDegreesBipolar.IsInRange() )
                {
                    result = this.FormatDegrees( angleDegreesBipolar.Value );
                }
                else
                {
                    result = this.Format( angleDegreesBipolar.ToString() );
                }
            }
            else if ( value is AngleDegreesBipolarLong angleDegreesBipolarLong )
            {
                if ( angleDegreesBipolarLong.IsInRange() )
                {
                    result = this.FormatDegrees( angleDegreesBipolarLong.Value );
                }
                else
                {
                    result = this.Format( angleDegreesBipolarLong.ToString() );
                }
            }
            else if ( value is AngleDegreesBipolarShortish angleDegreesBipolarShortish )
            {
                if ( angleDegreesBipolarShortish.IsInRange() )
                {
                    result = this.FormatDegrees( angleDegreesBipolarShortish.Value );
                }
                else
                {
                    result = this.Format( angleDegreesBipolarShortish.ToString() );
                }
            }
            else if ( value is AngleRadiansBipolar angleRadiansBipolar )
            {
                if ( angleRadiansBipolar.IsInRange() )
                {
                    result = this.FormatRadians( angleRadiansBipolar.Value );
                }
                else
                {
                    result = this.Format( angleRadiansBipolar.ToString() );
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

        private string FormatRadians( double radians )
        {
            double degrees = radians * 180.0 / Math.PI;
            return this.FormatDegrees( degrees );
        }

        private string FormatDegrees( double degrees )
        {
            return this.Format( $"{degrees:0.00}" );
        }

        private string Format( string degrees )
        {
            return $"{degrees} \u00B0";
        }
    }
}
