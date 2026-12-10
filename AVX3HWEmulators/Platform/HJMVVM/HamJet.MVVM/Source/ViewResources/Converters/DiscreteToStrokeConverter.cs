using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewModel;
using HamJet.Types.HJTypes;

namespace HamJet.MVVM.ViewResources.Converters
{
    class DiscreteToStrokeConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            // This might look odd, but the intention is to work with DiscreteToFillConverter so that invalid Discrete's will
            // render as an empty circle (the SolidColorBrush returned here is the Outline)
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
                    case Discrete.Off:
                        return null;
                }
            }

            return new SolidColorBrush( Colors.DarkGray );
        }
        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }

    }
}
