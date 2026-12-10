using System.Windows;
using System.Windows.Input;
using System.Windows.Controls;

using HamJet.Diagnostics.App;
using HamJet.MVVM.ViewModel;

using CodeBehindHelpers = HamJet.MVVM.HelperClasses.CodeBehindHelpers;

namespace HamJet.MVVM.ViewResources
{
    /// <summary>
    /// Interaction logic for UserFeedbackView.xaml
    /// </summary>
    public partial class UserFeedbackView : ResourceDictionary
    {
        private static UserFeedbackViewModel _userFeedback;

        public UserFeedbackView()
        {
            InitializeComponent();
        }

        public void FeedbackSummaryMouseUp( object sender, MouseButtonEventArgs e )
        {
            Record.Detail( "MOUSEUP", "UserFeedback" );

            if ( _userFeedback == null )
            {
                Record.Detail( "Finding Feedback", "UserFeedback" );

                Grid userFeedbackGrid = CodeBehindHelpers.FindChild<Grid>( Application.Current.MainWindow, "UserFeedbackGrid" );

                if ( userFeedbackGrid != null )
                {
                    _userFeedback = userFeedbackGrid.DataContext as UserFeedbackViewModel;
                }
            }

            if ( _userFeedback != null )
            {
                Record.Detail( "Feedback FOUND", "UserFeedback" );

                _userFeedback.OpenHistory();
            }
            else
            {
                Record.Detail( "Feedback NOT FOUND", "UserFeedback" );
            }
        }

        public void FeedbackHistoryMouseUp( object sender, MouseButtonEventArgs e )
        {
            if ( _userFeedback == null )
            {
                Grid userFeedbackGrid = CodeBehindHelpers.FindChild<Grid>( Application.Current.MainWindow, "UserFeedbackGrid" );

                if ( userFeedbackGrid != null )
                {
                    _userFeedback = userFeedbackGrid.DataContext as UserFeedbackViewModel;
                }
            }

            if ( _userFeedback != null )
            {
                _userFeedback.CloseHistory();
            }
        }

    }
}
