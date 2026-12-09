using System;
using System.Windows.Media;
using System.Windows.Data;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class SelectOptionComboboxToBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            SolidColorBrush brush = new SolidColorBrush( Colors.White );
            string comboboxValue = (string)value;

            if ( string.IsNullOrEmpty( comboboxValue ) )
            {
                brush.Color = Colors.Red;
            }

            return brush;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}