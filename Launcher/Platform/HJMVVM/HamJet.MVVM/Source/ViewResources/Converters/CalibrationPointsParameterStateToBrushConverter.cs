using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewModel;


namespace HamJet.MVVM.ViewResources.Converters
{
    class CalibrationPointsParameterStateToBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            SolidColorBrush brush = new SolidColorBrush( Colors.Yellow );

            if (value != null)
            {
                if (value is string parameterState)
                {
                    switch (parameterState)
                    {
                        case "Matched":
                            brush.Color = Colors.Green;
                            break;

                        case "Mismatched":
                            brush.Color = Colors.Orange;
                            break;

                        case "Unknown":
                            brush.Color = Colors.DarkGray;
                            break;

                        default:
                            // Unhandled state
                            brush.Color = Colors.HotPink;
                            break;
                    }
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
