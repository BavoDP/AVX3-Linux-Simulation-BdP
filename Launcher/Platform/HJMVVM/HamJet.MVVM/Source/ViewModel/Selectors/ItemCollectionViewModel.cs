using System;
using System.Collections.Concurrent;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewModel
{
    public class ItemCollectionViewModel<ViewModelT> : CollectionViewModel<ViewModelT> where ViewModelT : ItemViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public ItemCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<ViewModelT>();
        }
    }
}