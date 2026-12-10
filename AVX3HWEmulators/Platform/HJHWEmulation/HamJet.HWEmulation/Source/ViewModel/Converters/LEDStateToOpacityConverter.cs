using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class LEDStateToOpacityConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            double opacity = 0.0;

            if (value != null)
            {
                LEDState ledState = (LEDState)value;

                if (ledState == LEDState.On)
                {
                    opacity = 1.0;
                }
                else if (ledState == LEDState.Off)
                {
                    opacity = 0.0;
                }
            }

            return opacity;
        }

        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            return null;
        }
    }
}