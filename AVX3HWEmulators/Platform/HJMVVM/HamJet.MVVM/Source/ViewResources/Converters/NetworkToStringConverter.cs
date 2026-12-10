using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class NetworkToStringConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string networkLabel = String.Empty;

            if ( value != null )
            {
                if ( (Network) value == Network.Network0 )
                {
                    networkLabel = "Net0:";
                }
                else if ( (Network) value == Network.Network1 )
                {
                    networkLabel = "Net1:";
                }
            }

            return networkLabel;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
