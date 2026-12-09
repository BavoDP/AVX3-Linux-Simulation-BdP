using System;
using System.Linq;
using System.Collections.Concurrent;
using System.Collections.ObjectModel;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class FeedbackSetViewModel : BaseViewModel
    {
        private int _levelOffset;
        private Column _column;

        private FeedbackItemCollectionViewModel _feedbackItemList;
        private ConcurrentStack<FeedbackItemViewModel> _feedbackItemStack;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FeedbackSetViewModel( int levelOffset = 0, Column column = Column.None )
        {
            _levelOffset = levelOffset;
            _column = column;

            _feedbackItemList = new FeedbackItemCollectionViewModel();
            _feedbackItemStack = new ConcurrentStack<FeedbackItemViewModel>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public FeedbackItemViewModel LatestLevel0FeedbackItem
        {
            get
            {
                FeedbackItemViewModel latestLevel0FeedbackItem = null;

                foreach ( FeedbackItemViewModel taskFeedbackItem in _feedbackItemList.Items )
                {
                    if ( taskFeedbackItem.Level == 0 )
                    {
                        latestLevel0FeedbackItem = taskFeedbackItem;
                    }
                }

                return latestLevel0FeedbackItem;
            }
        }

        public FeedbackItemViewModel LatestLevel1FeedbackItem
        {
            get
            {
                FeedbackItemViewModel latestLevel1FeedbackItem = null;

                foreach ( FeedbackItemViewModel taskFeedbackItem in _feedbackItemList.Items )
                {
                    if ( taskFeedbackItem.Level == 1 )
                    {
                        latestLevel1FeedbackItem = taskFeedbackItem;
                    }
                }

                return latestLevel1FeedbackItem;
            }
        }

        public FeedbackItemCollectionViewModel FeedbackItemList
        {
            get { return _feedbackItemList; }
        }

        public bool IsEmpty
        {
            get { return ( _feedbackItemList.Count == 0 ); }
        }

        public bool IsComplete
        {
            get { return ( ( _feedbackItemList.Count > 0 ) && 
                           ( _feedbackItemStack.Count == 0 ) &&
                           ( this.CompletedTopLevelTaskFeedbackCount > 0 ) );
            }
        }

        public Column Column
        {
            get { return _column; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private FeedbackItemViewModel ActiveItem
        {
            get
            {
                FeedbackItemViewModel item;

                _feedbackItemStack.TryPeek( out item );

                return item;
            }
        }

        private int NextLevel
        {
            get { return (_feedbackItemStack.Count + _levelOffset); }
        }

        private int CompletedTopLevelTaskFeedbackCount
        {
            get
            {
                Record.Detail( "COUNTING COMPLETED TOP LEVEL TASKS", "UserFeedback" );

                int completedTopLevelTaskFeedbackCount = 0;

                foreach ( FeedbackItemViewModel feedbackItem in _feedbackItemList.Items )
                {
                    if ( feedbackItem is TaskFeedbackViewModel )
                    {
                        var taskFeedback = feedbackItem as TaskFeedbackViewModel;

                        if ( ( ( taskFeedback.Level - _levelOffset ) == 0 ) &&
                             ( taskFeedback.IsComplete ) )
                        {
                            completedTopLevelTaskFeedbackCount += 1;
                        }
                    }
                    else if ( feedbackItem is ColumnatedFeedbackViewModel )
                    {
                        var columnatedFeedback = feedbackItem as ColumnatedFeedbackViewModel;

                        if ( ( ( columnatedFeedback.Level - _levelOffset ) == 0 ) &&
                             ( columnatedFeedback.Column0FeedbackSet.IsComplete &&
                               columnatedFeedback.Column1FeedbackSet.IsComplete ) )
                        {
                            completedTopLevelTaskFeedbackCount += 1;
                        }
                    }
                }

                Record.Detail( String.Format( "COMPLETED TOP LEVEL TASKS: {0}",
                                            completedTopLevelTaskFeedbackCount ), "UserFeedback" );

                return completedTopLevelTaskFeedbackCount;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool ProcessNotification( ApplicationNotification notification )
        {
            bool isProcessed = false;

            if ( ( notification.ApplicationEvent == ApplicationEvent.Error ) ||
                 ( notification.ApplicationEvent == ApplicationEvent.Info ) )
            {
                isProcessed = this.ProcessAlert( notification );
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.TaskStart )
            {
                isProcessed = this.ProcessTaskStart( notification );
            }
            else
            {
                if ( this.ActiveItem != null )
                {
                    bool activeItemIsComplete = false;

                    if ( this.ActiveItem is ColumnatedFeedbackViewModel )
                    {
                        if ( notification.IsColumnSpecific )
                        {
                            var columnatedFeedback = this.ActiveItem as ColumnatedFeedbackViewModel;

                            isProcessed = columnatedFeedback.ProcessNotification( notification );

                            activeItemIsComplete = columnatedFeedback.IsComplete;
                        }
                        else
                        {
                            // The notification is not a network specific notification so clear
                            // the active NetworkFeedback item
                            while ( ( this.ActiveItem != null ) &&
                                    ( this.ActiveItem is ColumnatedFeedbackViewModel ) )
                            {
                                this.ClearActiveFeedbackItem();
                            }

                            if ( ( this.ActiveItem != null ) &&
                                 ( this.ActiveItem is TaskFeedbackViewModel ) )
                            {
                                var taskFeedback = this.ActiveItem as TaskFeedbackViewModel;

                                isProcessed = taskFeedback.ProcessNotification( notification );

                                activeItemIsComplete = taskFeedback.IsComplete;
                            }
                        }
                    }
                    else
                    {
                        var taskFeedback = this.ActiveItem as TaskFeedbackViewModel;

                        isProcessed = taskFeedback.ProcessNotification( notification );

                        activeItemIsComplete = taskFeedback.IsComplete;
                    }

                    if ( activeItemIsComplete )
                    {
                        Record.Detail( String.Format( "Active item is complete: {0}", notification.ApplicationEvent ), "UserFeedback" );

                        this.ClearActiveFeedbackItem();
                    }
                    else
                    {
                        Record.Detail( String.Format( "Active item is not yet complete: {0}", notification.ApplicationEvent ), "UserFeedback" );
                    }
                }
                else
                {
                    Record.Error( String.Format( "Active item is NULL - unabled to process task notification: {0},{1}", notification.ApplicationEvent, notification.Column ), "UserFeedback" );
                }
            }

            base.SignalPropertyChanged( "LatestLevel0FeedbackItem" );
            base.SignalPropertyChanged( "LatestLevel1FeedbackItem" );

            return isProcessed;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private bool ProcessAlert( ApplicationNotification notification )
        {
            bool isProcessed = false;

            if ( this.ActiveItem != null )
            {
                if ( this.ActiveItem is ColumnatedFeedbackViewModel )
                {
                    if ( notification.IsColumnSpecific )
                    {
                        var columnatedFeedback = this.ActiveItem as ColumnatedFeedbackViewModel;

                        isProcessed = columnatedFeedback.ProcessNotification( notification );
                    }
                    else
                    {
                        isProcessed = true;
                    }
                }
                else
                {
                    this.AddAlert( notification );

                    isProcessed = true;
                }
            }
            else
            {
                if ( notification.IsColumnSpecific )
                {
                    var columnatedFeedback = new ColumnatedFeedbackViewModel( notification, this.NextLevel );

                    isProcessed = columnatedFeedback.ProcessNotification( notification );

                    this.RecordItem( columnatedFeedback );
                }
                else
                {
                    this.AddAlert( notification );

                    isProcessed = true;
                }
            }

            return isProcessed;
        }

        private bool ProcessTaskStart( ApplicationNotification notification )
        {
            bool isProcessed = false;

            if ( this.ActiveItem != null )
            {
                if ( this.ActiveItem is ColumnatedFeedbackViewModel )
                {
                    if ( notification.IsColumnSpecific )
                    {
                        var columnatedFeedback = this.ActiveItem as ColumnatedFeedbackViewModel;

                        isProcessed = columnatedFeedback.ProcessNotification( notification );
                    }
                    else
                    {
                        // Stop using active NetworkFeedback item
                        this.ClearActiveFeedbackItem();

                        this.RecordItem( new TaskFeedbackViewModel( notification, this.NextLevel, this.Column ) );

                        isProcessed = true;
                    }
                }
                else if ( this.ActiveItem is TaskFeedbackViewModel )
                {
                    if ( notification.IsColumnSpecific )
                    {
                        this.RecordItem( new ColumnatedFeedbackViewModel( notification, this.NextLevel ) );

                        isProcessed = true;
                    }
                    else
                    {
                        this.RecordItem( new TaskFeedbackViewModel( notification, this.NextLevel, this.Column ) );

                        isProcessed = true;
                    }
                }
            }
            else
            {
                if ( notification.IsColumnSpecific )
                {
                    this.RecordItem( new ColumnatedFeedbackViewModel( notification, this.NextLevel ) );

                    isProcessed = true;
                }
                else
                {
                    this.RecordItem( new TaskFeedbackViewModel( notification, this.NextLevel, this.Column ) );

                    isProcessed = true;
                }
            }

            return isProcessed;
        }

        private void RecordItem( FeedbackItemViewModel feedbackItem )
        {
            _feedbackItemStack.Push( feedbackItem );
            _feedbackItemList.Add( feedbackItem );
        }

        private void AddAlert( ApplicationNotification notification )
        {
            int alertLevel = this.NextLevel;

            if ( this.ActiveItem == null )
            {
                alertLevel -= 1;
            }

            _feedbackItemList.Add( new AlertFeedbackViewModel( notification, this.NextLevel, this.Column ) );
        }

        private void ClearActiveFeedbackItem()
        {
            FeedbackItemViewModel item;

            _feedbackItemStack.TryPop( out item );
        }
    }
}
