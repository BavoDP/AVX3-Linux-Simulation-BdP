using System;
using System.Linq;
using System.Collections.Concurrent;
using System.Collections.ObjectModel;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class ColumnatedFeedbackViewModel : FeedbackItemViewModel
    {
        private FeedbackSetViewModel _column0FeedbackSet;
        private FeedbackSetViewModel _column1FeedbackSet;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ColumnatedFeedbackViewModel( ApplicationNotification notification, int level = 0 )
            : base( level )
        {
            _column0FeedbackSet = new FeedbackSetViewModel( level, Column.Column0 );
            _column1FeedbackSet = new FeedbackSetViewModel( level, Column.Column1 );

            this.ProcessNotification( notification );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public FeedbackSetViewModel Column0FeedbackSet
        {
            get { return _column0FeedbackSet; }
        }

        public FeedbackSetViewModel Column1FeedbackSet
        {
            get { return _column1FeedbackSet; }
        }

        public bool IsComplete
        {
            get { return ( _column0FeedbackSet.IsComplete && _column1FeedbackSet.IsComplete ); }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool ProcessNotification( ApplicationNotification notification )
        {
            bool isProcessed = false;

            if ( notification.Column == Column.Column0 )
            {
                // Clear the column as the notification has now been routed to the 
                // column specific feedback set
                notification.Column = Column.None;

                isProcessed = _column0FeedbackSet.ProcessNotification( notification );
            }
            else if ( notification.Column == Column.Column1 )
            {
                // Clear the column as the notification has now been routed to the 
                // column specific feedback set
                notification.Column = Column.None;

                isProcessed = _column1FeedbackSet.ProcessNotification( notification );
            }

            return isProcessed;
        }
    }
}