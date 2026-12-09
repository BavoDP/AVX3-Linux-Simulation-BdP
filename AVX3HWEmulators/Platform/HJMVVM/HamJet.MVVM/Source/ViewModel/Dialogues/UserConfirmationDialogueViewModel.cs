using System;
using System.Collections.ObjectModel;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class UserConfirmationDialogueViewModel : UserDialogueViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UserConfirmationDialogueViewModel()
            : base()
        {
            this.OKResponse = new CommandViewModel( "OK", new RelayCommand( param => this.OKResponseHandler() ) , automationID: "OKResponse");

            InputDialogue<UserConfirmation>.ResponseRequiredEventHandler += this.OnUserResponseRequired;
            InputDialogue<UserConfirmation>.ResponseTimeoutHandler += this.OnUserResponseTimeout;

            this.SetCommandState();
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel OKResponse { get; private set; }

        private void OKResponseHandler()
        {
            base.Close();
            InputDialogue<UserConfirmation>.Respond( new UserResponse<UserConfirmation>( UserConfirmation.OK ) );
        }

        public string Message => "Goodbye";

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void SetCommandState()
        {
            if ( this.OKResponse != null )
            {
                this.OKResponse.IsEnabled = true;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        protected override void OnUserResponseRequired( object sender, EventArgs eventArgs )
        {
            base.Open( InputDialogue<UserConfirmation>.Message );
        }

        protected override void OnUserResponseTimeout( object sender, EventArgs eventArgs )
        {
            base.Close();
        }
    }
}
