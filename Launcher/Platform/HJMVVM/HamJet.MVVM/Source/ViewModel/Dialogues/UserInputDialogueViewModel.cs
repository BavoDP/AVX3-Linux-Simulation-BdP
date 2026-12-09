using System;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class UserInputDialogueViewModel : UserDialogueViewModel
    {
        private string _input;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UserInputDialogueViewModel()
            : base()
        {
            this.Input = String.Empty;

            this.OKResponse = new CommandViewModel( "OK", new RelayCommand( param => this.OKResponseHandler() ) );
            this.CancelResponse = new CommandViewModel( "Cancel", new RelayCommand( param => this.CancelResponseHandler() ) );

            InputDialogue<string>.ResponseRequiredEventHandler += this.OnUserResponseRequired;
            InputDialogue<string>.ResponseTimeoutHandler += this.OnUserResponseTimeout;

            this.SetCommandState();
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel OKResponse { get; private set; }

        private void OKResponseHandler()
        {
            if ( this.Input != String.Empty )
            {
                base.Close();

                InputDialogue<string>.Respond( new UserResponse<string>( this.Input ) );
            }
        }

        public CommandViewModel CancelResponse { get; private set; }

        private void CancelResponseHandler()
        {
            base.Close();

            InputDialogue<string>.Respond( new UserResponse<string>( String.Empty ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Input
        {
            get => _input;

            set
            {
                _input = value;

                this.SetCommandState();

                base.SignalPropertyChanged( nameof( this.Input ) );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void SetCommandState()
        {
            if ( this.OKResponse != null )
            {
                //( this.Input != String.Empty )
                this.OKResponse.IsEnabled = true;
            }

            if ( this.CancelResponse != null )
            {
                this.CancelResponse.IsEnabled = InputDialogue<string>.IsCancelable;
                this.CancelResponse.IsVisible = InputDialogue<string>.IsCancelable;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        protected override void OnUserResponseRequired( object sender, EventArgs eventArgs )
        {
            this.SetCommandState();
            base.Open( InputDialogue<string>.Message );
        }

        protected override void OnUserResponseTimeout( object sender, EventArgs eventArgs )
        {
            base.Close();
        }
    }
}
