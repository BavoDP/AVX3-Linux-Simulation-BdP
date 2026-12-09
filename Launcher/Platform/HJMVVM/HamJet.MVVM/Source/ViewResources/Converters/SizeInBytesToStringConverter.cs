using System;
using System.Windows;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class SizeInBytesToStringConverter : IValueConverter
    {
        // Using powers of 1024 to define our units
        private const int KiloByte = 1024;

        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string[] Units = { "B", "KB", "MB", "GB", "TB" };

            double size = 0.0;
            string unit = "B";

            if ( value != null )
            {
                try
                {
                    size = System.Convert.ToDouble( value );
                }
                catch
                {
                    // If the value given can't be interpreted as a Double
                    // just return the object's own ToString
                    return value.ToString();
                }

                // Capture the sign, then work with an absolute (non-negative) size
                int sign = size < 0 ? -1 : 1;
                size = Math.Abs( size );

                // Reduce the size to the largest possible unit (within the units supported here) where it's still > 1
                int i;
                for ( i = 0; ( i < Units.Length - 1 ) && ( (ulong)( size / KiloByte ) > 0 ); i++ )
                {
                    size /= KiloByte;
                }

                unit = Units[i];

                // Put the sign back on the size
                size *= sign;
            }

            if ( unit == "B" )
            {
                // Don't add any decimal points for Bytes
                return string.Format( "{0:0.} {1}", size, unit );
            }
            else
            {
                return string.Format( "{0:0.00} {1}", size, unit );
            }

        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            // Implement when needed
            return null;
        }
    }
}
