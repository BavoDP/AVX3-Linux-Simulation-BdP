using System;
using System.IO;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.Data.Utilities;
using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class TaskStatusToImagePathConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string imagePath = null;

            if ( value != null )
            {
                var status = (TaskStatus)value;

                string imagesRootPath = Path.Combine( FolderHelpers.ApplicationFolder, "Images" );

                if ( ( status == TaskStatus.Aborted ) || ( status == TaskStatus.Failed ) )
                {
                    imagePath = Path.Combine( imagesRootPath, "CrossHJBlue256.png" );
                }
                else if ( ( status == TaskStatus.Done ) || ( status == TaskStatus.Succeeded ) )
                {
                    imagePath = Path.Combine( imagesRootPath, "TickHJBlue256.png" );
                }
            }

            return File.Exists( imagePath ) ? imagePath : null;
        }

        public object ConvertBack( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            return null;
        }
    }
}
