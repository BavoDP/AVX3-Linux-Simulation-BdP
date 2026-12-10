using System;
using System.Threading;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public abstract class SelectorViewModel : BaseViewModel
    {
        protected AutoResetEvent _deselectComplete;
        private bool _isInternalDeselect;

        protected ItemViewModel _selectedItem;
        protected ItemViewModel _previousItem;

        private bool _viewIsVisible = true;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler ItemSelectedHandler;
        public event EventHandler ItemDeselectedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SelectorViewModel( string automationID="" )
            : base( "", automationID )
        {
            _deselectComplete = new AutoResetEvent( false );
            _isInternalDeselect = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public virtual string Name { get { return ""; } }

        public bool TraceOn { get; set; } = false;

        public bool ViewIsVisible
        {
            get => _viewIsVisible;
            set
            {
                if ( _viewIsVisible != value )
                {
                    _viewIsVisible = value;
                    this.SignalPropertyChanged();
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void AddSelectionHandlers()
        {
        }

        public virtual void ClearSelectionHandlers()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected bool ItemIsSelected<T>()
        {
            if ( _selectedItem == null )
            {
                return false;
            }
            else
            {
                Type selectedItemType = _selectedItem.GetType();

                if ( ( selectedItemType == typeof( T ) ) ||
                     ( this.IsDerivedFrom( selectedItemType, typeof( T ) ) ) )
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }

        }

        protected bool ItemWasSelected<T>()
        {
            if ( _previousItem == null )
            {
                return false;
            }
            else
            {
                Type previousItemType = _previousItem.GetType();

                if ( ( previousItemType == typeof( T ) ) ||
                     ( this.IsDerivedFrom( previousItemType, typeof( T ) ) ) )
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }

        }

        protected abstract bool IgnoreSelectItem( ItemViewModel item );

        protected virtual string ItemTypeName( ItemViewModel item )
        {
            string typeName = item.GetType().Name;

            return typeName.Replace( "ViewModel", String.Empty );

        }

        protected virtual bool SkipParent( ItemViewModel item )
        {
            return false;

        }

        protected virtual bool SelectParent()
        {
            return true;
        }

        protected virtual bool ClearSelectedItemIfNotSelectingParent()
        {
            return false;
        }

        protected virtual void DoSelectionAction( ItemViewModel item )
        {
        }

        protected virtual void DoDeselectionAction( ItemViewModel item )
        {
        }


        protected virtual bool AllowDeselectionOfSelectedItem()
        {
            return true;
        }

        protected void SignalItemSelected( ItemViewModel item )
        {
            this.ItemSelectedHandler?.Invoke( item, EventArgs.Empty );
        }

        protected void SignalItemDeselected( ItemViewModel item )
        {
            this.ItemDeselectedHandler?.Invoke( item, EventArgs.Empty );
        }

        private bool IsDerivedFrom( Type itemType, Type baseType )
        {
            bool isDerivedFrom = false;

            while ( itemType.BaseType != null )
            {
                if ( itemType.BaseType == baseType )
                {
                    isDerivedFrom = true;

                    break;
                }

                itemType = itemType.BaseType;
            }

            return isDerivedFrom;

        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public virtual void OnItemSelected( object sender, ItemEventArgs itemSelectedArgs )
        {
            // Ignore Selection when view is not visible (this is used to switch between the LayoutItemSelectorViewModel (used in 'Layout View')
            // and the CrossSegmentUnitSelectorViewModel (used in 'Cable View')
            if ( !this.ViewIsVisible )
            {
                return;
            }

            ItemViewModel item = itemSelectedArgs.Item;

            if ( item != null )
            {
                if ( this.TraceOn )
                {
                    Record.Detail( String.Format( "{0} selected", this.ItemTypeName( item ) ), "Selection" );
                }

                if ( _selectedItem != null )
                {
                    if ( this.TraceOn )
                    {
                        Record.Detail( String.Format( "_selectedItem={0}", this.ItemTypeName( _selectedItem ) ), "Selection" );
                    }
                }

                if ( _previousItem != null )
                {
                    if ( this.TraceOn )
                    {
                        Record.Detail( String.Format( "_previousItem={0}", this.ItemTypeName( _previousItem ) ), "Selection" );
                    }
                }

                if ( this.IgnoreSelectItem( item ) )
                {
                    if ( this.TraceOn )
                    {
                        Record.Detail( String.Format( "Ignoring SelectItem for {0}", this.ItemTypeName( item ) ), "Selection" );
                    }

                    item.IsSelected = false;

                    if ( _selectedItem != null )
                    {
                        // Re-select the selected item in the collection
                        _selectedItem.IsSelected = true;
                    }
                }
                else
                {
                    if ( item != _selectedItem )
                    {
                        if ( this.TraceOn )
                        {
                            Record.Detail( String.Format( "New item selected", this.ItemTypeName( item ) ), "Selection" );
                        }

                        // Selecting a new item
                        _previousItem = _selectedItem;
                        _selectedItem = item;

                        if ( item == null )
                        {
                            if ( this.TraceOn )
                            {
                                Record.Detail( "ITEM IS null", "Selection" );
                            }
                        }

                        if ( ( _previousItem != null ) &&
                             ( _previousItem.IsSelected ) )
                        {
                            if ( this.TraceOn )
                            {
                                Record.Detail( String.Format( "Deselecting previous item: {0}. IsSelected={1}", this.ItemTypeName( _previousItem ), _previousItem.IsSelected ), "Selection" );
                            }

                            _isInternalDeselect = true;

                            _previousItem.IsSelected = false;

                            // Make sure that the deselection of the previous item completes before
                            // continuing with the selection of the new item. This is necessary because
                            // the OnItemDeselected event triggered by assigning IsSelected to false
                            // is run off another thread.

                            _deselectComplete.WaitOne( 1000 );

                            _isInternalDeselect = false;

                            if ( this.TraceOn )
                            {
                                Record.Detail( "Deselection complete", "Selection" );
                            }
                        }
                    }

                    // Prevent recursive calls to DoSelectionAction by checking the AllowSelectionAction flag
                    // before calling it

                    if ( item.AllowSelectionAction )
                    {
                        if ( this.TraceOn )
                        {
                            Record.Detail( "Do Selection Action", "Selection" );
                        }

                        this.DoSelectionAction( item );
                    }
                    else
                    {
                        item.AllowSelectionAction = true;
                    }

                    if ( _previousItem != null )
                    {
                        if ( this.TraceOn )
                        {
                            Record.Detail( "Selection Action DONE", "Selection" );
                        }

                        if ( this.TraceOn )
                        {
                            Record.Detail( "Signalling Previous Selected Item PropertyChange", "Selection" );
                        }

                        base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( _previousItem ) ) );
                        base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( _previousItem ) ) );

                        if ( this.TraceOn )
                        {
                            Record.Detail( "Previous Selected Item PropertyChange Signalled", "Selection" );
                        }
                    }

                    if ( _selectedItem != null )
                    {
                        if ( this.TraceOn )
                        {
                            Record.Detail( "Signalling Selected Item PropertyChange", "Selection" );
                        }

                        base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( _selectedItem ) ) );
                        base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( _selectedItem ) ) );

                        if ( this.TraceOn )
                        {
                            Record.Detail( "Selected Item PropertyChange Signalled", "Selection" );
                        }
                    }

                    if ( this.TraceOn )
                    {
                        Record.Detail( String.Format( "OnItemSelected complete", this.ItemTypeName( item ) ), "Selection" );
                    }
                }
            }

        }

        public virtual void OnItemDeselected( object sender, ItemEventArgs itemSelectedArgs )
        {
            // Ignore Deselection when view is not visible (this is used to switch between the LayoutItemSelectorViewModel (used in 'Layout View')
            // and the CrossSegmentUnitSelectorViewModel (used in 'Cable View')
            if ( !this.ViewIsVisible )
            {
                return;
            }

            ItemViewModel item = itemSelectedArgs.Item;

            if ( this.TraceOn )
            {
                Record.Detail( "OnItemDeselected", "Selection" );
            }

            if ( item != null )
            {
                if ( this.TraceOn )
                {
                    Record.Detail( String.Format( "{0} deselected", this.ItemTypeName( item ) ), "Selection" );
                }
            }

            // If item is the currently selected item that we are deselecting but we don't allow that, we need to remain selected
            bool deselectCancelled = ( ( item == _selectedItem ) && !this.AllowDeselectionOfSelectedItem() );

            if ( deselectCancelled )
            {
                // Stay selected
                _selectedItem.IsSelected = true;
            }
            else if ( ( this.SelectParent() ) &&
                    ( !_isInternalDeselect ) )
            {
                if ( this.TraceOn )
                {
                    Record.Detail( "Selecting parent", "Selection" );
                }

                // If item is the currently selected item then we are deselecting the selected item so
                // we need to select the parent item so that something is selected, otherwise we are
                // deselecting a previously selected item and a new item has already been selected so
                // we don't have to select the parent
                if ( item == _selectedItem )
                {
                    if ( this.TraceOn )
                    {
                        Record.Detail( String.Format( "Selecting parent of selected {0}", this.ItemTypeName( item ) ), "Selection" );
                    }

                    if ( this.SkipParent( item ) )
                    {
                        // select the parent of the parent instead
                        _selectedItem = item.Parent.Parent;
                    }
                    else
                    {
                        _selectedItem = item.Parent;
                    }

                    if ( _selectedItem != null )
                    {
                        _selectedItem.IsSelected = true;
                    }
                }
            }
            else
            {
                if ( this.TraceOn )
                {
                    Record.Detail( "NOT selecting parent", "Selection" );
                }

                if ( item == _selectedItem )
                {
                    if ( this.ClearSelectedItemIfNotSelectingParent() )
                    {
                        _selectedItem = null;
                    }
                }
            }

            if ( !deselectCancelled )
            {
                if ( item != null )
                {
                    if ( this.TraceOn )
                    {
                        Record.Detail( "Do Deselection Action", "Selection" );
                    }

                    this.DoDeselectionAction( item );

                    if ( this.TraceOn )
                    {
                        Record.Detail( "Deselection Action DONE", "Selection" );
                    }

                    base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( item ) ) );
                    base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( item ) ) );

                    if ( this.TraceOn )
                    {
                        Record.Detail( "De-selected Item PropertyChange Signalled", "Selection" );
                    }
                }

                if ( _selectedItem != null )
                {
                    base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( _selectedItem ) ) );
                    base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( _selectedItem ) ) );

                    if ( this.TraceOn )
                    {
                        Record.Detail( "Selected Item PropertyChange Signalled", "Selection" );
                    }
                }

                if ( this.TraceOn )
                {
                    Record.Detail( String.Format( "{0} deselect Complete", this.ItemTypeName( item ) ), "Selection" );
                }
            }

            _deselectComplete.Set();

        }
    }
}
