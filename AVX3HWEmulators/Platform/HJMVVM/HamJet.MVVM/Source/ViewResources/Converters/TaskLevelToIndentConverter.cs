using System;
using System.Windows.Media;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class TaskLevelToIndentConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string indentString = String.Empty;

            if ( value != null )
            {
                int level = (int)value;

                for ( int i = 0; i < level; i++ )
                {
                    indentString += "    ";
                }
            }

            return indentString;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
