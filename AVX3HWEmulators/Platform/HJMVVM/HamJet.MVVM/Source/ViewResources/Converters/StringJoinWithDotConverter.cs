using System;
using System.Windows;
using System.Windows.Data;
using System.Windows.Media;

namespace HamJet.MVVM.ViewResources.Converters

{
    public class StringJoinWithDotConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return $"{value}.{parameter}";
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
