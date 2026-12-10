using System;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class AlertFeedbackViewModel : FeedbackItemViewModel
    {
        private Column _column;
        private string _text;
        private AlertFeedbackType _type;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AlertFeedbackViewModel( ApplicationNotification notification, int level, Column column = Column.None )
            : base( level )
        {
            _column = column;
            _text = notification.Text;

            if ( notification.ApplicationEvent == ApplicationEvent.Info )
            {
                _type = AlertFeedbackType.Event;
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.Error )
            {
                _type = AlertFeedbackType.Exception;
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.Exception )
            {
                _type = AlertFeedbackType.Exception;
            }
            else if ( notification.ApplicationEvent == ApplicationEvent.Timeout )
            {
                _type = AlertFeedbackType.Timeout;
            }
            else
            {
                _type = AlertFeedbackType.None;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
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

        public AlertFeedbackType Type
        {
            get { return _type; }

            set
            {
                _type = value;

                base.SignalPropertyChanged( "Type" );
            }
        }
    }
}

