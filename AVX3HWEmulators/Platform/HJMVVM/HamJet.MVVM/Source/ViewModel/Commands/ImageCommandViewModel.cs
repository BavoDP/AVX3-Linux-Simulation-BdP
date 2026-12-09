using System;
using System.Windows.Input;

namespace HamJet.MVVM.ViewModel
{
    public class ImageCommandViewModel : CommandViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ImageCommandViewModel( string displayName, string imagePath, ICommand command )
            : base( displayName, command )
        {
            this.ImagePath = imagePath;
            this.IsSelected = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string ImagePath { get; set; }

        public bool IsSelected { get; set; }
    }
}
