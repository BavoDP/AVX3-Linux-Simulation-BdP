using HamJet.Data.Utilities;
using System;

namespace HamJet.MVVM.ViewModel
{
    public class ItemParentChangedEventArgs : EventArgs
    {
        public ItemParentChangedEventArgs(ItemViewModel oldParent, ItemViewModel newParent)
        {
            this.OldParent = oldParent;
            this.NewParent = newParent;
        }

        public ItemViewModel OldParent { get; private set; }
        public ItemViewModel NewParent { get; private set; }
    }

    public abstract class ItemViewModel : BaseViewModel
    {
        protected bool _isSelected;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ItemViewModel( object modelItem, string automationID="" )
            : base( "", automationID )
        {
            this.Parent = null;
            this.ModelItem = modelItem;

            _isSelected = false;

            this.IsVisible = true;

            this.AllowSelectionAction = true;
        }

        public ItemViewModel( ItemViewModel parent, object modelItem, string automationID="" )
            : base( "", automationID )
        {
            this.Parent = parent;
            this.ModelItem = modelItem;

            _isSelected = false;

            this.IsVisible = true;

            this.AllowSelectionAction = true;
        }

        ///////////////////////////////////////////////////////////////////////
        // EventHandlers
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<ItemParentChangedEventArgs> ItemParentChangedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Command Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel DeleteItemCommand { get; protected set; }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public virtual int OrderIndex => 0;

        public virtual int ReverseOrderIndex => ( -1 * this.OrderIndex );

        public virtual bool IsVisible { get; set; }

        public virtual bool IsSelected
        {
            get => _isSelected;
            set
            {
                if ( value != _isSelected )
                {
                    _isSelected = value;
                    base.SignalPropertyChanged();
                }
            }
        }

        // The AllowSelectionAction flag provides the ability to prevent recursive calls to item.IsSelected = true
        // where linked items are being auto-selected
        public bool AllowSelectionAction { get; set; }

        public ItemViewModel Parent { get; protected set; }

        public object ModelItem { get; protected set; }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Methods
        ///////////////////////////////////////////////////////////////////////
        public virtual void SyncToModelItem() {}

        public void ChangeParent( ItemViewModel newParent )
        {
            ItemViewModel oldParent = this.Parent;
            this.Parent = newParent;
            this.ItemParentChangedHandler?.Invoke( this, new ItemParentChangedEventArgs( oldParent, newParent ) );
        }
    }
}
