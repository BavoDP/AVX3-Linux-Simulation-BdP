using System;
using System.Collections.Generic;
using System.Linq;
using System.ComponentModel;

namespace HamJet.MVVM.ViewModel
{
    public class ShowPopupEventArgs : EventArgs
    {
        public ShowPopupEventArgs( string title, BaseViewModel content )
        {
            this.Title = title;
            this.Content = content;
        }

        public string Title { get; private set; }
        public BaseViewModel Content { get; private set; }
    }

    public class PopupService
    {
        private static HashSet<PopupViewModel> _popupScreens = new HashSet<PopupViewModel>();

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public static event EventHandler<ShowPopupEventArgs> ShowPopupEventHandler;
        public static event EventHandler<EventArgs> ActivePopupChangedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public static PopupViewModel ActivePopup { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Add a Popup Screen to the Service.
        /// Safe to call without checking if it's already present - duplicate Adds will be ignored.
        /// </summary>
        /// <param name="popupScreen">The PopupViewModel to add</param>
        public static void Add( PopupViewModel popupScreen )
        {
            _ = _popupScreens.Add( popupScreen );
        }

        public static T Get<T>()
        {
            return _popupScreens.OfType<T>().FirstOrDefault();
        }

        public static void Open<T>()
            where T : PopupViewModel
        {
            var popupToOpen = _popupScreens.OfType<T>().FirstOrDefault();

            if ( popupToOpen != null )
            {
                popupToOpen.PropertyChanged -= OnPopupPropertyChangedHandler;
                popupToOpen.PropertyChanged += OnPopupPropertyChangedHandler;

                ActivePopup?.Close();
                ActivePopup = popupToOpen;
                ActivePopup.Open();
                ActivePopupChangedHandler?.Invoke( ActivePopup, EventArgs.Empty );
            }
        }

        public static void Show( string title, BaseViewModel content )
        {
            ShowPopupEventHandler?.Invoke( null, new ShowPopupEventArgs( title, content ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private static void OnPopupPropertyChangedHandler( object sender, PropertyChangedEventArgs eventArgs )
        {
            if ( eventArgs.PropertyName == nameof( PopupViewModel.IsOpen ) )
            {
                if ( ( ActivePopup != null ) && !ActivePopup.IsOpen )
                {
                    var activePopup = ActivePopup;

                    ActivePopup.PropertyChanged -= OnPopupPropertyChangedHandler;
                    ActivePopup = null;

                    ActivePopupChangedHandler?.Invoke( activePopup, EventArgs.Empty );
                }
            }
        }
    }
}