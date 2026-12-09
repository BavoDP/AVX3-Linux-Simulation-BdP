using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class LEDToBrushConverter : IMultiValueConverter
    {
        public object Convert(object[] values, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            var brush = new SolidColorBrush(Colors.DarkGray);

            var ledState = values[0] as LEDState?;
            var ledColour = values[1] as LEDColour?;

            if (ledState == LEDState.On)
            {
                switch (ledColour)
                {
                    case LEDColour.Green:
                        brush.Color = Colors.LightGreen;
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

        public object[] ConvertBack(object value, Type[] targetTypes, object parameter, System.Globalization.CultureInfo culture)
        {
            throw new NotSupportedException();
        }
    }
}
