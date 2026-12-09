using System;

namespace HamJet.MVVM.ViewModel
{
    public class GoToService
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public static event EventHandler GoToScreenEventHandler;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static void GoTo( string label )
        {
            if ( GoToScreenEventHandler != null )
            {
                GoToScreenEventHandler( label, EventArgs.Empty );
            }
        }
    }
}
