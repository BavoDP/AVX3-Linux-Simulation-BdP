using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class GPIOPinStateToBoolConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            GPIOPinState state = (GPIOPinState)value;
            if ( state == GPIOPinState.Active )
            {
                return true;
            }
            else
            {
                return false;
            }
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            GPIOPinState state = new GPIOPinState();
            state = GPIOPinState.Inactive;

            if ( value != null )
            {
                bool b = (bool)value;
                if ( b == true )
                {
                    state = GPIOPinState.Active;
                }
            }

            return state;
        }
    }
}
