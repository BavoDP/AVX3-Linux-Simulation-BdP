using System;
using System.Windows;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class TaskStatusToAnimationVisibilityConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            Visibility visibility = Visibility.Hidden;

            if ( value != null )
            {
                TaskStatus status = (TaskStatus)value;

                if ( status == TaskStatus.InProgress )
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
