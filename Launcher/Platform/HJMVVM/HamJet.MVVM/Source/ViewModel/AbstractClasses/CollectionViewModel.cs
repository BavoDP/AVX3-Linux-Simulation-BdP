using System;
using System.Linq;
using System.ComponentModel;
using System.Windows.Threading;
using System.Collections.Generic;
using System.Collections.Concurrent;
using System.Collections.ObjectModel;

namespace HamJet.MVVM.ViewModel
{
    public abstract class CollectionViewModel<ItemViewModelT> : BaseViewModel
        where ItemViewModelT : ItemViewModel
    {
        protected ItemViewModelT _selectedItem;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<ItemEventArgs> ItemAddedHandler;
        public event EventHandler<ItemEventArgs> ItemRemovedHandler;
        public event EventHandler<ItemEventArgs> ItemSelectedHandler;
        public event EventHandler<ItemEventArgs> ItemDeselectedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CollectionViewModel()
            : base()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Return the visible items of the collection in order
        /// </summary>
        public IEnumerable<ItemViewModelT> Items
        {
            get
            {
                List<ItemViewModelT> items = new List<ItemViewModelT>();
                items.AddRange( this.InternalItems.Where( item => item.IsVisible ) );

                if ( this.CustomFilter != null )
                {
                    items = items.FindAll( this.CustomFilter );
                }

                if ( this.CustomOrderComparison != null )
                {
                    items.Sort( this.CustomOrderComparison );
                    return items;
                }
                else
                {
                    return items.OrderBy( item => item.OrderIndex );
                }
            }
        }

        /// <summary>
        /// Return the visible items of the collection in reverse order
        /// Note that this uses ItemViewModel.ReverseOrderIndex (or it's override) to
        /// determine sort order
        /// </summary>
        public IEnumerable<ItemViewModelT> ItemsReversed
        {
            get
            {
                Collection<ItemViewModelT> items = new Collection<ItemViewModelT>();

                foreach ( ItemViewModelT item in this.InternalItems )
                {
                    if ( item.IsVisible )
                    {
                        items.Add( item );
                    }
                }

                return items.OrderBy( item => item.ReverseOrderIndex );
            }
        }

        /// <summary>
        /// Return the items of the collection in order
        /// </summary>
        public IEnumerable<ItemViewModelT> AllItems
        {
            get
            {
                List<ItemViewModelT> items = new List<ItemViewModelT>();

                foreach ( ItemViewModelT item in this.InternalItems )
                {
                    items.Add( item );
                }

                if ( this.CustomOrderComparison != null )
                {
                    items.Sort( this.CustomOrderComparison );
                    return items;
                }
                else
                {
                    return items.OrderBy( item => item.OrderIndex );
                }
            }
        }

        /// <summary>
        /// Return the items of the collection in order
        /// </summary>

        public ItemViewModelT FirstItem => ( this.InternalItems.Count > 0 ) ? this.InternalItems.First() : null;

        public ItemViewModelT OnlyItem => ( this.InternalItems.Count == 1 ) ? this.FirstItem : null;

        public ItemViewModelT LastItem => ( this.InternalItems.Count > 0 ) ? this.InternalItems.Last() : null;

        public int Count => this.InternalItems.Count;

        public bool IsEmpty => ( this.InternalItems.Count == 0 );

        public ItemViewModelT SelectedItem
        {
            get { return _selectedItem; }

            set
            {
                _selectedItem = value;

                base.SignalPropertyChanged();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        protected BlockingCollection<ItemViewModelT> InternalItems { get; set; }

        protected Comparison<ItemViewModelT> CustomOrderComparison { get; set; }

        protected Predicate<ItemViewModelT> CustomFilter { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void Add( ItemViewModelT itemToAdd )
        {
            if ( itemToAdd != null )
            {
                this.AddInternalItem( itemToAdd );
            }
        }

        public virtual void Add( IEnumerable<ItemViewModelT> itemsToAdd )
        {
            if ( itemsToAdd != null )
            {
                foreach ( var item in itemsToAdd )
                {
                    this.Add( item );
                }
            }
        }

        public bool RemoveSelectedItem( bool updateView = true )
        {
            bool removed = false;

            ItemViewModelT itemToRemove = this.SelectedItem;

            if ( itemToRemove != null )
            {
                removed = this.Remove( itemToRemove, updateView );

                itemToRemove.IsSelected = false;
                this.SelectedItem = null;
            }

            return removed;
        }

        public bool Remove( ItemViewModelT itemToRemove, bool updateView = true )
        {
            bool removed = false;
            ItemViewModelT removedItem = null;

            // PENDING - This algorithm for removing specific items will
            // only work if the InternalItems BlockingCollection is created using a
            // FIFO collection. This is the case for ConcurrentQueue, which is the default.
            int originalCount = this.InternalItems.Count;
            for ( int i = 0; i < originalCount; i++ )
            {
                if ( ( this.InternalItems.TryTake( out ItemViewModelT removalCandidate ) ) &&
                     ( removalCandidate != null ) )
                {
                    // If this isn't the item we are looking for, or it is but we
                    // already removed it once, put it back in the list.
                    if ( !this.ItemsMatch( removalCandidate, itemToRemove ) || removed )
                    {
                        this.InternalItems.Add( removalCandidate );
                    }
                    else
                    {
                        removedItem = removalCandidate;
                        removedItem.PropertyChanged -= this.OnItemViewModelPropertyChanged;
                        removed = true;
                        // Don't break! We have to cycle through the entire list
                        // to ensure that the order is the same after the remove
                    }
                }
            }

            if ( removed )
            {
                this.SignalItemRemoved( removedItem );

                if ( updateView )
                {
                    this.Refresh();
                }
            }

            return removed;
        }

        public void ClearItems()
        {
            this.SelectedItem = null;

            while ( this.InternalItems.TryTake( out _ ) ) { }

            this.Refresh();
        }

        public virtual void Refresh()
        {
            base.SignalPropertyChanged( nameof( this.Items ) );
            base.SignalPropertyChanged( nameof( this.ItemsReversed ) );
            base.SignalPropertyChanged( nameof( this.AllItems ) );
            base.SignalPropertyChanged( nameof( this.FirstItem ) );
            base.SignalPropertyChanged( nameof( this.OnlyItem ) );
            base.SignalPropertyChanged( nameof( this.LastItem ) );
            base.SignalPropertyChanged( nameof( this.Count ) );
            base.SignalPropertyChanged( nameof( this.IsEmpty ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual bool ItemsMatch( ItemViewModelT item1, ItemViewModelT item2 )
        {
            return item1 == item2;
        }

        protected void AddInternalItem( ItemViewModelT itemViewModelToAdd )
        {
            itemViewModelToAdd.PropertyChanged += this.OnItemViewModelPropertyChanged;

            this.InternalItems.Add( itemViewModelToAdd );

            this.SignalItemAdded( itemViewModelToAdd );

            this.Refresh();
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Signallers
        ///////////////////////////////////////////////////////////////////////
        private void SignalItemAdded( ItemViewModelT itemViewModel )
        {
            this.SignalEvent( this.ItemAddedHandler, new ItemEventArgs( itemViewModel ) );
        }

        private void SignalItemRemoved( ItemViewModelT itemViewModel )
        {
            this.SignalEvent( this.ItemRemovedHandler, new ItemEventArgs( itemViewModel ) );
        }

        protected void SignalItemSelected( ItemViewModelT itemViewModel )
        {
            this.SignalEvent( this.ItemSelectedHandler, new ItemEventArgs( itemViewModel ) );
        }

        protected void SignalItemDeselected( ItemViewModelT itemViewModel )
        {
            this.SignalEvent( this.ItemDeselectedHandler, new ItemEventArgs( itemViewModel ) );
        }

        private void SignalEvent( EventHandler<ItemEventArgs> eventHandler, ItemEventArgs eventArguments )
        {
            var parameters = new SignalEventParameters( eventHandler, eventArguments );

            this.DoSignalEvent( parameters );
        }

        private void DoSignalEvent( object parametersObject )
        {
            var parameters = parametersObject as SignalEventParameters;

            EventHandler<ItemEventArgs> eventHandler = parameters.EventHandler;
            ItemEventArgs eventArguments = parameters.EventArguments;

            if ( eventHandler != null )
            {
                Delegate[] delegates = eventHandler.GetInvocationList();

                foreach ( EventHandler<ItemEventArgs> eventHandlerDelegate in delegates )
                {
                    if ( ( eventHandlerDelegate.Target is DispatcherObject dispatcherObject ) &&
                         ( dispatcherObject.CheckAccess() == false ) )
                    {
                        // Invoke eventHandler delegate in the target dispatcher's thread
                        //
                        dispatcherObject.Dispatcher.Invoke( DispatcherPriority.DataBind, eventHandlerDelegate, this, eventArguments );
                    }
                    else
                    {
                        // Invoke eventHandler delegate in this thread
                        //
                        eventHandlerDelegate( this, eventArguments );
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnItemViewModelPropertyChanged( object sender, PropertyChangedEventArgs propertyChangedArgs )
        {
            ItemViewModelT itemViewModel = sender as ItemViewModelT;

            // Make sure that the property name we're referencing is valid.
            // This is a debugging technique, and does not execute in a Release build.
            itemViewModel.VerifyPropertyName( nameof( itemViewModel.IsSelected ) );
            itemViewModel.VerifyPropertyName( nameof( itemViewModel.OrderIndex ) );
            itemViewModel.VerifyPropertyName( nameof( itemViewModel.ReverseOrderIndex ) );

            if ( propertyChangedArgs.PropertyName == nameof( itemViewModel.IsSelected ) )
            {
                if ( itemViewModel.IsSelected )
                {
                    try
                    {
                        this.SelectedItem = itemViewModel;

                        this.SignalItemSelected( itemViewModel );
                    }
                    catch ( Exception exception )
                    {
                        throw new Exception( "Unable to signal ItemSelected", exception );
                    }
                }
                else
                {
                    try
                    {
                        if ( ( this.SelectedItem != null ) &&
                             ( this.SelectedItem == itemViewModel ) )
                        {
                            this.SelectedItem = null;
                        }

                        this.SignalItemDeselected( itemViewModel );
                    }
                    catch ( Exception exception )
                    {
                        throw new Exception( "Unable to signal ItemDeselected", exception );
                    }
                }
            }
            else if ( propertyChangedArgs.PropertyName.Equals( nameof( itemViewModel.OrderIndex ) ) ||
                      propertyChangedArgs.PropertyName.Equals( nameof( itemViewModel.ReverseOrderIndex ) ) )
            {
                // Order of Items has been changed - the UI must be told
                this.SignalPropertyChanged( nameof( this.Items ) );
            }
            else
            {
                // Not handling this Property Changed
            }
        }
    }
}

