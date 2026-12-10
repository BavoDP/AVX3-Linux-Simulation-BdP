using System;
using System.Collections.Concurrent;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewModel
{
    public class SequenceCollectionViewModel : CollectionViewModel<SequenceViewModel>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public SequenceCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<SequenceViewModel>();
        }
    }
}