using System;
using System.Windows.Data;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.Converters
{
    public class GPIOPinLevelToBoolConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            GPIOPinLevel state = (GPIOPinLevel)value;
            if ( state == GPIOPinLevel.Hi )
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
            GPIOPinLevel state = new GPIOPinLevel();
            state = GPIOPinLevel.Lo;

            if ( value != null )
            {
                bool b = (bool)value;
                if ( b == true )
                {
                    state = GPIOPinLevel.Hi;
                }
            }

            return state;
        }
    }
}
