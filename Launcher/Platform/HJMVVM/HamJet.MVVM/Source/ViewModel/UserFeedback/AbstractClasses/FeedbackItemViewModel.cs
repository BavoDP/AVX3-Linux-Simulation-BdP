using System;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class FeedbackItemViewModel : ItemViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FeedbackItemViewModel()
            : base( null )
        {
            this.Level = 0;
        }

        public FeedbackItemViewModel( int level = 0 )
            : base( null )
        {
            this.Level = level;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public int Level { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual bool ProcessNotification( ApplicationNotification notification )
        {
            return false;
        }
    }
}
