using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class LEDColourToBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            SolidColorBrush brush = new SolidColorBrush( Colors.Transparent );

            if ( value != null )
            {
                LEDColour LEDColour = (LEDColour)value;
                switch(LEDColour)
                {
                    case LEDColour.Green:
                        brush.Color = Colors.Green;
                        break;
                    case LEDColour.Red:
                        brush.Color = Colors.Red;
                        break;
                    case LEDColour.White:
                        brush.Color = Colors.White;
                        break;
                    case LEDColour.Blue:
                        brush.Color = Colors.Blue;
                        break;
                    case LEDColour.Orange:
                        brush.Color = Colors.Orange;
                        break;
                    default:
                        break;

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
