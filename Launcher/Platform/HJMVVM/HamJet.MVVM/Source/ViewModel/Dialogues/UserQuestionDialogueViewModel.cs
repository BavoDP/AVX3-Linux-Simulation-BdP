using System;
using System.Collections.ObjectModel;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class UserResponseEventArgs : EventArgs
    {
        public UserResponseEventArgs( UserAnswer response )
        {
            this.Response = response;
        }

        public UserAnswer Response { get; set; }
    }

    public class UserQuestionDialogueViewModel : UserDialogueViewModel
    {
        private string _defaultYesDisplayName;
        private string _defaultNoDisplayName;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<UserResponseEventArgs> ResponseEventHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UserQuestionDialogueViewModel()
            : base()
        {
            _defaultYesDisplayName = "Yes";
            _defaultNoDisplayName = "No";
            this.YesResponse = new CommandViewModel( _defaultYesDisplayName, new RelayCommand( param => this.YesResponseHandler() ), automationID: "YesResponse" );
            this.NoResponse = new CommandViewModel( _defaultNoDisplayName, new RelayCommand( param => this.NoResponseHandler() ) , automationID: "NoResponse");

            QuestionDialogue.ResponseRequiredEventHandler += this.OnUserResponseRequired;
            QuestionDialogue.ResponseTimeoutHandler += this.OnUserResponseTimeout;
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel YesResponse { get; private set; }

        private void YesResponseHandler()
        {
            base.Close();

            this.ResponseEventHandler?.Invoke( this, new UserResponseEventArgs( UserAnswer.Yes ) );

            QuestionDialogue.Respond( new UserResponse<UserAnswer>( UserAnswer.Yes ) );
        }

        public CommandViewModel NoResponse { get; private set; }

        private void NoResponseHandler()
        {
            base.Close();

            this.ResponseEventHandler?.Invoke( this, new UserResponseEventArgs( UserAnswer.No ) );

            QuestionDialogue.Respond( new UserResponse<UserAnswer>( UserAnswer.No ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void SetResponseDisplayNames( string yesResponseDisplayName, string noResponseDisplayName )
        {
            this.YesResponse.DisplayName = yesResponseDisplayName;
            this.NoResponse.DisplayName = noResponseDisplayName;
        }

        public void ResetResponseDisplayNames()
        {
            this.YesResponse.DisplayName = _defaultYesDisplayName;
            this.NoResponse.DisplayName = _defaultNoDisplayName;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        protected override void OnUserResponseRequired( object sender, EventArgs eventArgs )
        {
            base.Open( QuestionDialogue.Message );
        }

        protected override void OnUserResponseTimeout( object sender, EventArgs eventArgs )
        {
            base.Close();
        }
    }
}
