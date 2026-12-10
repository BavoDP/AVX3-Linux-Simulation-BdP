using System;

namespace HamJet.MVVM.ViewModel
{
    public abstract class ChildCollectionViewModel<ParentViewModelT, ItemViewModelT> : CollectionViewModel<ItemViewModelT>
        where ParentViewModelT : ItemViewModel
        where ItemViewModelT : ItemViewModel, new()
    { 
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ChildCollectionViewModel( ParentViewModelT parent )
            : base()
        {
            this.Parent = parent;
        }

        public ChildCollectionViewModel()
            : base()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ParentViewModelT Parent { get; protected set; }
    }
}
