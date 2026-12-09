using HamJet.Data.Utilities;
using System;
using System.IO;
using System.Threading.Tasks;

namespace HamJet.MVVM.ViewModel
{
    public class BusyScreenHideToken
    {
        public BusyScreenHideToken( BusyScreenVM parent )
        {
        }
    }
    public sealed class BusyScreenVM : BaseViewModel
    {
        private bool _isVisible;
        private string _onScreenText;
        private bool _isEnabled;
        private double _progress;
        private bool _progressIsVisible;


        private static readonly Lazy<BusyScreenVM> _lazyBusyScreen = new Lazy<BusyScreenVM>( () => new BusyScreenVM() );

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        private BusyScreenVM()
        {
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public static BusyScreenVM Instance => _lazyBusyScreen.Value;

        public bool IsVisible
        {
            get => Instance._isVisible;
            private set => base.SetProperty( ref Instance._isVisible, value );
        }

        public string OnScreenText
        {
            get => Instance._onScreenText;
            private set => base.SetProperty( ref Instance._onScreenText, value );
        }

        public double Progress
        {
            get => Instance._progress;
            private set => base.SetProperty( ref Instance._progress, value );
        }

        public bool ProgressIsVisible
        {
            get => Instance._progressIsVisible;
            private set => base.SetProperty( ref Instance._progressIsVisible, value );
        }

        public bool IsEnabled => Instance._isEnabled;

        public string ImageURI { get; } = Path.Combine( FolderHelpers.ApplicationFolder, "Images", "CycleHJBlue256.png" );


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void Enable()
        {
            Instance._isEnabled = true;
        }


        /// Show the busy screen with the specified message.
        /// Returns an Action that can be used to hide the busy screen.
        /// If the screen is already being shown with a different message, the message will NOT be updated
        /// and the returned action will be null.
        public Action Show( string message )
        {
            if ( !_isEnabled )
            {
                return null;
            }

            _ = Task.Run( () =>
            {
                if ( !Instance._isVisible )
                {
                    Instance.OnScreenText = message;
                    Instance.IsVisible = true;
                }
            } );

            return () => this.Hide();
        }


        public void UpdateProgress( double value )
        {
            // Update the progress as percentage (0 - 100) and ensure the bar is visible
            Instance.Progress = Math.Clamp( value, 0, 100 );
            Instance.ProgressIsVisible = true;
        }

        public void SetProgressComplete()
        {
            // Force to complete as a safety measure
            Instance.Progress = 100;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Hide()
        {
            if ( !Instance._isEnabled )
            {
                return;
            }

            _ = Task.Run( () =>
            {
                Instance.IsVisible = false;
                // Reset the progress until the next time it is needed
                Instance.ProgressIsVisible = false;
                Instance.Progress = 0;
            } );
        }

    }
}
