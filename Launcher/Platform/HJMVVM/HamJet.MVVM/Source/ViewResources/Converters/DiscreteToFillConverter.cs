using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewModel;
using HamJet.Types.HJTypes;

namespace HamJet.MVVM.ViewResources.Converters
{
    class DiscreteToFillConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            // This interoperates with DiscreteToStrokeConverter so that invalid Discrete's will
            // render as an empty circle
            //
            //    Discrete Value |   Fill   | Stroke
            //        On         | Green    | null
            //        Off        | DarkGray | null
            //        x          | Black    | DarkGray
            //
            if ( value is Discrete discrete )
            {
                switch ( discrete )
                {
                    case Discrete.On:
                        return new SolidColorBrush( Colors.Green );
                    case Discrete.Off:
                        return new SolidColorBrush( Colors.DarkGray );
                }
            }

            return new SolidColorBrush( Colors.Black ); ;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }

    }
}
