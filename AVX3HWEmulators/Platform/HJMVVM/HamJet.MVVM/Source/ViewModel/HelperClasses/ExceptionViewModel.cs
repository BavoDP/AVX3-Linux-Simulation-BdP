using System;

namespace HamJet.MVVM.ViewModel
{
    public class ExceptionViewModel : BaseViewModel
    {
        private Exception _exception;
        private bool _isActive;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ExceptionViewModel()
        {
            _isActive = false;

            base.SignalPropertyChanged( "Text" );
            base.SignalPropertyChanged( "IsActive" );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public string Text
        {
            get
            {
                string text = String.Empty;

                if ( _exception != null )
                {
                    text = _exception.ToString();
                }

                return text;
            }
        }

        public bool IsActive
        {
            get { return _isActive; }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void PopulateWith( Exception exception )
        {
            _exception = exception;
            _isActive = true;

            base.SignalPropertyChanged( "Text" );
            base.SignalPropertyChanged( "IsActive" );
        }
    }
}
