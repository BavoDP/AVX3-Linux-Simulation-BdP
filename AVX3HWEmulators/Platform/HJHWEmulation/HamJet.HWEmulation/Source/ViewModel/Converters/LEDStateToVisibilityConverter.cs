using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class LEDStateToVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            Visibility visibility = Visibility.Collapsed;

            if ( value != null )
            {
                LEDState LEDState = (LEDState)value;

                if ( LEDState == LEDState.On )
                {
                    visibility = Visibility.Visible;
                }
            }

            return visibility;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}