using System;
using System.Windows.Data;
using System.Windows.Media;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class ButtonIsSelectedToBackgroundBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            // By default brush is Transparent
            var brush = new SolidColorBrush( Colors.Transparent );

            if ( value is bool isSelected )
            {
                if ( isSelected )
                {
                    // SelectedItemBackgroundColour
                    brush.Color = Color.FromArgb( 0x5A, 0x50, 0xA2, 0xDE );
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