using System;

namespace HamJet.MVVM.ViewModel
{
    public abstract class ScreenViewModel : BaseViewModel
    {
        private bool _isOpen;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////

        public event EventHandler BackToPreviousScreenEventHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ScreenViewModel()
            : base()
        {
            this.IsOpen = false;

            this.BackToPreviousScreenCommand = new CommandViewModel( "Home", new RelayCommandViaTask( param => this.HandleBackToPreviousScreenCommand() ) );
        }


        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        public CommandViewModel BackToPreviousScreenCommand { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public virtual bool IsOpen
        {
            get => _isOpen;

            set
            {
                _isOpen = value;
                base.SignalPropertyChanged();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void Open()
        {
            this.IsOpen = true;

            this.SetCommandState();
        }

        public virtual void Close()
        {
            this.IsOpen = false;
        }

        public virtual bool CloseConfirmationIsRequired()
        {
            return false;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual void DisableCommands()
        { }

        protected virtual void SetCommandState()
        { }

        protected void OnSequenceStarted( object sender, EventArgs arguments )
        {
            this.SetCommandState();
        }

        protected void OnSequenceStopped( object sender, EventArgs arguments )
        {
            this.SetCommandState();
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

        protected void HandleBackToPreviousScreenCommand()
        {
            this.BackToPreviousScreenEventHandler?.Invoke( this, EventArgs.Empty );
        }

    }
}
