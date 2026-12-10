using System;
using System.Windows.Data;
using System.Windows.Media;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class ButtonIsSelectedToForegroundBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            // By default brush is HJBlue from FieldSupportAppBrushes
            var brush = new SolidColorBrush( Color.FromRgb( 0x66, 0xBB, 0xD1 ) );

            if ( value is bool isSelected )
            {
                if ( isSelected )
                {
                    // Full White"
                    brush.Color = Color.FromRgb( 0xF5, 0xF7, 0xF8 );
                }
            }

            return brush;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}