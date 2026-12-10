using System;
using System.Windows;
using System.Windows.Controls;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources.TemplateSelectors
{
    public class FeedbackItemTemplateSelector : DataTemplateSelector
    {
        public DataTemplate TaskFeedbackView { get; set; }
        public DataTemplate AlertFeedbackView { get; set; }
        public DataTemplate NetworkFeedbackView { get; set; }

        public override DataTemplate SelectTemplate( object item,
                                                     DependencyObject container )
        {
            DataTemplate feedbackItemSummaryView = null;

            if ( item is TaskFeedbackViewModel )
            {
                feedbackItemSummaryView = this.TaskFeedbackView;
            }
            else if ( item is AlertFeedbackViewModel )
            {
                feedbackItemSummaryView = this.AlertFeedbackView;
            }
            else if ( item is ColumnatedFeedbackViewModel )
            {
                feedbackItemSummaryView = this.NetworkFeedbackView;
            }

            return feedbackItemSummaryView;
        }
    }
}
