using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class LEDStateToBooleanConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            bool boolValue = false;

            if (value != null)
            {
                LEDState LEDState = (LEDState)value;

                if (LEDState == LEDState.On)
                {
                    boolValue = true;
                }
            }

            return boolValue;
        }

        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            return null;
        }
    }
}