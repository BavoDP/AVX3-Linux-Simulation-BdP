using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class LEDLevelToOpacityConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            double opacity = 0;

            if (value != null)
            {
                UInt16 level = (UInt16)value;
                // apply a linear multiplier to the value and cap at 1. Just makes it easier to see.
                opacity = ((double)level * 2) / UInt16.MaxValue;
                if (opacity > 1.0)
                {
                    opacity = 1.0;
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