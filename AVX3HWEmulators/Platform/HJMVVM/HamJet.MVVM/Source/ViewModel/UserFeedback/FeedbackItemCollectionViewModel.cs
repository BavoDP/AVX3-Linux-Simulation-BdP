using System;
using System.Collections.Concurrent;

namespace HamJet.MVVM.ViewModel
{
    public class FeedbackItemCollectionViewModel : CollectionViewModel<FeedbackItemViewModel>
    {
        public FeedbackItemCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<FeedbackItemViewModel>();
        }
    }
}
