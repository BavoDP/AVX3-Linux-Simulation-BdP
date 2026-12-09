using System;
using System.Windows;
using System.Windows.Data;
using System.Windows.Media;

namespace HamJet.MVVM.ViewResources.Converters
{
    /// <summary>
    /// You can use the IndexedColourConverter by providing a binding to a bool or an int and a
    /// ConverterParameter that is a '|' seperated list of colors.
    /// The convert will return a SolidColorBrush of the first (0,false), second (1,true), third (2) ... etc value
    ///
    /// e.g. sample xaml:
    /// Foreground="{Binding IsValid, Converter={StaticResource IndexedColourConverter}, ConverterParameter=Yellow|Transparent}"
    ///      false will render Yellow, and true will render Transparent
    ///
    /// </summary>
    public class IndexedColourConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            // Default to something that is going to be extremely visible to show up the error
            Color color = Colors.Red;

            if (parameter is string stringParameter)
            {
                try
                {
                    string[] parameters = stringParameter.Split( '|' );

                    if ( value is bool boolValue )
                    {
                        color = (Color) ColorConverter.ConvertFromString( parameters[boolValue ? 1 : 0] );
                    }
                    if ( value is int intValue )
                    {
                        color = (Color) ColorConverter.ConvertFromString( parameters[intValue] );
                    }
                }
                catch (Exception) { }
            }

            return new SolidColorBrush(color);
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}