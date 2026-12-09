using System;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.IPC.ProgramControl;

namespace Launcher.Converters
{
    public class ProgramStateToBrushConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            SolidColorBrush brush = new SolidColorBrush( Colors.White );

            if ( value != null )
            {
                ProgramState programState = (ProgramState)value;

                if ( programState == ProgramState.NotRunning )
                {
                    brush.Color = Colors.Black;
                }
                else if ( programState == ProgramState.Running )
                {
                    brush.Color = Colors.Green;
                }
                else if ( programState == ProgramState.FailedToRun )
                {
                    brush.Color = Colors.Orange;
                }
                else if ( programState == ProgramState.Crashed )
                {
                    brush.Color = Colors.Crimson;
                }
                else if ( programState == ProgramState.ForciblyKilled )
                {
                    brush.Color = Colors.DarkGray;
                }
                else if ( programState == ProgramState.Stopped )
                {
                    brush.Color = Colors.Blue;
                }
                else
                {
                    brush.Color = Colors.Black;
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