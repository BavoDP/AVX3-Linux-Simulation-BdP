using System;
using System.Collections.Concurrent;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewModel
{
    public class ProcedureCollectionViewModel : CollectionViewModel<ProcedureViewModel>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public ProcedureCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<ProcedureViewModel>();
        }
    }
}