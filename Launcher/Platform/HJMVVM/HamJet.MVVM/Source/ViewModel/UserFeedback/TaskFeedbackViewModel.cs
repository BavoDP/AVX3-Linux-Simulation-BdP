using System;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class TaskFeedbackViewModel : FeedbackItemViewModel
    {
        private Column _column;
        private string _text;
        private TaskStatus _status;
        private double _percentageComplete;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public TaskFeedbackViewModel( ApplicationNotification notification, int level, Column column = Column.None )
            : base( level )
        {
            _column = column;
            _text = notification.Text;
            _status = TaskStatus.InProgress;
            _percentageComplete = 0.0;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool IsComplete
        {
            get
            {
                return ( ( this.Status == TaskStatus.Succeeded ) ||
                         ( this.Status == TaskStatus.Done ) ||
                         ( this.Status == TaskStatus.Failed ) ||
                         ( this.Status == TaskStatus.Aborted ) );
            }
        }

        public Column Column
        {
            get { return _column; }
        }

        public string Text 
        {
            get { return _text; }
            
            set
            {
                _text = value;

                base.SignalPropertyChanged( "Text" );
            }
        }

        public TaskStatus Status
        {
            get { return _status; }

            set
            {
                _status = value;

                base.SignalPropertyChanged( "Status" );
            }
        }

        public double PercentageComplete
        {
            get { return _percentageComplete; }

            set
            {
                _percentageComplete = value;

                base.SignalPropertyChanged( "PercentageComplete" );
                base.SignalPropertyChanged( "PercentageCompleteIsVisible" );
            }
        }

        public bool PercentageCompleteIsVisible
        {
            get { return _percentageComplete > 0.0; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool ProcessNotification( ApplicationNotification notification )
        {
            bool isProcessed = true;

            if ( notification.ApplicationEvent == ApplicationEvent.TaskSuccess )
            {
                this.Status = TaskStatus.Succeeded;

                if ( this.PercentageComplete > 0 )
                {
                    this.PercentageComplete = 100.0;
                }
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.TaskFailure )
            {
                this.Status = TaskStatus.Failed;
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.TaskEnd )
            {
                this.Status = TaskStatus.Done;

                if ( this.PercentageComplete > 0 )
                {
                    this.PercentageComplete = 100.0;
                }
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.TaskAbort )
            {
                this.Status = TaskStatus.Aborted;
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.ProgressUpdate )
            {
                this.PercentageComplete = notification.PercentageComplete;
            }
            else
            {
                isProcessed = false;
            }

            return isProcessed;
        }
    }
}
