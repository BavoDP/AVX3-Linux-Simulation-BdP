using System;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public abstract class UserDialogueViewModel : BaseViewModel
    {
        private bool _isOpen;
        private bool _alreadyOpening;
        private bool _alreadyClosing;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UserDialogueViewModel()
        {
            this.IsOpen = false;

            this.MessageLines = new TextCollectionViewModel();
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool IsOpen
        {
            get => _isOpen;

            set
            {
                _isOpen = value;

                base.SignalPropertyChanged( nameof( this.IsOpen ) );
            }
        }

        public TextCollectionViewModel MessageLines { get; protected set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected void Open( string message )
        {
            if ( _alreadyOpening )
            {
                return;
            }

            _alreadyOpening = true;

            if ( !this.IsOpen )
            {
                this.IsOpen = true;
                AlwaysOnTopSupressionService.RequestSupression();

                this.PopulateMessageLines( message );
            }

            _alreadyOpening = false;
        }

        protected void Close()
        {
            if ( _alreadyClosing )
            {
                return;
            }

            _alreadyClosing = true;

            if ( this.IsOpen )
            {
                this.IsOpen = false;
                AlwaysOnTopSupressionService.CancelSupressionRequest();
            }

            _alreadyClosing = false;
        }

        private void PopulateMessageLines( string message )
        {
            Record.Detail( $"POPULATE MESSAGE: {message}", "Other" );

            this.MessageLines.ClearItems();

            this.MessageLines.Add( new TextItemViewModel( message ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        protected abstract void OnUserResponseRequired( object sender, EventArgs eventArgs );

        protected abstract void OnUserResponseTimeout( object sender, EventArgs eventArgs );
    }
}
