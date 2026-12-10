using System;
using System.Collections.Concurrent;
using System.Collections.ObjectModel;
using HamJet.MVVM.ViewModel;
using System.Collections.Generic;


namespace HamJet.MVVM.ViewModel
{
    public class StageCollectionViewModel : CollectionViewModel<StageViewModel>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public StageCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<StageViewModel>();
        }
    }
}