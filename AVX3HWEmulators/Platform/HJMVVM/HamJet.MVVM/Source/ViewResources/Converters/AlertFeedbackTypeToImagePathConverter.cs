using System;
using System.IO;
using System.Windows.Media;
using System.Windows.Data;

using HamJet.Data.Utilities;
using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.Converters
{
    public class AlertFeedbackTypeToImagePathConverter : IValueConverter
    {
        public object Convert( object value, Type targetType, object parameter, System.Globalization.CultureInfo culture )
        {
            string imagePath = null;

            if ( value != null )
            {
                AlertFeedbackType alertType = (AlertFeedbackType)value;

                string imagesRootPath = Path.Combine( FolderHelpers.ApplicationFolder, "Images" );

                if ( alertType == AlertFeedbackType.Event )
                {
                    imagePath = Path.Combine( imagesRootPath, "ExclamationHJBlue256.png" );
                }
                else if ( alertType == AlertFeedbackType.Exception )
                {
                    imagePath = Path.Combine( imagesRootPath, "CrossHJBlue256.png" );
                }
                else if ( alertType == AlertFeedbackType.Timeout )
                {
                    imagePath = Path.Combine( imagesRootPath, "ExclamationHJBlue256.png" );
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

