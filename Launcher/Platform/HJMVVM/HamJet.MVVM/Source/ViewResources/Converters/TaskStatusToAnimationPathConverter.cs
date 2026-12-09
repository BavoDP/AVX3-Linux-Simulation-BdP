using System;
using System.IO;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.Data.Utilities;
using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class TaskStatusToAnimationPathConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string animatablePath = null;

            if ( value != null )
            {
                TaskStatus status = (TaskStatus)value;

                if ( status == TaskStatus.InProgress )
                {
                    string imagesRootPath = Path.Combine( FolderHelpers.ApplicationFolder, "Images" );
                    animatablePath = Path.Combine( imagesRootPath, "CycleHJBlue256.png" );
                }
            }

            return File.Exists( animatablePath ) ? animatablePath : null;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
